// src/f4staging/f4blk_142250000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x142253050
namespace f4m_142253050 {
extern "C" const void* const DAT_142edbff0[];

namespace Scaleform
{
template <class T>
class Pickable
{
public:
    explicit Pickable(T* value) : pV(value) {}

private:
    T* pV;
};

namespace GFx
{
namespace AS3
{
class Traits
{
public:
    void* Alloc() const;
};

namespace InstanceTraits
{
class Traits : public AS3::Traits {};
namespace fl
{
class Object : public Traits {};
}
namespace fl_display
{
class DisplayObject : public fl::Object {};
class DisplayObjectContainer : public DisplayObject {};
}
}

namespace Instances
{
namespace fl_display
{
class DisplayObject
{
public:
protected:
    __declspec(nothrow) explicit DisplayObject(InstanceTraits::Traits& traits);

    const void* const* vtable;

private:
    char objectState[0x68];
};

class Loader : public DisplayObject
{
public:
    explicit Loader(InstanceTraits::Traits& traits) : DisplayObject(traits)
    {
        field70 = 0;
        ((const void**)this)[0] = DAT_142edbff0;
        field78 = 0;
    }

private:
    __int64 field70;
    __int64 field78;
};
}
}

namespace InstanceTraits
{
namespace fl_display
{
class Loader : public DisplayObjectContainer
{
public:
    static Pickable<Instances::fl_display::Loader> MakeInstance(Loader& t);
};

// src: PC_PDB_2019 0x142253050
Pickable<Instances::fl_display::Loader> Loader::MakeInstance(Loader& t)
{
    void* storage = t.Alloc();
    return Pickable<Instances::fl_display::Loader>(
        storage ? new (storage) Instances::fl_display::Loader(t) : 0);
}
}
}
}
}
}
}   // namespace f4m_142253050

// @f4 0x142253160
namespace f4m_142253160 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
};

struct Object2
{
    void* m0; // +0x0
};

extern unsigned char DAT_142edda30[];
Object2* FUN_142080150(void*, void*);
void FUN_142246ed0(Object2*, void*);

void* FUN_142253160(Object* apArg1, void* apArg2)
{
    Object2* result = FUN_142080150(apArg2, apArg2);
    if (result != 0)
    {
        FUN_142246ed0(result, apArg2);
        apArg1->m0 = result;
        result->m0 = DAT_142edda30;
        return apArg1;
    }
    apArg1->m0 = 0;
    return apArg1;
}
}   // namespace f4m_142253160

// @f4 0x1422531d0
namespace f4m_1422531d0 {
extern "C" const void* const DAT_142eddd60[];

namespace Scaleform
{
template <class T>
class Pickable
{
public:
    explicit Pickable(T* value) : pV(value) {}

private:
    T* pV;
};

namespace GFx
{
namespace AS3
{
class Traits
{
public:
    void* Alloc() const;
};

namespace InstanceTraits
{
class Traits : public AS3::Traits {};
namespace fl
{
class Object : public Traits {};
}
namespace fl_display
{
class DisplayObject : public fl::Object {};
class DisplayObjectContainer : public DisplayObject {};
class Sprite : public DisplayObjectContainer {};
}
}

namespace Instances
{
namespace fl_display
{
class DisplayObject
{
public:
protected:
    __declspec(nothrow) explicit DisplayObject(InstanceTraits::Traits& traits);

    const void* const* vtable;

private:
    char objectState[0x68];
};

class MovieClip : public DisplayObject
{
public:
    explicit MovieClip(InstanceTraits::Traits& traits) : DisplayObject(traits)
    {
        field70 = 0;
        field78 = 0;
        ((const void**)this)[0] = DAT_142eddd60;
        field80 = 0;
        field88 = 0;
    }

private:
    __int64 field70;
    __int64 field78;
    __int64 field80;
    int field88;
};
}
}

namespace InstanceTraits
{
namespace fl_display
{
class MovieClip : public Sprite
{
public:
    static Pickable<Instances::fl_display::MovieClip> MakeInstance(MovieClip& t);
};

// src: PC_PDB_2019 0x1422531d0
Pickable<Instances::fl_display::MovieClip> MovieClip::MakeInstance(MovieClip& t)
{
    void* storage = t.Alloc();
    return Pickable<Instances::fl_display::MovieClip>(
        storage ? new (storage) Instances::fl_display::MovieClip(t) : 0);
}
}
}
}
}
}
}   // namespace f4m_1422531d0

// @f4 0x142253250
namespace f4m_142253250 {
extern "C" const void* const DAT_142eddf00[];

namespace Scaleform
{
template <class T>
class Pickable
{
public:
    explicit Pickable(T* value) : pV(value) {}

private:
    T* pV;
};

namespace GFx
{
namespace AS3
{
class Traits
{
public:
    void* Alloc() const;
};

namespace InstanceTraits
{
class Traits : public AS3::Traits {};
namespace fl
{
class Object : public Traits {};
}
}

namespace Instances
{
namespace fl
{
class Object
{
public:
protected:
    __declspec(nothrow) explicit Object(InstanceTraits::Traits& traits);

    const void* const* vtable;

private:
    char objectState[0x38];
};
}
namespace fl_display
{
class Scene : public fl::Object
{
public:
    explicit Scene(InstanceTraits::Traits& traits) : fl::Object(traits)
    {
        vtable = DAT_142eddf00;
        x = 0.0;
        y = 0.0;
    }

private:
    double x;
    double y;
};
}
}

namespace InstanceTraits
{
namespace fl_display
{
class Scene : public fl::Object
{
public:
    static Pickable<Instances::fl_display::Scene> MakeInstance(Scene& t);
};

// src: PC_PDB_2019 0x142253250
Pickable<Instances::fl_display::Scene> Scene::MakeInstance(Scene& t)
{
    void* storage = t.Alloc();
    return Pickable<Instances::fl_display::Scene>(
        storage ? new (storage) Instances::fl_display::Scene(t) : 0);
}
}
}
}
}
}
}   // namespace f4m_142253250

// @f4 0x1422532c0
namespace f4m_1422532c0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
};

struct Object2
{
    void* m0; // +0x0
    uint8_t pad8[0x68];
    void* m70; // +0x70
};

extern unsigned char DAT_142ede1f0[];
Object2* FUN_142080150(void*, void*);
void FUN_142246ed0(Object2*, void*);

void* FUN_1422532c0(Object* apArg1, void* apArg2)
{
    Object2* result = FUN_142080150(apArg2, apArg2);
    if (result != 0)
    {
        FUN_142246ed0(result, apArg2);
        apArg1->m0 = result;
        result->m0 = DAT_142ede1f0;
        result->m70 = 0;
        return apArg1;
    }
    apArg1->m0 = 0;
    return apArg1;
}
}   // namespace f4m_1422532c0

// @f4 0x142253340
namespace f4m_142253340 {
extern "C" const void* const DAT_142ede380[];

namespace Scaleform
{
template <class T>
class Pickable
{
public:
    explicit Pickable(T* value) : pV(value) {}

private:
    T* pV;
};

namespace GFx
{
namespace AS3
{
class Traits
{
public:
    void* Alloc() const;
};

namespace InstanceTraits
{
class Traits : public AS3::Traits {};
namespace fl
{
class Object : public Traits {};
}
namespace fl_display
{
class DisplayObject : public fl::Object {};
class DisplayObjectContainer : public DisplayObject {};
class Sprite : public DisplayObjectContainer {};
class InteractiveObject : public DisplayObjectContainer {};
}
}

namespace Instances
{
namespace fl_display
{
class DisplayObject
{
public:
protected:
    __declspec(nothrow) explicit DisplayObject(InstanceTraits::Traits& traits);

    const void* const* vtable;

private:
    char objectState[0x68];
};

class SimpleButton : public DisplayObject
{
public:
    explicit SimpleButton(InstanceTraits::Traits& traits) : DisplayObject(traits)
    {
        field70 = 0;
        ((const void**)this)[0] = DAT_142ede380;
        field78 = 0;
        field80 = 0;
        field88 = 0;
        field90 = 0;
    }

private:
    __int64 field70;
    __int64 field78;
    __int64 field80;
    __int64 field88;
    __int64 field90;
};
}
}

namespace InstanceTraits
{
namespace fl_display
{
class SimpleButton : public InteractiveObject
{
public:
    static Pickable<Instances::fl_display::SimpleButton> MakeInstance(SimpleButton& t);
};

// src: PC_PDB_2019 0x142253340
Pickable<Instances::fl_display::SimpleButton> SimpleButton::MakeInstance(SimpleButton& t)
{
    void* storage = t.Alloc();
    return Pickable<Instances::fl_display::SimpleButton>(
        storage ? new (storage) Instances::fl_display::SimpleButton(t) : 0);
}
}
}
}
}
}
}   // namespace f4m_142253340

// @f4 0x1422533d0
namespace f4m_1422533d0 {
extern "C" const void* const DAT_142eddbc0[];

namespace Scaleform
{
template <class T>
class Pickable
{
public:
    explicit Pickable(T* value) : pV(value) {}

private:
    T* pV;
};

namespace GFx
{
namespace AS3
{
class Traits
{
public:
    void* Alloc() const;
};

namespace InstanceTraits
{
class Traits : public AS3::Traits {};
namespace fl
{
class Object : public Traits {};
}
namespace fl_display
{
class DisplayObject : public fl::Object {};
class DisplayObjectContainer : public DisplayObject {};
}
}

namespace Instances
{
namespace fl_display
{
class DisplayObject
{
public:
protected:
    __declspec(nothrow) explicit DisplayObject(InstanceTraits::Traits& traits);

    const void* const* vtable;

private:
    char objectState[0x68];
};

class Loader : public DisplayObject
{
public:
    explicit Loader(InstanceTraits::Traits& traits) : DisplayObject(traits)
    {
        field70 = 0;
        ((const void**)this)[0] = DAT_142eddbc0;
        field78 = 0;
    }

private:
    __int64 field70;
    __int64 field78;
};
}
}

namespace InstanceTraits
{
namespace fl_display
{
class Loader : public DisplayObjectContainer
{
public:
    static Pickable<Instances::fl_display::Loader> FUN_1422533d0(Loader& t);
};

// src: PC_PDB_2019 0x142253050
Pickable<Instances::fl_display::Loader> Loader::FUN_1422533d0(Loader& t)
{
    void* storage = t.Alloc();
    return Pickable<Instances::fl_display::Loader>(
        storage ? new (storage) Instances::fl_display::Loader(t) : 0);
}
}
}
}
}
}
}   // namespace f4m_1422533d0

// @f4 0x142253440
namespace f4m_142253440 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x68];
    void* m70; // +0x70
};

struct Object2
{
    void* m0; // +0x0
};

extern unsigned char DAT_142edc180[];
Object* FUN_142080150(void*, void*);
void FUN_142246ed0(Object*, void*);

void* FUN_142253440(Object2* apArg1, void* apArg2)
{
    Object* result = FUN_142080150(apArg2, apArg2);
    if (result != 0)
    {
        FUN_142246ed0(result, apArg2);
        result->m70 = 0;
        result->m0 = DAT_142edc180;
        apArg1->m0 = result;
        return apArg1;
    }
    apArg1->m0 = 0;
    return apArg1;
}
}   // namespace f4m_142253440

// @f4 0x1422534c0
namespace f4m_1422534c0 {
extern unsigned char DAT_142edb2c0[];

struct CreatedObject
{
    unsigned char* unknown000;
};

CreatedObject* FUN_142080150(void* source);
void FUN_142246ed0(CreatedObject* object, void* source);
void* FUN_1420be0d0(void* output, CreatedObject* object);

void* FUN_1422534c0(void* object, void* output, void* source)
{
    CreatedObject* created = FUN_142080150(source);
    if (created != NULL)
    {
        FUN_142246ed0(created, source);
        created->unknown000 = DAT_142edb2c0;
    }
    else
    {
        created = NULL;
    }
    return FUN_1420be0d0(output, created);
}
}   // namespace f4m_1422534c0

// @f4 0x142253520
namespace f4m_142253520 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x68];
    void* m70; // +0x70
    int m78; // +0x78
    unsigned char m7c; // +0x7c
};

extern unsigned char DAT_142edb5d0[];
Object* FUN_142080150(void*, void*, void*);
void FUN_1420be0d0(void*, Object*);
void FUN_142246ed0(Object*, void*);

void FUN_142253520(void* apArg1, void* apArg2, void* apArg3)
{
    Object* result = (Object*)(FUN_142080150(apArg3, apArg2, apArg3));
    Object* value4;
    if (result != 0)
    {
        FUN_142246ed0(result, apArg3);
        result->m0 = DAT_142edb5d0;
        (&result->m70)[0] = 0;
        result->m78 = 0;
        result->m7c = 1;
        value4 = result;
    }
    else
    {
        value4 = 0;
    }
    FUN_1420be0d0(apArg2, value4);
}
}   // namespace f4m_142253520

// @f4 0x142253590
namespace f4m_142253590 {
// src: PC_PDB_2019 0x142253590 (declaration types; members are read and written at byte offsets)

extern uint8_t DAT_142edb450[];
uint8_t* FUN_142080150(uint8_t*);
void FUN_1420be0d0(uint8_t*, uint8_t*);
void FUN_142166f40(uint8_t*, uint8_t*);

void FUN_142253590(uint8_t* self, uint8_t* a1, uint8_t* a2)
{
    uint8_t* v0;
    uint8_t* v1;
    uint8_t* r0;
    r0 = FUN_142080150(a2);
    if (((uint64_t)r0 != (uint64_t)0)) {
        FUN_142166f40(r0, a2);
        *(uint64_t*)(r0) = (uint64_t)DAT_142edb450;
        *(uint64_t*)(r0 + 0x40) = (uint64_t)0;
        *(uint64_t*)(r0 + 0x48) = (uint64_t)0;
        *(uint64_t*)(r0 + 0x50) = (uint64_t)0;
        *(uint64_t*)(r0 + 0x58) = (uint64_t)0;
        ((uint8_t*)(r0 + 0x60))[0] = (uint8_t)0x1;
        *(uint32_t*)(r0 + 0x64) = 0;
        v0 = 0;
        v1 = r0;
    } else {
        v0 = 0;
        v1 = 0;
    }
    FUN_1420be0d0(a1, v1);
}
}   // namespace f4m_142253590

// @f4 0x142253610
namespace f4m_142253610 {
void* FUN_142080150(void* object);
void* FUN_142246ed0(void* object, void* source);
void* FUN_1420be0d0(void* destination, void* value);

void* FUN_142253610(void* object, void* destination, void* source)
{
    void* found = FUN_142080150(source);
    if (found)
        found = FUN_142246ed0(found, source);
    return FUN_1420be0d0(destination, found);
}
}   // namespace f4m_142253610

// @f4 0x142253650
namespace f4m_142253650 {
extern uint8_t DAT_142edbe60;

void* FUN_142080150(void* arg);
void* FUN_142246ed0(void*,void*);
void FUN_1420be0d0(void* target, void* object);

void FUN_142253650(void* target, void* arg1, void* arg2)
{
    void* object = FUN_142080150(arg2);
    if (object != 0)
    {
        FUN_142246ed0(object, arg2);
        *(void**)((uint8_t*)object + 0x70) = 0;
        *(void**)object = &DAT_142edbe60;
    }
    else
    {
        object = 0;
    }
    FUN_1420be0d0(arg1, object);
}
}   // namespace f4m_142253650

// @f4 0x1422536b0
namespace f4m_1422536b0 {
extern uint8_t DAT_142edc9b0;

struct Counted_1422536b0
{
    uint64_t unk00;                  
    uint64_t unk08;                  
    uint64_t unk10;                  
    uint32_t counter;                
};

struct Owner_1422536b0
{
    uint64_t unk00;                  
    uint64_t unk08;                  
    uint64_t unk10;                  
    uint64_t unk18;                  
    uint64_t unk20;                  
    uint64_t unk28;                  
    uint64_t unk30;                  
    uint64_t unk38;                  
    Counted_1422536b0 counted;       
};

struct LevelC_1422536b0
{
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
    Owner_1422536b0* field208;       
};

struct LevelB_1422536b0
{
    uint64_t unk00;                  
    uint64_t unk08;                  
    LevelC_1422536b0* field10;       
};

struct LevelA_1422536b0
{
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
    LevelB_1422536b0* field80;       
};

struct Object_1422536b0
{
    void* vtable;                    
    uint64_t unk08;                  
    uint64_t unk10;                  
    uint64_t unk18;                  
    uint64_t unk20;                  
    LevelA_1422536b0* unk28;         
    uint64_t unk30;                  
    uint64_t unk38;                  
    uint32_t status;                 
    uint32_t unk44;                  
    Counted_1422536b0* unk48;        
};
void* FUN_142080150(void*);
void FUN_142166f40(Object_1422536b0* object, void* tag);
void FUN_1420be0d0(void* output, void* object);

void FUN_1422536b0(void* self, void* output, void* tag)
{
    Object_1422536b0* object = reinterpret_cast<Object_1422536b0*>(FUN_142080150(tag));
    void* result;

    if (object != 0)
    {
        FUN_142166f40(object, tag);
        object->status = -1;
        object->vtable = &DAT_142edc9b0;

        LevelA_1422536b0* a = object->unk28;
        LevelB_1422536b0* b = a->field80;
        LevelC_1422536b0* c = b->field10;
        Owner_1422536b0* owner = c->field208;
        Counted_1422536b0* counted = &owner->counted;

        object->unk48 = counted;
        ++counted->counter;

        result = object;
    }
    else
    {
        result = 0;
    }

    FUN_1420be0d0(output, result);
}
}   // namespace f4m_1422536b0

// @f4 0x142253730
namespace f4m_142253730 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x38];
    void* m40; // +0x40
    void* m48; // +0x48
};

extern unsigned char DAT_142edcc70[];
Object* FUN_142080150(void*, void*, void*);
void FUN_1420be0d0(void*, Object*);
void FUN_142166f40(Object*, void*);

void FUN_142253730(void* apArg1, void* apArg2, void* apArg3)
{
    Object* result = (Object*)(FUN_142080150(apArg3, apArg2, apArg3));
    Object* value4;
    if (result != 0)
    {
        FUN_142166f40(result, apArg3);
        result->m0 = DAT_142edcc70;
        (&result->m40)[0] = 0;
        result->m48 = 0;
        value4 = result;
    }
    else
    {
        value4 = 0;
    }
    FUN_1420be0d0(apArg2, value4);
}
}   // namespace f4m_142253730

// @f4 0x1422537a0
namespace f4m_1422537a0 {
// src: PC_PDB_2019 0x1422537a0 (declaration types; members are read and written at byte offsets)

extern uint8_t DAT_142ebe638[];
extern uint8_t DAT_142edd1a0[];
uint8_t* FUN_142080150(uint8_t*);
uint8_t* FUN_1421abf60(uint8_t*, uint8_t*);
void FUN_1420be0d0(uint8_t*, uint8_t*);
void FUN_142166f40(uint8_t*, uint8_t*);

void FUN_1422537a0(uint8_t* self, uint8_t* a1, uint8_t* a2)
{
    uint8_t* v0;
    uint8_t* v1;
    uint8_t* r0;
    uint64_t t1;
    uint64_t t2;
    uint64_t t3;
    uint64_t t4;
    uint8_t* r5;
    r0 = FUN_142080150(a2);
    if (((uint64_t)r0 != (uint64_t)0)) {
        FUN_142166f40(r0, a2);
        *(uint64_t*)(r0) = (uint64_t)DAT_142edd1a0;
        ((uint64_t*)(r0 + 0x40))[0] = (uint64_t)0;
        *(uint64_t*)(r0 + 0x48) = (uint64_t)0;
        t1 = ((uint64_t*)(r0 + 0x28))[0];
        t2 = *(uint64_t*)((uint8_t*)(uint8_t*)t1 + 0x80);
        t3 = *(uint64_t*)((uint8_t*)(uint8_t*)t2 + 0x10);
        t4 = *(uint64_t*)((uint8_t*)(uint8_t*)t3 + 0x208);
        r5 = FUN_1421abf60((uint8_t*)t4, DAT_142ebe638);
        *(uint64_t*)(r0 + 0x50) = (uint64_t)r5;
        *(uint32_t*)(r5 + 0x18) = (*(uint32_t*)(r5 + 0x18) + 1);
        v0 = r5;
        v1 = r0;
    } else {
        v0 = 0;
        v1 = 0;
    }
    FUN_1420be0d0(a1, v1);
}
}   // namespace f4m_1422537a0

// @f4 0x142253840
namespace f4m_142253840 {
extern uint8_t DAT_142edb760;

struct Object_142253840
{
    void* unk00;             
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
};
void* FUN_142080150(void*);
void* FUN_142246ed0(void*, void*);
void FUN_1420be0d0(void*, void*);

void FUN_142253840(void* unused, void* container, void* type)
{
    Object_142253840* object = reinterpret_cast<Object_142253840*>(FUN_142080150(type));
    if (object != 0)
    {
        FUN_142246ed0(object, type);
        void** slot = &object->unk00;
        *slot = &DAT_142edb760;
        object->unk70 = 0;
    }
    else
    {
        object = 0;
    }
    FUN_1420be0d0(container, object);
}
}   // namespace f4m_142253840

// @f4 0x1422538a0
namespace f4m_1422538a0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x68];
    void* m70; // +0x70
    void* m78; // +0x78
};

extern unsigned char DAT_142edbff0[];
Object* FUN_142080150(void*, void*, void*);
void FUN_1420be0d0(void*, Object*);
void* FUN_142246ed0(Object*, void*);

void FUN_1422538a0(void* apArg1, void* apArg2, void* apArg3)
{
    Object* result = (Object*)(FUN_142080150(apArg3, apArg2, apArg3));
    Object* value4;
    if (result)
    {
        FUN_142246ed0(result, apArg3);
        result->m70 = 0;
        (&result->m0)[0] = DAT_142edbff0;
        (&result->m78)[0] = 0;
        value4 = result;
    }
    else
    {
        value4 = 0;
    }
    FUN_1420be0d0(apArg2, value4);
}
}   // namespace f4m_1422538a0

// @f4 0x142253910
namespace f4m_142253910 {
// Final vtable of Scaleform::GFx::AS3::Instances::fl_display::LoaderInfo (not in the symbol map)
extern const void* const DAT_142edc3e0[];

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
    class Object;
    class VM;

    // src: Scaleform SDK (garbage-collected ref count: AddRef clears the buffered flag and the colour bits)
    class RefCountBaseGC
    {
    public:
        void AddRef()
        {
            ++RefCount;
            RefCount &= ~0x70400000u;
        }

        char RefCountData[0x20];
        unsigned RefCount;   // 20
    };

    // src: PC_PDB_2019 (Scaleform::GFx::AS3::VMAppDomain)
    class VMAppDomain : public RefCountBaseGC
    {
    };

    // src: PC_PDB_2019 (Scaleform::GFx::AS3::VM, reduced)
    class VM
    {
    public:
        VMAppDomain& GetFrameAppDomain() const throw();
    };

    // src: PC_PDB_2019 (Scaleform::GFx::AS3::Traits, reduced)
    class Traits
    {
    public:
        void* Alloc() const throw();
        VM& GetVM() const { return *pVM; }

        char TraitsData[0x80];
        VM* pVM;   // 80
    };

    // src: Scaleform SDK (AS3::Value, reduced)
    class Value
    {
    public:
        void Pick(Object* v) throw();

        unsigned Flags;   // 00
        void* Bonus;      // 08
        void* value[2];   // 10
    };

    namespace InstanceTraits
    {
        // src: PC_PDB_2019 (Scaleform::GFx::AS3::InstanceTraits::Traits)
        class Traits : public AS3::Traits
        {
        };
    }

    // src: PC_PDB_2019 (Scaleform::GFx::AS3::Object, reduced)
    class Object
    {
    public:
        VM& GetVM() const { return pTraits->GetVM(); }

        const void* const* vtable;   // 00
        char ObjectData[0x20];
        Traits* pTraits;             // 28
    };

    namespace Instances
    {
        namespace fl_events
        {
            // src: PC_PDB_2019 (Scaleform::GFx::AS3::Instances::fl_events::EventDispatcher, reduced)
            class EventDispatcher : public Object
            {
            protected:
                EventDispatcher(InstanceTraits::Traits& t) throw();

                char EventDispatcherData[0x28];
            };
        }

        namespace fl_display
        {
            // src: PC_PDB_2019 (Scaleform::GFx::AS3::Instances::fl_display::LoaderInfo, reduced)
            class LoaderInfo : public fl_events::EventDispatcher
            {
            public:
                LoaderInfo(InstanceTraits::Traits& t)
                    : EventDispatcher(t)
                {
                    vtable = DAT_142edc3e0;
                    pContent = 0;
                    pLoader = 0;
                    pBytes = 0;
                    pAppDomain = &GetVM().GetFrameAppDomain();
                    if (pAppDomain)
                        pAppDomain->AddRef();
                }

                void* pContent;            // 58
                void* pLoader;             // 60
                void* pBytes;              // 68
                VMAppDomain* pAppDomain;   // 70
            };
        }
    }

    namespace InstanceTraits
    {
        namespace fl_display
        {
            // src: PC_PDB_2019 (Scaleform::GFx::AS3::InstanceTraits::fl_display::LoaderInfo)
            class LoaderInfo : public InstanceTraits::Traits
            {
            public:
                virtual void MakeObject(Value& result, InstanceTraits::Traits& t);
            };

            // src: PC_PDB_2019 0x142253910
            void LoaderInfo::MakeObject(Value& result, InstanceTraits::Traits& t)
            {
                result.Pick(new (t.Alloc()) Instances::fl_display::LoaderInfo(t));
            }
        }
    }
}
}
}
}   // namespace f4m_142253910

// @f4 0x1422539a0
namespace f4m_1422539a0 {
extern unsigned char DAT_142edda30[];

struct CreatedObject
{
    unsigned char* unknown000;
};

CreatedObject* FUN_142080150(void* source);
void FUN_142246ed0(CreatedObject* object, void* source);
void* FUN_1420be0d0(void* output, CreatedObject* object);

void* FUN_1422539a0(void* object, void* output, void* source)
{
    CreatedObject* created = FUN_142080150(source);
    if (created != NULL)
    {
        FUN_142246ed0(created, source);
        created->unknown000 = DAT_142edda30;
    }
    else
    {
        created = NULL;
    }
    return FUN_1420be0d0(output, created);
}
}   // namespace f4m_1422539a0

// @f4 0x142253a00
namespace f4m_142253a00 {
// src: PC_PDB_2019 0x142253a00 (declaration types; members are read and written at byte offsets)

extern uint8_t DAT_142eddd60[];
uint8_t* FUN_142080150(uint8_t*);
void FUN_1420be0d0(uint8_t*, uint8_t*);
void FUN_142246ed0(uint8_t*, uint8_t*);

void FUN_142253a00(uint8_t* self, uint8_t* a1, uint8_t* a2)
{
    uint8_t* v0;
    uint8_t* v1;
    uint8_t* r0;
    r0 = FUN_142080150(a2);
    if (((uint64_t)r0 != (uint64_t)0)) {
        FUN_142246ed0(r0, a2);
        *(uint64_t*)(r0 + 0x70) = (uint64_t)0;
        *(uint64_t*)(r0 + 0x78) = (uint64_t)0;
        *(uint64_t*)(r0) = (uint64_t)DAT_142eddd60;
        ((uint64_t*)(r0 + 0x80))[0] = (uint64_t)0;
        *(uint32_t*)(r0 + 0x88) = 0;
        v0 = 0;
        v1 = r0;
    } else {
        v0 = 0;
        v1 = 0;
    }
    FUN_1420be0d0(a1, v1);
}
}   // namespace f4m_142253a00

// @f4 0x142253a70
namespace f4m_142253a70 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x38];
    void* m40; // +0x40
    void* m48; // +0x48
};

extern unsigned char DAT_142eddf00[];
Object* FUN_142080150(void*, void*, void*);
void FUN_1420be0d0(void*, Object*);
void* FUN_142166f40(Object*, void*);

void FUN_142253a70(void* apArg1, void* apArg2, void* apArg3)
{
    Object* result = (Object*)(FUN_142080150(apArg3, apArg2, apArg3));
    Object* value4;
    if (result != 0)
    {
        FUN_142166f40(result, apArg3);
        result->m40 = 0;
        result->m0 = DAT_142eddf00;
        result->m48 = 0;
        value4 = result;
    }
    else
    {
        value4 = 0;
    }
    FUN_1420be0d0(apArg2, value4);
}
}   // namespace f4m_142253a70

// @f4 0x142253ae0
namespace f4m_142253ae0 {
extern uint8_t DAT_142ede1f0;

struct Object_142253ae0
{
    void* unk00;             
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
};
void* FUN_142080150(void*);
void* FUN_142246ed0(void*, void*);
void FUN_1420be0d0(void*, void*);

void FUN_142253ae0(void* unused, void* container, void* type)
{
    Object_142253ae0* object = reinterpret_cast<Object_142253ae0*>(FUN_142080150(type));
    if (object != 0)
    {
        FUN_142246ed0(object, type);
        void** slot = &object->unk00;
        *slot = &DAT_142ede1f0;
        object->unk70 = 0;
    }
    else
    {
        object = 0;
    }
    FUN_1420be0d0(container, object);
}
}   // namespace f4m_142253ae0

// @f4 0x142253b40
namespace f4m_142253b40 {
// src: PC_PDB_2019 0x142253b40 (declaration types; members are read and written at byte offsets)

extern uint8_t DAT_142ede380[];
uint8_t* FUN_142080150(uint8_t*);
void FUN_1420be0d0(uint8_t*, uint8_t*);
void FUN_142246ed0(uint8_t*, uint8_t*);

void FUN_142253b40(uint8_t* self, uint8_t* a1, uint8_t* a2)
{
    uint8_t* v0;
    uint8_t* v1;
    uint8_t* r0;
    r0 = FUN_142080150(a2);
    if (((uint64_t)r0 != (uint64_t)0)) {
        FUN_142246ed0(r0, a2);
        *(uint64_t*)(r0 + 0x70) = (uint64_t)0;
        ((uint64_t*)(r0))[0] = (uint64_t)DAT_142ede380;
        *(uint64_t*)(r0 + 0x78) = (uint64_t)0;
        *(uint64_t*)(r0 + 0x80) = (uint64_t)0;
        *(uint64_t*)(r0 + 0x88) = (uint64_t)0;
        *(uint64_t*)(r0 + 0x90) = (uint64_t)0;
        v0 = 0;
        v1 = r0;
    } else {
        v0 = 0;
        v1 = 0;
    }
    FUN_1420be0d0(a1, v1);
}
}   // namespace f4m_142253b40

// @f4 0x142253bc0
namespace f4m_142253bc0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x68];
    void* m70; // +0x70
    void* m78; // +0x78
};

extern unsigned char DAT_142eddbc0[];
Object* FUN_142080150(void*, void*, void*);
void FUN_1420be0d0(void*, Object*);
void* FUN_142246ed0(Object*, void*);

void FUN_142253bc0(void* apArg1, void* apArg2, void* apArg3)
{
    Object* result = (Object*)(FUN_142080150(apArg3, apArg2, apArg3));
    Object* value4;
    if (result)
    {
        FUN_142246ed0(result, apArg3);
        result->m70 = 0;
        (&result->m0)[0] = DAT_142eddbc0;
        (&result->m78)[0] = 0;
        value4 = result;
    }
    else
    {
        value4 = 0;
    }
    FUN_1420be0d0(apArg2, value4);
}
}   // namespace f4m_142253bc0

// @f4 0x142253c30
namespace f4m_142253c30 {
extern uint8_t DAT_142edc180;

void* FUN_142080150(void* arg);
void* FUN_142246ed0(void*,void*);
void FUN_1420be0d0(void* target, void* object);

void FUN_142253c30(void* target, void* arg1, void* arg2)
{
    void* object = FUN_142080150(arg2);
    if (object != 0)
    {
        FUN_142246ed0(object, arg2);
        *(void**)((uint8_t*)object + 0x70) = 0;
        *(void**)object = &DAT_142edc180;
    }
    else
    {
        object = 0;
    }
    FUN_1420be0d0(arg1, object);
}
}   // namespace f4m_142253c30

// @f4 0x142253ca0
namespace f4m_142253ca0 {
// src: PC_PDB_2019 0x142253ca0
namespace Scaleform
{
	template <class T>
	class Pickable
	{
	public:
		T* pV;
	};

	namespace GFx
	{
		namespace AS3
		{
			// src: PC_PDB_2019 (RefCountBaseGC<328>: the GC reference count at +0x20)
			template <int STAT>
			class RefCountBaseGC
			{
			public:
				char pad[0x20];
				mutable unsigned int uiRefCount;

				void Release() const
				{
					if ((uiRefCount & 0x3FFFFF) != 0)
					{
						--uiRefCount;
						ReleaseInternal();
					}
				}

			private:
				void ReleaseInternal() const;
			};

			namespace Instances
			{
				namespace fl_system
				{
					class ApplicationDomain : public RefCountBaseGC<328>
					{
					};
				}
			}

			template <class T>
			class SPtr
			{
			public:
				T* pObject;

				SPtr& Pick(Pickable<T> v)
				{
					if (v.pV != pObject)
					{
						if (pObject)
						{
							if (reinterpret_cast<uintptr_t>(pObject) & 1)
								pObject = reinterpret_cast<T*>(reinterpret_cast<uintptr_t>(pObject) - 1);
							else
								pObject->Release();
						}
						pObject = v.pV;
					}
					return *this;
				}
			};

			template class SPtr<Scaleform::GFx::AS3::Instances::fl_system::ApplicationDomain>;
		}
	}
}
}   // namespace f4m_142253ca0

// @f4 0x142253d00
namespace f4m_142253d00 {
namespace Scaleform { namespace GFx { namespace AS3 {
template <int Stat>
class RefCountBaseGC {
public:
    void AddRef() { RefCount = (RefCount + 1) & 0x8fbfffff; }
    void Release() {
        if ((RefCount & 0x3fffff) == 0)
            return;
        --RefCount;
        ReleaseInternal();
    }
private:
    void ReleaseInternal() const;
    uint64_t unk00, unk08, unk10, unk18;
public:
    uint32_t RefCount;   // 20
};
class Object : public RefCountBaseGC<328> {};
template <class T> class Pickable { public: Pickable(T* p) : pV(p) {} T* GetPtr() const { return pV; } T* pV; };
template <class T>
class SPtr {
public:
    SPtr(const SPtr& o) : pObject(o.pObject) { if (pObject) pObject->AddRef(); }
    ~SPtr() { Release(); }
    SPtr& operator=(const Pickable<T>& v) {
        if (v.GetPtr() != pObject) {
            Release();
            pObject = v.GetPtr();
        }
        return *this;
    }
    SPtr& Pick(Pickable<T> v);
    T* GetPtr() const { return pObject; }
    T& operator*() const { return *pObject; }
    T* pObject;
private:
    void Release() {
        if (pObject) {
            if (reinterpret_cast<uintptr_t>(pObject) & 1)
                pObject = reinterpret_cast<T*>(reinterpret_cast<char*>(pObject) - 1);
            else
                pObject->Release();
        }
    }
};
namespace Instances { namespace fl_display { class BitmapData : public Object {}; } }
}}}

using namespace Scaleform::GFx::AS3;

// src: PC_PDB_2019 0x142253d00
template <>
SPtr<Instances::fl_display::BitmapData>& SPtr<Instances::fl_display::BitmapData>::Pick(Pickable<Instances::fl_display::BitmapData> v) {
    if (v.GetPtr() != pObject) {
        Release();
        pObject = v.GetPtr();
    }
    return *this;
}
}   // namespace f4m_142253d00

// @f4 0x142253da0
namespace f4m_142253da0 {
extern void FUN_14224f610(uint64_t, uint64_t);
extern void FUN_142254c80(uint64_t, uint64_t, uint64_t);

void FUN_142253da0(int64_t *argument1,uint64_t argument2)
{
  FUN_142254c80((uint64_t)(argument1), (uint64_t)(argument1), (uint64_t)(argument1[1] + 1));
  FUN_14224f610((uint64_t)(*argument1 + (argument1[1] * 5 + -5) * 8), (uint64_t)(argument2));
  return;
}
}   // namespace f4m_142253da0

// @f4 0x142253e10
namespace f4m_142253e10 {
extern void FUN_14224f610(uint64_t, uint64_t);
extern void FUN_142254c80(uint64_t, uint64_t, uint64_t);

void FUN_142253e10(int64_t *argument1,uint64_t argument2)
{
  FUN_142254c80((uint64_t)(argument1), (uint64_t)(argument1), (uint64_t)(argument1[1] + 1));
  FUN_14224f610((uint64_t)(*argument1 + (argument1[1] * 5 + -5) * 8), (uint64_t)(argument2));
  return;
}
}   // namespace f4m_142253e10

// @f4 0x142253e60
namespace f4m_142253e60 {
namespace Scaleform
{
    typedef size_t UPInt;

    class MemoryHeap;


    template<class T, int SID>
    struct AllocatorDH
    {
        static void Construct(void* p, const T& source)
        {
            ::new (p) T(source);
        }

        static void ConstructArray(void* p, UPInt count)
        {
            T* pdata = static_cast<T*>(p);
            for (UPInt i = 0; i < count; ++i)
                ::new (pdata + i) T;
        }
    };

    struct ArrayDefaultPolicy
    {
        UPInt Capacity;

        UPInt GetCapacity() const { return Capacity; }
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayDataBase
    {
        void Reserve(const void* pheapAddr, UPInt newCapacity);

        void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
        {
            UPInt oldSize = Size;
            if (newSize < oldSize)
            {
                if (newSize < (Policy.GetCapacity() >> 1))
                {
                    Reserve(pheapAddr, newSize);
                }
            }
            else if (newSize > Policy.GetCapacity())
            {
                Reserve(pheapAddr, newSize + (newSize >> 2));
            }
            Size = newSize;
        }

        T*         Data;
        UPInt      Size;
        SizePolicy Policy;
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayDataDH : ArrayDataBase<T, Allocator, SizePolicy>
    {
        typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;

        // src: PC_PDB_2019 0x142253e60
        void PushBack(const T& val)
        {
            BaseType::ResizeNoConstruct(pHeap, this->Size + 1);
            Allocator::Construct(this->Data + this->Size - 1, val);
        }

        const MemoryHeap* pHeap;
    };

    template void ArrayDataDH<long, AllocatorDH<long, 2>, ArrayDefaultPolicy>::PushBack(long const& val);
}
}   // namespace f4m_142253e60

// @f4 0x142253ee0
namespace f4m_142253ee0 {
namespace Scaleform
{
    typedef size_t UPInt;

    class MemoryHeap;


    template<class T, int SID>
    struct AllocatorDH
    {
        static void Construct(void* p, const T& source)
        {
            ::new (p) T(source);
        }

        static void ConstructArray(void* p, UPInt count)
        {
            T* pdata = static_cast<T*>(p);
            for (UPInt i = 0; i < count; ++i)
                ::new (pdata + i) T;
        }
    };

    struct ArrayDefaultPolicy
    {
        UPInt Capacity;

        UPInt GetCapacity() const { return Capacity; }
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayDataBase
    {
        void Reserve(const void* pheapAddr, UPInt newCapacity);

        void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
        {
            UPInt oldSize = Size;
            if (newSize < oldSize)
            {
                if (newSize < (Policy.GetCapacity() >> 1))
                {
                    Reserve(pheapAddr, newSize);
                }
            }
            else if (newSize > Policy.GetCapacity())
            {
                Reserve(pheapAddr, newSize + (newSize >> 2));
            }
            Size = newSize;
        }

        T*         Data;
        UPInt      Size;
        SizePolicy Policy;
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayDataDH : ArrayDataBase<T, Allocator, SizePolicy>
    {
        typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;

        // src: PC_PDB_2019 0x142253ee0
        void PushBack(const T& val)
        {
            BaseType::ResizeNoConstruct(pHeap, this->Size + 1);
            Allocator::Construct(this->Data + this->Size - 1, val);
        }

        const MemoryHeap* pHeap;
    };

    template void ArrayDataDH<double, AllocatorDH<double, 2>, ArrayDefaultPolicy>::PushBack(double const& val);
}
}   // namespace f4m_142253ee0

// @f4 0x142253f60
namespace f4m_142253f60 {
struct Object;
struct Object2;

struct Object
{
    unsigned char m0; // +0x0
};

struct Object2
{
    uint8_t pad0[0x18];
    unsigned char m18; // +0x18
};

void FUN_142253e60(void*, void*);
Object* FUN_1422c07e0(void*, void*);

void FUN_142253f60(Object2* apArg1, void* apArg2)
{
    __int64 tmp;
    if ((FUN_1422c07e0(apArg1, &tmp))->m0 != 0)
    {
        FUN_142253e60(&apArg1->m18, apArg2);
    }
}
}   // namespace f4m_142253f60

// @f4 0x142253fa0
namespace f4m_142253fa0 {
struct Object;
struct Object2;

struct Object
{
    unsigned char m0; // +0x0
};

struct Object2
{
    uint8_t pad0[0x18];
    unsigned char m18; // +0x18
};

void FUN_142253ee0(void*, void*);
Object* FUN_1422c07e0(void*, void*);

void FUN_142253fa0(Object2* apArg1, void* apArg2)
{
    __int64 tmp;
    if ((FUN_1422c07e0(apArg1, &tmp))->m0 != 0)
    {
        FUN_142253ee0(&apArg1->m18, apArg2);
    }
}
}   // namespace f4m_142253fa0

// @f4 0x142253fe0
namespace f4m_142253fe0 {
struct Object_142254070;

struct Object2_142253fe0 {
    double* data;           
    uint64_t size;          
    uint64_t capacity;      
};

struct Container_142253fe0 {
    uint8_t unk00[0x18];    
    Object2_142253fe0 array;  
    uint64_t alloc;         
};

struct Object_142253fe0 {
    uint8_t unk00[0x40];              
    Container_142253fe0 container;    
};
uint8_t* FUN_1422c07e0(Object_142254070*, uint32_t*);
void FUN_142254800(Object2_142253fe0* array, uint64_t alloc, uint64_t newCapacity);

void FUN_142253fe0(Object_142253fe0* object, double value)
{
    uint32_t scratch;
    Container_142253fe0* container = &object->container;

    if (!*reinterpret_cast<bool*>(FUN_1422c07e0(reinterpret_cast<Object_142254070*>(container), &scratch)))
        return;

    uint64_t count = container->array.size;
    uint64_t alloc = container->alloc;
    uint64_t newCount = count + 1;

    if (newCount < count)
    {
        if (newCount < container->array.capacity / 2)
            FUN_142254800(&container->array, alloc, newCount);
    }
    else if (newCount > container->array.capacity)
    {
        FUN_142254800(&container->array, alloc, newCount + newCount / 4);
    }

    double* data = container->array.data;
    container->array.size = newCount;
    double* slot = data + (newCount - 1);
    if (slot)
        *slot = value;
}
}   // namespace f4m_142253fe0
