// src/f4staging/f4blk_142410000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x142415070
namespace f4m_142415070 {
struct Shared_142415070 {
    char pad[0x18];
    int refCount;
};

// Temporary holding a shared block (released after use).
struct Temp_142415070 {
    void* pad0;
    Shared_142415070* shared;
};

struct Info_142415070 {
    char pad[0xfc];
    uint32_t flags;
};

struct Source_142415070 {
    char pad[0x60];
    Info_142415070* info;
};

struct Services_142415070 {
    char pad[0x80];
    void* settings;
};

struct Owner_142415070 {
    char pad[0x28];
    Services_142415070* services;
};

Temp_142415070* FUN_14205fb80(Temp_142415070* out, int id, void* arg);
void FUN_1420d83e0(void* arg, Temp_142415070* text);
void FUN_1421aca00(Shared_142415070* shared);

void FUN_142415070(Owner_142415070* self, uint8_t* out, Source_142415070* source)
{
    if (!source) {
        void* settings = self->services->settings;
        Temp_142415070 temp;
        FUN_1420d83e0(settings, FUN_14205fb80(&temp, 0x5e3, settings));
        Shared_142415070* shared = temp.shared;
        if (--shared->refCount == 0)
            FUN_1421aca00(shared);
        return;
    }
    *out = (source->info->flags >> 3) & 1;
}
}   // namespace f4m_142415070

// @f4 0x1424150e0
namespace f4m_1424150e0 {
// The object holding the value source.  src: reasoned name
struct Object
{
    uint8_t pad000[0x60];
    void*   field60;   // +0x60
};

// Returns the value as a float.  src: reasoned name
extern "C" float FUN_1421e64a0(void* p);

// Reads the value and stores it as a double.  src: reasoned name
void FUN_1424150e0(void* unused, double* out, Object* obj)
{
    if (obj == NULL)
        return;
    *out = (double)FUN_1421e64a0(obj->field60);
}
}   // namespace f4m_1424150e0

// @f4 0x142415110
namespace f4m_142415110 {
// One reference-counted string-pool entry; the count sits at +0x18.
// src: reasoned name
struct StringEntry
{
    unsigned char unknown00[0x18];
    long refCount;  // +0x18
};

extern "C" void FUN_1421aca00(StringEntry* apEntry);

// An 8-byte handle to a string-pool entry.  src: reasoned name
struct StringHandle
{
    StringEntry* m_pEntry;  // +0x00

    StringHandle(StringEntry* apEntry)
        : m_pEntry(apEntry)
    {
        ++m_pEntry->refCount;
    }

    StringHandle(const StringHandle& aOther)
        : m_pEntry(aOther.m_pEntry)
    {
        ++m_pEntry->refCount;
    }

    ~StringHandle()
    {
        StringEntry* pEntry = m_pEntry;
        if (--pEntry->refCount == 0)
            FUN_1421aca00(pEntry);
    }

    StringHandle& operator=(const StringHandle& aOther)
    {
        ++aOther.m_pEntry->refCount;
        StringEntry* pOld = m_pEntry;
        if (--pOld->refCount == 0)
            FUN_1421aca00(pOld);
        m_pEntry = aOther.m_pEntry;
        return *this;
    }
};

// The block that carries the shared empty-string entry at +0x40.
// src: reasoned name
struct StringBlock
{
    unsigned char unknown00[0x40];
    StringEntry entry;  // +0x40
};

// The manager chain that reaches the block.  src: reasoned name
struct StringBlockTable
{
    unsigned char unknown00[0x208];
    StringBlock* m_pBlock;  // +0x208
};

struct StringManager10
{
    unsigned char unknown00[0x10];
    StringBlockTable* m_pTable;  // +0x10
};

struct StringManager80
{
    unsigned char unknown00[0x80];
    StringManager10* m_pManager;  // +0x80
};

// The object the string is taken from.  src: reasoned name
struct StringSource
{
    unsigned char unknown00[0x60];
    void* m_pField60;  // +0x60
};

// The object owning the manager.  src: reasoned name
struct StringOwner
{
    unsigned char unknown00[0x28];
    StringManager80* m_pManager;  // +0x28
};

extern "C" void* FUN_1421e64f0(void* apField);
extern "C" void* FUN_1421ab6f0(StringHandle* apDest, const char* apFound);

// Assigns the source object's string, or the shared empty string when the
// source has none.  src: reasoned name
void StringOwner_Assign(StringOwner* self, StringHandle* apDest, StringSource* apSource)
{
    if (!apSource)
        return;

    const char* found = (const char*)FUN_1421e64f0(apSource->m_pField60);
    if (found)
    {
        FUN_1421ab6f0(apDest, found);
        return;
    }

    StringEntry* pEntry = (StringEntry*)((char*)self->m_pManager->m_pManager->m_pTable->m_pBlock + 0x40);
    StringHandle temp(pEntry);
    *apDest = temp;
}
}   // namespace f4m_142415110

// @f4 0x142415190
namespace f4m_142415190 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;
struct Object8;
struct Object9;

struct Object
{
    uint8_t pad0[0x28];
    Object2* m28;
    void FUN_142415190(Object9* apArg2, Object5* apArg3);
};

struct Object2
{
    uint8_t pad0[0x80];
    Object4* m80;
};

struct Object3
{
    uint8_t pad0[0x18];
    int m18;
};

struct Object4
{
    uint8_t pad0[0x3c0];
    unsigned char m3c0;
};

struct Object5
{
    uint8_t pad0[0x60];
    Object6* m60;
};

struct Object6
{
    uint8_t pad0[0xe0];
    Object7* me0;
};

struct Object7
{
    uint8_t pad0[0xd8];
    Object8* md8;
};

struct Object8
{
    uint8_t pad0[0x90];
    int m90;
};

struct Object9
{
    int m0;
};

struct StackObj20
{
    uint8_t pad0[0x8];
    Object3* m8;
};

void* FUN_14205fb80(void*, int32_t, void*);
void* FUN_1420d83e0(void*, void*);
void FUN_1421aca00(Object3*);

void Object::FUN_142415190(Object9* apArg2, Object5* apArg3)
{
    StackObj20 tmp;
    if (!apArg3)
    {
        auto t1 = (&this->m28->m80)[0];
        void* value = this->m28->m80;
        void* result = FUN_14205fb80(&tmp, 0x5e3, t1);
        FUN_1420d83e0(value, result);
        Object3* node = tmp.m8;
        if (--node->m18 == 0)
        {
            FUN_1421aca00(node);
        }
        return;
    }
    if (this->m28->m80->m3c0 != 0 && apArg3->m60->me0->md8)
    {
        (&apArg2->m0)[0] = apArg3->m60->me0->md8->m90;
    }
}
}   // namespace f4m_142415190

// @f4 0x142415220
namespace f4m_142415220 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;
struct Object8;
struct Object9;

struct Object
{
    uint8_t pad0[0x28];
    Object2* m28;
};

struct Object2
{
    uint8_t pad0[0x80];
    Object4* m80;
};

struct Object3
{
    uint8_t pad0[0x18];
    uint32_t m18;
};

struct Object4
{
    bool pad0[0x3c0];
    uint8_t m3c0;
};

struct Object5
{
    bool pad0[0x60];
    Object6* m60;
};

struct Object6
{
    uint8_t pad0[0xe0];
    Object7* me0;
};

struct Object7
{
    uint8_t pad0[0xd8];
    Object8* md8;
};

struct Object8
{
    uint8_t pad0[0x94];
    uint32_t m94;
};

struct Object9
{
    int m0;
};

struct StackObj20
{
    uint8_t pad0[0x8];
    Object3* m8;
};

void* FUN_14205fb80(void*, int, void*);
void* FUN_1420d83e0(void*, void*);
void FUN_1421aca00(void*);

void FUN_142415220(Object* apArg1, Object9* apArg2, Object5* apArg3)
{
    StackObj20 tmp;
    if (apArg3 == nullptr)
    {
        Object4* t2 = apArg1->m28->m80;
        FUN_1420d83e0(t2, FUN_14205fb80(&tmp, 0x5e3, t2));
        Object3* node = tmp.m8;
        if (--node->m18 == 0)
        {
            FUN_1421aca00(node);
        }
        return;
    }
    if (apArg1->m28->m80->m3c0 && apArg3->m60->me0->md8)
    {
        apArg2->m0 = apArg3->m60->me0->md8->m94;
    }
}
}   // namespace f4m_142415220

// @f4 0x1424152b0
namespace f4m_1424152b0 {
namespace Scaleform { namespace GFx {

class ASString;

namespace AS3 {

class VM
{
public:
    void GetStackTraceASString(ASString& stackTrace, const char* linePrefix) const;
};

class Traits
{
public:
    VM& GetVM() const { return *vm; }

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48;
    uint64_t unk50, unk58, unk60, unk68, unk70, unk78;
    VM* vm;   // +0x80
};

namespace Classes { namespace fl_gfx {

class SystemEx
{
public:
    void getStackTrace(ASString& result);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* traits;   // +0x28
};

// src: STRING "getStackTrace" (method of the ActionScript class SystemEx)
void SystemEx::getStackTrace(ASString& result)
{
    traits->GetVM().GetStackTraceASString(result, "\t");
}

} }   // namespace Classes::fl_gfx

} } }   // namespace Scaleform::GFx::AS3
}   // namespace f4m_1424152b0

// @f4 0x142415550
namespace f4m_142415550 {
namespace Scaleform { namespace GFx {

class DisplayObjectBase
{
public:
    enum { Mask_TopmostLevel = 0x02, Mask_InteractiveObject = 0x80 };
    bool IsInteractiveObject() const { return (flags & Mask_InteractiveObject) != 0; }
    bool IsTopmostLevelFlagSet() const { return (flags & Mask_TopmostLevel) != 0; }
    void SetTopmostLevelFlag(bool topmost)
    {
        if (topmost)
            flags |= Mask_TopmostLevel;
        else
            flags &= ~Mask_TopmostLevel;
    }

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48;
    uint64_t unk50, unk58, unk60;
    uint16_t unk68;
    uint16_t flags;   // +0x6A
    uint32_t unk6C;
};

class InteractiveObject : public DisplayObjectBase
{
public:
    enum { Flag_HitTestDisable = 0x800 };
    bool IsHitTestDisabled() const { return (interactiveFlags & Flag_HitTestDisable) != 0; }
    void SetHitTestDisable(bool disable)
    {
        if (disable)
            interactiveFlags |= Flag_HitTestDisable;
        else
            interactiveFlags &= ~Flag_HitTestDisable;
    }

    uint64_t unk70, unk78, unk80, unk88, unk90, unk98, unkA0, unkA8, unkB0;
    uint32_t interactiveFlags;   // +0xB8
};

namespace AS3 {

class Value;

namespace Instances { namespace fl_display {
class InteractiveObject
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48;
    uint64_t unk50, unk58;
    DisplayObjectBase* pDispObj;   // +0x60
};
} }

namespace Classes { namespace fl_gfx {

class InteractiveObjectEx
{
public:
    void getTopmostLevel(bool& result, Instances::fl_display::InteractiveObject* object);

    uint64_t unk00, unk08, unk10, unk18, unk20;
};

// src: STRING "getTopmostLevel" (method of the ActionScript class InteractiveObjectEx)
void InteractiveObjectEx::getTopmostLevel(bool& result, Instances::fl_display::InteractiveObject* object)
{
    if (object && object->pDispObj && object->pDispObj->IsInteractiveObject())
        result = object->pDispObj->IsTopmostLevelFlagSet();
    else
        result = false;
}

} }   // namespace Classes::fl_gfx

} } }   // namespace Scaleform::GFx::AS3
}   // namespace f4m_142415550

// @f4 0x142415580
namespace f4m_142415580 {
struct StringNode_142415580
{
    char pad00[0x18];
    int refCount;                   // 0x18
};

void FUN_1421aca00(StringNode_142415580* node);

struct StringHolder_142415580
{
    void* unknown00;
    StringNode_142415580* node;     // 0x08

};

struct Format_142415580
{
    char pad00[0x149];
    uint8_t flags;                  // 0x149
};

struct Style_142415580
{
    char pad00[0xe0];
    Format_142415580* format;       // 0xe0
};

struct Source_142415580
{
    char pad00[0x60];
    Style_142415580* style;         // 0x60
};

struct Vm_142415580
{
    char pad00[0x80];
    void* handler;                  // 0x80
};

struct Env_142415580
{
    char pad00[0x28];
    Vm_142415580* vm;               // 0x28
};

StringHolder_142415580* FUN_14205fb80(StringHolder_142415580* out, uint32_t code, void* handler);
void FUN_1420d83e0(void* handler, StringHolder_142415580* message);
void FUN_1421aca00(StringNode_142415580* node);
void FUN_1421ab6f0(void* result, const char* name);

extern const char DAT_142d19ca4[];
extern const char DAT_142c9c200[];
extern const char DAT_142d149a8[];
extern const char DAT_142dda3cc[];

void FUN_142415580(Env_142415580* env, void* result, Source_142415580* source)
{
    if (!source)
    {
        void* handler = env->vm->handler;
        StringHolder_142415580 text;
        StringHolder_142415580* t = FUN_14205fb80(&text, 0x5e3, handler);
        FUN_1420d83e0(handler, t);
        StringNode_142415580* node = text.node;
        if (--node->refCount == 0)
            FUN_1421aca00(node);
        return;
    }
    switch ((source->style->format->flags >> 2) & 3)
    {
    case 1:
        FUN_1421ab6f0(result, DAT_142d19ca4);
        break;
    case 2:
        FUN_1421ab6f0(result, DAT_142dda3cc);
        break;
    case 3:
        FUN_1421ab6f0(result, DAT_142d149a8);
        break;
    default:
        FUN_1421ab6f0(result, DAT_142c9c200);
        break;
    }
}
}   // namespace f4m_142415580

// @f4 0x142415650
namespace f4m_142415650 {
struct StringNode_142415650
{
    char pad00[0x18];
    int refCount;                   // 0x18
};

void FUN_1421aca00(StringNode_142415650* node);

struct StringHolder_142415650
{
    void* unknown00;
    StringNode_142415650* node;     // 0x08

};

struct Format_142415650
{
    char pad00[0x148];
    uint8_t flags148;               // 0x148
    uint8_t flags;                  // 0x149
};

struct Style_142415650
{
    char pad00[0xe0];
    Format_142415650* format;       // 0xe0
};

struct Source_142415650
{
    char pad00[0x60];
    Style_142415650* style;         // 0x60
};

struct Vm_142415650
{
    char pad00[0x80];
    void* handler;                  // 0x80
};

struct Env_142415650
{
    char pad00[0x28];
    Vm_142415650* vm;               // 0x28
};

StringHolder_142415650* FUN_14205fb80(StringHolder_142415650* out, uint32_t code, void* handler);
void FUN_1420d83e0(void* handler, StringHolder_142415650* message);
void FUN_1421aca00(StringNode_142415650* node);
void FUN_1421ab6f0(void* result, const char* name);

extern const char DAT_142d19ca4[];

void FUN_142415650(Env_142415650* env, void* result, Source_142415650* source)
{
    if (!source)
    {
        void* handler = env->vm->handler;
        StringHolder_142415650 text;
        StringHolder_142415650* t = FUN_14205fb80(&text, 0x5e3, handler);
        FUN_1420d83e0(handler, t);
        StringNode_142415650* node = text.node;
        if (--node->refCount == 0)
            FUN_1421aca00(node);
        return;
    }
    Format_142415650* format = source->style->format;
    if (!(format->flags148 & 2))
    {
        FUN_1421ab6f0(result, "none");
        return;
    }
    switch ((format->flags >> 2) & 3)
    {
    case 1:
        FUN_1421ab6f0(result, DAT_142d19ca4);
        break;
    case 2:
        FUN_1421ab6f0(result, "bottom");
        break;
    case 3:
        FUN_1421ab6f0(result, "center");
        break;
    default:
        FUN_1421ab6f0(result, "none");
        break;
    }
}
}   // namespace f4m_142415650

// @f4 0x142415740
namespace f4m_142415740 {
// The object reached through the extra field.
struct Holder
{
    unsigned char pad60[0x60];
    void* value;              // 0x60
};

extern "C" uint8_t FUN_1421e7280(void* value);

// Writes the holder's value byte into the output slot when a holder is present.
extern "C" void FUN_142415740(void* unused, uint8_t* out, Holder* holder)
{
    if (holder != 0)
        *out = FUN_1421e7280(holder->value);
}
}   // namespace f4m_142415740

// @f4 0x142415760
namespace f4m_142415760 {
void FUN_142415760(void*, unsigned char* result)
{
    *result = 1;
}
}   // namespace f4m_142415760

// @f4 0x142415ac0
namespace f4m_142415ac0 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

struct Object_142415ac0;
struct Object2_142415ac0;
struct Object3_142415ac0;
struct Object4_142415ac0;
struct Object5_142415ac0;
struct Object6_142415ac0;

struct Object_142415ac0
{
    uint8_t pad0[0x28];
    Object2_142415ac0* m28; // +0x28
};

struct Object2_142415ac0
{
    uint8_t pad0[0x80];
    Object3_142415ac0* m80; // +0x80
};

struct Object3_142415ac0
{
    uint8_t pad0[0x2d0];
    Object4_142415ac0* m2d0; // +0x2d0
    uint8_t pad2d8[0xe8];
    unsigned char m3c0; // +0x3c0
};

struct Object4_142415ac0
{
    uint8_t pad0[0x10];
    Object5_142415ac0* m10; // +0x10
};

struct Object5_142415ac0
{
    uint8_t pad0[0x2f80];
    int m2f80; // +0x2f80
};

struct Object6_142415ac0
{
    unsigned char m0; // +0x0
};


void FUN_142415ac0(Object_142415ac0* apArg1, Object6_142415ac0* apArg2)
{
    if (apArg1->m28->m80->m3c0 != 0)
    {
        apArg2->m0 = ((unsigned int)apArg1->m28->m80->m2d0->m10->m2f80 >> 0xb) & 1;
    }
}
}   // namespace f4m_142415ac0

// @f4 0x142415af0
namespace f4m_142415af0 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

struct Object_142415af0;
struct Object2_142415af0;
struct Object3_142415af0;
struct Object4_142415af0;
struct Object5_142415af0;

struct Object_142415af0
{
    uint8_t pad0[0x28];
    Object2_142415af0* m28; // +0x28
};

struct Object2_142415af0
{
    uint8_t pad0[0x80];
    Object3_142415af0* m80; // +0x80
};

struct Object3_142415af0
{
    uint8_t pad0[0x2d0];
    Object4_142415af0* m2d0; // +0x2d0
    uint8_t pad2d8[0xe8];
    unsigned char m3c0; // +0x3c0
};

struct Object4_142415af0
{
    uint8_t pad0[0x10];
    Object5_142415af0* m10; // +0x10
};

struct Object5_142415af0
{
    uint8_t pad0[0x2f80];
    int m2f80; // +0x2f80
};


void FUN_142415af0(Object_142415af0* apArg1, void* apArg2, unsigned char apArg3)
{
    if (apArg1->m28->m80->m3c0 != 0)
    {
        if (apArg3 != 0)
        {
            apArg1->m28->m80->m2d0->m10->m2f80 |= 0x800;
            return;
        }
        apArg1->m28->m80->m2d0->m10->m2f80 &= -0x801;
    }
}
}   // namespace f4m_142415af0

// @f4 0x142415b30
namespace f4m_142415b30 {
struct Object;
struct Type1_28;
struct Type2_80;
struct Type3_2d0;
class Type4_10;
struct Arg1;

struct Object
{
	char pad00[0x28];
	Type1_28* p28;
};

struct Type1_28
{
	char pad00[0x80];
	Type2_80* p80;
};

struct Type2_80
{
	char pad00[0x2d0];
	Type3_2d0* p2d0;
	char pad2d8[0xe8];
	unsigned char u3c0;
};

struct Type3_2d0
{
	char pad00[0x10];
	Type4_10* p10;
};

class Type4_10
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
	virtual void V30();
	virtual void V31();
	virtual void V32();
	virtual void V33();
	virtual void V34();
	virtual void V35();
	virtual void V36();
	virtual void V37();
	virtual void V38();
	virtual void V39();
	virtual void V40();
	virtual void V41();
	virtual void V42();
	virtual void V43();
	virtual void V44();
	virtual void V45();
	virtual unsigned int V46();
};

struct Arg1
{
	unsigned int u0;
};



void FUN_142415b30(Object* apThis, Arg1* apArg1)
{
	Type2_80* v0 = apThis->p28->p80;
	if (v0->u3c0)
	{
	unsigned int r0 = v0->p2d0->p10->V46();
	unsigned __int64 v1 = r0;
	apArg1->u0 = (unsigned int)v1;
	}
}
}   // namespace f4m_142415b30

// @f4 0x142415b70
namespace f4m_142415b70 {
namespace Scaleform { namespace GFx {

class MovieImpl
{
public:
    unsigned GetFocusGroupCount() const { return focusGroupCount; }

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48;
    uint64_t unk50, unk58, unk60, unk68, unk70, unk78, unk80, unk88, unk90, unk98;
    uint64_t unkA0, unkA8, unkB0, unkB8, unkC0, unkC8, unkD0, unkD8, unkE0, unkE8;
    uint64_t unkF0, unkF8, unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178, unk180, unk188;
    uint64_t unk190, unk198, unk1A0, unk1A8, unk1B0, unk1B8, unk1C0, unk1C8, unk1D0, unk1D8;
    uint64_t unk1E0, unk1E8, unk1F0, unk1F8, unk200, unk208, unk210, unk218, unk220, unk228;
    uint64_t unk230, unk238, unk240, unk248, unk250, unk258, unk260, unk268, unk270, unk278;
    uint64_t unk280, unk288, unk290, unk298, unk2A0, unk2A8, unk2B0, unk2B8, unk2C0, unk2C8;
    uint64_t unk2D0, unk2D8, unk2E0, unk2E8, unk2F0, unk2F8, unk300, unk308, unk310, unk318;
    uint64_t unk320, unk328, unk330, unk338, unk340, unk348, unk350, unk358, unk360, unk368;
    uint64_t unk370, unk378, unk380, unk388, unk390, unk398, unk3A0, unk3A8, unk3B0, unk3B8;
    uint64_t unk3C0, unk3C8, unk3D0, unk3D8, unk3E0, unk3E8, unk3F0, unk3F8, unk400, unk408;
    uint64_t unk410, unk418, unk420, unk428, unk430, unk438, unk440, unk448, unk450, unk458;
    uint64_t unk460, unk468, unk470, unk478, unk480, unk488, unk490, unk498, unk4A0, unk4A8;
    uint64_t unk4B0, unk4B8, unk4C0, unk4C8, unk4D0, unk4D8, unk4E0, unk4E8, unk4F0, unk4F8;
    uint64_t unk500, unk508, unk510, unk518, unk520, unk528, unk530, unk538, unk540, unk548;
    uint64_t unk550, unk558, unk560, unk568, unk570, unk578, unk580, unk588, unk590, unk598;
    uint64_t unk5A0, unk5A8, unk5B0, unk5B8, unk5C0, unk5C8, unk5D0, unk5D8, unk5E0, unk5E8;
    uint64_t unk5F0, unk5F8, unk600, unk608, unk610, unk618, unk620, unk628, unk630, unk638;
    uint64_t unk640, unk648, unk650, unk658, unk660, unk668, unk670, unk678, unk680, unk688;
    uint64_t unk690, unk698, unk6A0, unk6A8, unk6B0, unk6B8, unk6C0, unk6C8, unk6D0, unk6D8;
    uint64_t unk6E0, unk6E8, unk6F0, unk6F8, unk700, unk708, unk710, unk718, unk720, unk728;
    uint64_t unk730, unk738, unk740, unk748, unk750, unk758, unk760, unk768, unk770, unk778;
    uint64_t unk780, unk788, unk790, unk798, unk7A0, unk7A8, unk7B0, unk7B8, unk7C0, unk7C8;
    uint64_t unk7D0, unk7D8, unk7E0, unk7E8, unk7F0, unk7F8, unk800, unk808, unk810, unk818;
    uint64_t unk820, unk828, unk830, unk838, unk840, unk848, unk850, unk858, unk860, unk868;
    uint64_t unk870, unk878, unk880, unk888, unk890, unk898, unk8A0, unk8A8, unk8B0, unk8B8;
    uint64_t unk8C0, unk8C8, unk8D0, unk8D8, unk8E0, unk8E8, unk8F0, unk8F8, unk900, unk908;
    uint64_t unk910, unk918, unk920, unk928, unk930, unk938, unk940, unk948, unk950, unk958;
    uint64_t unk960, unk968, unk970, unk978, unk980, unk988, unk990, unk998, unk9A0, unk9A8;
    uint64_t unk9B0, unk9B8, unk9C0, unk9C8, unk9D0, unk9D8, unk9E0, unk9E8, unk9F0, unk9F8;
    uint64_t unkA00, unkA08, unkA10, unkA18, unkA20, unkA28, unkA30, unkA38, unkA40, unkA48;
    uint64_t unkA50, unkA58, unkA60, unkA68, unkA70, unkA78, unkA80, unkA88, unkA90, unkA98;
    uint64_t unkAA0, unkAA8, unkAB0, unkAB8, unkAC0, unkAC8, unkAD0, unkAD8, unkAE0, unkAE8;
    uint64_t unkAF0, unkAF8, unkB00, unkB08, unkB10, unkB18, unkB20, unkB28, unkB30, unkB38;
    uint64_t unkB40, unkB48, unkB50, unkB58, unkB60, unkB68, unkB70, unkB78, unkB80, unkB88;
    uint64_t unkB90, unkB98, unkBA0, unkBA8, unkBB0, unkBB8, unkBC0, unkBC8, unkBD0, unkBD8;
    uint64_t unkBE0, unkBE8, unkBF0, unkBF8, unkC00, unkC08, unkC10, unkC18, unkC20, unkC28;
    uint64_t unkC30, unkC38, unkC40, unkC48, unkC50, unkC58, unkC60, unkC68, unkC70, unkC78;
    uint64_t unkC80, unkC88, unkC90, unkC98, unkCA0, unkCA8, unkCB0, unkCB8, unkCC0, unkCC8;
    uint64_t unkCD0, unkCD8, unkCE0, unkCE8, unkCF0, unkCF8, unkD00, unkD08, unkD10, unkD18;
    uint64_t unkD20, unkD28, unkD30, unkD38, unkD40, unkD48, unkD50, unkD58, unkD60, unkD68;
    uint64_t unkD70, unkD78, unkD80, unkD88, unkD90, unkD98, unkDA0, unkDA8, unkDB0, unkDB8;
    uint64_t unkDC0, unkDC8, unkDD0, unkDD8, unkDE0, unkDE8, unkDF0, unkDF8, unkE00, unkE08;
    uint64_t unkE10, unkE18, unkE20, unkE28, unkE30, unkE38, unkE40, unkE48, unkE50, unkE58;
    uint64_t unkE60, unkE68, unkE70, unkE78, unkE80, unkE88, unkE90, unkE98, unkEA0, unkEA8;
    uint64_t unkEB0, unkEB8, unkEC0, unkEC8, unkED0, unkED8, unkEE0, unkEE8, unkEF0, unkEF8;
    uint64_t unkF00, unkF08, unkF10, unkF18, unkF20, unkF28, unkF30, unkF38, unkF40, unkF48;
    uint64_t unkF50, unkF58, unkF60, unkF68, unkF70, unkF78, unkF80, unkF88, unkF90, unkF98;
    uint64_t unkFA0, unkFA8, unkFB0, unkFB8, unkFC0, unkFC8, unkFD0, unkFD8, unkFE0, unkFE8;
    uint64_t unkFF0, unkFF8, unk1000, unk1008, unk1010, unk1018, unk1020, unk1028, unk1030, unk1038;
    uint64_t unk1040, unk1048, unk1050, unk1058, unk1060, unk1068, unk1070, unk1078, unk1080, unk1088;
    uint64_t unk1090, unk1098, unk10A0, unk10A8, unk10B0, unk10B8, unk10C0, unk10C8, unk10D0, unk10D8;
    uint64_t unk10E0, unk10E8, unk10F0, unk10F8, unk1100, unk1108, unk1110, unk1118, unk1120, unk1128;
    uint64_t unk1130, unk1138, unk1140, unk1148, unk1150, unk1158, unk1160, unk1168, unk1170, unk1178;
    uint64_t unk1180, unk1188, unk1190, unk1198, unk11A0, unk11A8, unk11B0, unk11B8, unk11C0, unk11C8;
    uint64_t unk11D0, unk11D8, unk11E0, unk11E8, unk11F0, unk11F8, unk1200, unk1208, unk1210, unk1218;
    uint64_t unk1220, unk1228, unk1230, unk1238, unk1240, unk1248, unk1250, unk1258, unk1260, unk1268;
    uint64_t unk1270, unk1278, unk1280, unk1288, unk1290, unk1298, unk12A0, unk12A8, unk12B0, unk12B8;
    uint64_t unk12C0, unk12C8, unk12D0, unk12D8, unk12E0, unk12E8, unk12F0, unk12F8, unk1300, unk1308;
    uint64_t unk1310, unk1318, unk1320, unk1328, unk1330, unk1338, unk1340, unk1348, unk1350, unk1358;
    uint64_t unk1360, unk1368, unk1370, unk1378, unk1380, unk1388, unk1390, unk1398, unk13A0, unk13A8;
    uint64_t unk13B0, unk13B8, unk13C0, unk13C8, unk13D0, unk13D8, unk13E0, unk13E8, unk13F0, unk13F8;
    uint64_t unk1400, unk1408, unk1410, unk1418, unk1420, unk1428, unk1430, unk1438, unk1440, unk1448;
    uint64_t unk1450, unk1458, unk1460, unk1468, unk1470, unk1478, unk1480, unk1488, unk1490, unk1498;
    uint64_t unk14A0, unk14A8, unk14B0, unk14B8, unk14C0, unk14C8, unk14D0, unk14D8, unk14E0, unk14E8;
    uint64_t unk14F0, unk14F8, unk1500, unk1508, unk1510, unk1518, unk1520, unk1528, unk1530, unk1538;
    uint64_t unk1540, unk1548, unk1550, unk1558, unk1560, unk1568, unk1570, unk1578, unk1580, unk1588;
    uint64_t unk1590, unk1598, unk15A0, unk15A8, unk15B0, unk15B8, unk15C0, unk15C8, unk15D0, unk15D8;
    uint64_t unk15E0, unk15E8, unk15F0, unk15F8, unk1600, unk1608, unk1610, unk1618, unk1620, unk1628;
    uint64_t unk1630, unk1638, unk1640, unk1648, unk1650, unk1658, unk1660, unk1668, unk1670, unk1678;
    uint64_t unk1680, unk1688, unk1690, unk1698, unk16A0, unk16A8, unk16B0, unk16B8, unk16C0, unk16C8;
    uint64_t unk16D0, unk16D8, unk16E0, unk16E8, unk16F0, unk16F8, unk1700, unk1708, unk1710, unk1718;
    uint64_t unk1720, unk1728, unk1730, unk1738, unk1740, unk1748, unk1750, unk1758, unk1760, unk1768;
    uint64_t unk1770, unk1778, unk1780, unk1788, unk1790, unk1798, unk17A0, unk17A8, unk17B0, unk17B8;
    uint64_t unk17C0, unk17C8, unk17D0, unk17D8, unk17E0, unk17E8, unk17F0, unk17F8, unk1800, unk1808;
    uint64_t unk1810, unk1818, unk1820, unk1828, unk1830, unk1838, unk1840, unk1848, unk1850, unk1858;
    uint64_t unk1860, unk1868, unk1870, unk1878, unk1880, unk1888, unk1890, unk1898, unk18A0, unk18A8;
    uint64_t unk18B0, unk18B8, unk18C0, unk18C8, unk18D0, unk18D8, unk18E0, unk18E8, unk18F0, unk18F8;
    uint64_t unk1900, unk1908, unk1910, unk1918, unk1920, unk1928, unk1930, unk1938, unk1940, unk1948;
    uint64_t unk1950, unk1958, unk1960, unk1968, unk1970, unk1978, unk1980, unk1988, unk1990, unk1998;
    uint64_t unk19A0, unk19A8, unk19B0, unk19B8, unk19C0, unk19C8, unk19D0, unk19D8, unk19E0, unk19E8;
    uint64_t unk19F0, unk19F8, unk1A00, unk1A08, unk1A10, unk1A18, unk1A20, unk1A28, unk1A30, unk1A38;
    uint64_t unk1A40, unk1A48, unk1A50, unk1A58, unk1A60, unk1A68, unk1A70, unk1A78, unk1A80, unk1A88;
    uint64_t unk1A90, unk1A98, unk1AA0, unk1AA8, unk1AB0, unk1AB8, unk1AC0, unk1AC8, unk1AD0, unk1AD8;
    uint64_t unk1AE0, unk1AE8, unk1AF0, unk1AF8, unk1B00, unk1B08, unk1B10, unk1B18, unk1B20, unk1B28;
    uint64_t unk1B30, unk1B38, unk1B40, unk1B48, unk1B50, unk1B58, unk1B60, unk1B68, unk1B70, unk1B78;
    uint64_t unk1B80, unk1B88, unk1B90, unk1B98, unk1BA0, unk1BA8, unk1BB0, unk1BB8, unk1BC0, unk1BC8;
    uint64_t unk1BD0, unk1BD8, unk1BE0, unk1BE8, unk1BF0, unk1BF8, unk1C00, unk1C08, unk1C10, unk1C18;
    uint64_t unk1C20, unk1C28, unk1C30, unk1C38, unk1C40, unk1C48, unk1C50, unk1C58, unk1C60, unk1C68;
    uint64_t unk1C70, unk1C78, unk1C80, unk1C88, unk1C90, unk1C98, unk1CA0, unk1CA8, unk1CB0, unk1CB8;
    uint64_t unk1CC0, unk1CC8, unk1CD0, unk1CD8, unk1CE0, unk1CE8, unk1CF0, unk1CF8, unk1D00, unk1D08;
    uint64_t unk1D10, unk1D18, unk1D20, unk1D28, unk1D30, unk1D38, unk1D40, unk1D48, unk1D50, unk1D58;
    uint64_t unk1D60, unk1D68, unk1D70, unk1D78, unk1D80, unk1D88, unk1D90, unk1D98, unk1DA0, unk1DA8;
    uint64_t unk1DB0, unk1DB8, unk1DC0, unk1DC8, unk1DD0, unk1DD8, unk1DE0, unk1DE8, unk1DF0, unk1DF8;
    uint64_t unk1E00, unk1E08, unk1E10, unk1E18, unk1E20, unk1E28, unk1E30, unk1E38, unk1E40, unk1E48;
    uint64_t unk1E50, unk1E58, unk1E60, unk1E68, unk1E70, unk1E78, unk1E80, unk1E88, unk1E90, unk1E98;
    uint64_t unk1EA0, unk1EA8, unk1EB0, unk1EB8, unk1EC0, unk1EC8, unk1ED0, unk1ED8, unk1EE0, unk1EE8;
    uint64_t unk1EF0, unk1EF8, unk1F00, unk1F08, unk1F10, unk1F18, unk1F20, unk1F28, unk1F30, unk1F38;
    uint64_t unk1F40, unk1F48, unk1F50, unk1F58, unk1F60, unk1F68, unk1F70, unk1F78, unk1F80, unk1F88;
    uint64_t unk1F90, unk1F98, unk1FA0, unk1FA8, unk1FB0, unk1FB8, unk1FC0, unk1FC8, unk1FD0, unk1FD8;
    uint64_t unk1FE0, unk1FE8, unk1FF0, unk1FF8, unk2000, unk2008, unk2010, unk2018, unk2020, unk2028;
    uint64_t unk2030, unk2038, unk2040, unk2048, unk2050, unk2058, unk2060, unk2068, unk2070, unk2078;
    uint64_t unk2080, unk2088, unk2090, unk2098, unk20A0, unk20A8, unk20B0, unk20B8, unk20C0, unk20C8;
    uint64_t unk20D0, unk20D8, unk20E0, unk20E8, unk20F0, unk20F8, unk2100, unk2108, unk2110, unk2118;
    uint64_t unk2120, unk2128, unk2130, unk2138, unk2140, unk2148, unk2150, unk2158, unk2160, unk2168;
    uint64_t unk2170, unk2178, unk2180, unk2188, unk2190, unk2198, unk21A0, unk21A8, unk21B0, unk21B8;
    uint64_t unk21C0, unk21C8, unk21D0, unk21D8, unk21E0, unk21E8, unk21F0, unk21F8, unk2200, unk2208;
    uint64_t unk2210, unk2218, unk2220, unk2228, unk2230, unk2238, unk2240, unk2248, unk2250, unk2258;
    uint64_t unk2260, unk2268, unk2270, unk2278, unk2280, unk2288, unk2290, unk2298, unk22A0, unk22A8;
    uint64_t unk22B0, unk22B8, unk22C0, unk22C8, unk22D0, unk22D8, unk22E0, unk22E8, unk22F0, unk22F8;
    uint64_t unk2300, unk2308, unk2310, unk2318, unk2320, unk2328, unk2330, unk2338, unk2340, unk2348;
    uint64_t unk2350, unk2358, unk2360, unk2368, unk2370, unk2378, unk2380, unk2388, unk2390, unk2398;
    uint64_t unk23A0, unk23A8, unk23B0, unk23B8, unk23C0, unk23C8, unk23D0, unk23D8, unk23E0, unk23E8;
    uint64_t unk23F0, unk23F8, unk2400, unk2408, unk2410, unk2418, unk2420, unk2428, unk2430, unk2438;
    uint64_t unk2440, unk2448, unk2450, unk2458, unk2460, unk2468, unk2470, unk2478, unk2480, unk2488;
    uint64_t unk2490, unk2498, unk24A0, unk24A8, unk24B0, unk24B8, unk24C0, unk24C8, unk24D0, unk24D8;
    uint64_t unk24E0, unk24E8, unk24F0, unk24F8, unk2500, unk2508, unk2510, unk2518, unk2520, unk2528;
    uint64_t unk2530, unk2538, unk2540, unk2548, unk2550, unk2558, unk2560, unk2568, unk2570, unk2578;
    uint64_t unk2580, unk2588, unk2590, unk2598, unk25A0, unk25A8, unk25B0, unk25B8, unk25C0, unk25C8;
    uint64_t unk25D0, unk25D8, unk25E0, unk25E8, unk25F0, unk25F8, unk2600, unk2608, unk2610, unk2618;
    uint64_t unk2620, unk2628, unk2630, unk2638, unk2640, unk2648, unk2650, unk2658, unk2660, unk2668;
    uint64_t unk2670, unk2678, unk2680, unk2688, unk2690, unk2698, unk26A0, unk26A8, unk26B0, unk26B8;
    uint64_t unk26C0, unk26C8, unk26D0, unk26D8, unk26E0, unk26E8, unk26F0, unk26F8, unk2700, unk2708;
    uint64_t unk2710, unk2718, unk2720, unk2728, unk2730, unk2738, unk2740, unk2748, unk2750, unk2758;
    uint64_t unk2760, unk2768, unk2770, unk2778, unk2780, unk2788, unk2790, unk2798, unk27A0, unk27A8;
    uint64_t unk27B0, unk27B8, unk27C0, unk27C8, unk27D0, unk27D8, unk27E0, unk27E8, unk27F0, unk27F8;
    uint64_t unk2800, unk2808, unk2810, unk2818, unk2820, unk2828, unk2830, unk2838, unk2840, unk2848;
    uint64_t unk2850, unk2858, unk2860, unk2868, unk2870, unk2878, unk2880, unk2888, unk2890, unk2898;
    uint64_t unk28A0, unk28A8, unk28B0, unk28B8, unk28C0, unk28C8, unk28D0, unk28D8, unk28E0, unk28E8;
    uint64_t unk28F0, unk28F8, unk2900, unk2908, unk2910, unk2918, unk2920, unk2928, unk2930, unk2938;
    uint64_t unk2940, unk2948, unk2950, unk2958, unk2960, unk2968, unk2970, unk2978, unk2980, unk2988;
    uint64_t unk2990, unk2998, unk29A0, unk29A8, unk29B0, unk29B8, unk29C0, unk29C8, unk29D0, unk29D8;
    uint64_t unk29E0, unk29E8, unk29F0, unk29F8, unk2A00, unk2A08, unk2A10, unk2A18, unk2A20, unk2A28;
    uint64_t unk2A30, unk2A38, unk2A40, unk2A48, unk2A50, unk2A58, unk2A60, unk2A68, unk2A70, unk2A78;
    uint64_t unk2A80, unk2A88, unk2A90, unk2A98, unk2AA0, unk2AA8, unk2AB0, unk2AB8, unk2AC0, unk2AC8;
    uint64_t unk2AD0, unk2AD8, unk2AE0, unk2AE8, unk2AF0, unk2AF8, unk2B00, unk2B08, unk2B10, unk2B18;
    uint64_t unk2B20, unk2B28, unk2B30, unk2B38, unk2B40, unk2B48, unk2B50, unk2B58, unk2B60, unk2B68;
    uint64_t unk2B70, unk2B78, unk2B80, unk2B88, unk2B90, unk2B98, unk2BA0, unk2BA8, unk2BB0, unk2BB8;
    uint64_t unk2BC0, unk2BC8, unk2BD0, unk2BD8, unk2BE0, unk2BE8, unk2BF0, unk2BF8, unk2C00, unk2C08;
    uint64_t unk2C10, unk2C18, unk2C20, unk2C28, unk2C30, unk2C38, unk2C40, unk2C48, unk2C50, unk2C58;
    uint64_t unk2C60, unk2C68, unk2C70, unk2C78, unk2C80, unk2C88, unk2C90, unk2C98, unk2CA0, unk2CA8;
    uint64_t unk2CB0, unk2CB8, unk2CC0, unk2CC8, unk2CD0, unk2CD8, unk2CE0, unk2CE8, unk2CF0, unk2CF8;
    uint64_t unk2D00, unk2D08, unk2D10, unk2D18, unk2D20, unk2D28, unk2D30, unk2D38, unk2D40, unk2D48;
    uint64_t unk2D50, unk2D58, unk2D60, unk2D68, unk2D70, unk2D78, unk2D80, unk2D88, unk2D90, unk2D98;
    uint64_t unk2DA0, unk2DA8, unk2DB0, unk2DB8, unk2DC0, unk2DC8, unk2DD0, unk2DD8, unk2DE0, unk2DE8;
    uint64_t unk2DF0, unk2DF8, unk2E00, unk2E08, unk2E10, unk2E18, unk2E20, unk2E28, unk2E30, unk2E38;
    uint64_t unk2E40, unk2E48, unk2E50, unk2E58, unk2E60, unk2E68, unk2E70, unk2E78, unk2E80, unk2E88;
    uint64_t unk2E90, unk2E98, unk2EA0, unk2EA8, unk2EB0, unk2EB8, unk2EC0, unk2EC8, unk2ED0, unk2ED8;
    uint64_t unk2EE0, unk2EE8, unk2EF0, unk2EF8, unk2F00, unk2F08, unk2F10, unk2F18, unk2F20, unk2F28;
    uint64_t unk2F30, unk2F38, unk2F40, unk2F48;
    unsigned focusGroupCount;   // +0x2F50
};

namespace AS3 {

class MovieRoot
{
public:
    MovieImpl* GetMovieImpl() const { return movieImpl; }

    uint64_t unk00, unk08;
    MovieImpl* movieImpl;   // +0x10
};

class VM
{
public:
    MovieRoot& GetMovieRoot() const { return *movieRoot; }

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48;
    uint64_t unk50, unk58, unk60, unk68, unk70, unk78, unk80, unk88, unk90, unk98;
    uint64_t unkA0, unkA8, unkB0, unkB8, unkC0, unkC8, unkD0, unkD8, unkE0, unkE8;
    uint64_t unkF0, unkF8, unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178, unk180, unk188;
    uint64_t unk190, unk198, unk1A0, unk1A8, unk1B0, unk1B8, unk1C0, unk1C8, unk1D0, unk1D8;
    uint64_t unk1E0, unk1E8, unk1F0, unk1F8, unk200, unk208, unk210, unk218, unk220, unk228;
    uint64_t unk230, unk238, unk240, unk248, unk250, unk258, unk260, unk268, unk270, unk278;
    uint64_t unk280, unk288, unk290, unk298, unk2A0, unk2A8, unk2B0, unk2B8, unk2C0, unk2C8;
    MovieRoot* movieRoot;   // +0x2D0
};

class Traits
{
public:
    VM& GetVM() const { return *vm; }

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48;
    uint64_t unk50, unk58, unk60, unk68, unk70, unk78;
    VM* vm;   // +0x80
};

namespace Classes { namespace fl_gfx {

class FocusManager
{
public:
    void numFocusGroupsGet(unsigned long& result);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* traits;   // +0x28
};

// src: STRING "numFocusGroups" (property getter of the ActionScript class FocusManager)
void FocusManager::numFocusGroupsGet(unsigned long& result)
{
    result = traits->GetVM().GetMovieRoot().GetMovieImpl()->GetFocusGroupCount();
}

} }   // namespace Classes::fl_gfx

} } }   // namespace Scaleform::GFx::AS3
}   // namespace f4m_142415b70

// @f4 0x142415b90
namespace f4m_142415b90 {
class Target_142415b90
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
    virtual void Call188(uint32_t mode);
    virtual void v50();
    virtual void v51();
    virtual void Call1a0(uint32_t a, uint32_t b, void* c, void* d, void* e);
};

struct Level3_142415b90 { char pad[0x10]; Target_142415b90* target; };
struct Level2_142415b90 { char pad[0x2d0]; Level3_142415b90* next; };
struct Level1_142415b90 { char pad[0x80]; Level2_142415b90* next; };

struct Owner_142415b90
{
    char pad[0x28];
    Level1_142415b90* level;
};

void FUN_142415b90(Owner_142415b90* self, uint32_t unused, bool flag, uint32_t value, void*** ptr)
{
    Target_142415b90* target = self->level->next->next->target;
    if (flag)
        target->Call188(2);
    target->Call1a0(value, 0, **ptr, 0, 0);
}
}   // namespace f4m_142415b90

// @f4 0x142415c00
namespace f4m_142415c00 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

struct Object_142415c00;
struct Object2_142415c00;
struct Object3_142415c00;
struct Object4_142415c00;
struct Object5_142415c00;

struct Object_142415c00
{
    uint8_t pad0[0x28];
    Object2_142415c00* m28; // +0x28
};

struct Object2_142415c00
{
    uint8_t pad0[0x80];
    Object3_142415c00* m80; // +0x80
};

struct Object3_142415c00
{
    uint8_t pad0[0x2d0];
    Object4_142415c00* m2d0; // +0x2d0
};

struct Object4_142415c00
{
    uint8_t pad0[0x10];
    Object5_142415c00* m10; // +0x10
};

struct Object5_142415c00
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
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33(float);
};


void FUN_142415c00(Object_142415c00* apArg1, void* apArg2, double apArg3)
{
    apArg1->m28->m80->m2d0->m10->vf33((float)apArg3);
}
}   // namespace f4m_142415c00

// @f4 0x142415c30
namespace f4m_142415c30 {
struct RefCounted_142415c30 {
    uint8_t pad00[0x18];
    int32_t refCount; // 0x18
};

struct ErrorOut_142415c30 {
    int32_t code;                 // 0x00
    uint32_t pad04;               // 0x04
    RefCounted_142415c30* object; // 0x08
};

struct Inner_142415c30 {
    uint8_t pad00[0x80];
    void* field80; // 0x80
};

struct Outer_142415c30 {
    uint8_t pad00[0x28];
    Inner_142415c30* field28; // 0x28
};

struct FlagsTarget_142415c30 {
    uint8_t pad00[0x14a];
    uint8_t flags14a; // 0x14a
};

struct Middle_142415c30 {
    uint8_t pad00[0xe0];
    FlagsTarget_142415c30* fieldE0; // 0xe0
};

struct Arg3_142415c30 {
    uint8_t pad00[0x60];
    Middle_142415c30* field60; // 0x60
};

extern "C" ErrorOut_142415c30* FUN_14205fb80(ErrorOut_142415c30* out, uint32_t code, void* owner);
extern "C" void FUN_1420d83e0(void* owner, ErrorOut_142415c30* err);
extern "C" void FUN_1421aca00(RefCounted_142415c30* object);

void FUN_142415c30(Outer_142415c30* arg1, void* arg2, Arg3_142415c30* arg3, uint8_t arg4)
{
    if (arg3 == 0) {
        void* owner = arg1->field28->field80;
        ErrorOut_142415c30 err;
        FUN_1420d83e0(owner, FUN_14205fb80(&err, 0x5e3, owner));
        RefCounted_142415c30* object = err.object;
        if (--object->refCount == 0) {
            FUN_1421aca00(object);
        }
        return;
    }

    Middle_142415c30* mid = arg3->field60;
    if (arg4) {
        mid->fieldE0->flags14a |= 4;
    } else {
        mid->fieldE0->flags14a &= 0xfb;
    }
}
}   // namespace f4m_142415c30

// @f4 0x142415cb0
namespace f4m_142415cb0 {
struct Object;
struct Type1_28;
struct Type2_80;
struct Type3_2d0;
class Type4_10;
struct Arg1;

struct Object
{
	char pad00[0x28];
	Type1_28* p28;
};

struct Type1_28
{
	char pad00[0x80];
	Type2_80* p80;
};

struct Type2_80
{
	char pad00[0x2d0];
	Type3_2d0* p2d0;
	char pad2d8[0xe8];
	unsigned char u3c0;
};

struct Type3_2d0
{
	char pad00[0x10];
	Type4_10* p10;
};

class Type4_10
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
	virtual void V30();
	virtual void V31();
	virtual void V32();
	virtual void V33();
	virtual void V34();
	virtual void V35();
	virtual void V36();
	virtual void V37();
	virtual void V38();
	virtual void V39();
	virtual void V40();
	virtual void V41();
	virtual void V42();
	virtual void V43();
	virtual void V44();
	virtual void V45();
	virtual void V46();
	virtual void V47();
	virtual void V48();
	virtual void V49();
	virtual void V50();
	virtual void V51();
	virtual void V52();
	virtual void V53();
	virtual void V54();
	virtual void V55();
	virtual unsigned char V56(unsigned int, unsigned int);
};

struct Arg1
{
	unsigned char u0;
};



void FUN_142415cb0(Object* apThis, Arg1* apArg1, unsigned int auiArg2, unsigned int auiArg3)
{
	Type2_80* v0 = apThis->p28->p80;
	if (v0->u3c0)
	{
	unsigned char r0 = v0->p2d0->p10->V56((unsigned int)auiArg2, (unsigned int)auiArg3);
	unsigned __int64 v1 = r0;
	apArg1->u0 = (unsigned char)v1;
	return;
	}
	apArg1->u0 = 0;
}
}   // namespace f4m_142415cb0

// @f4 0x142415d00
namespace f4m_142415d00 {
struct Source_142415d00 {
    char pad[0x60];
    void* handle;
};

struct Slots_142415d00 {
    char pad[0x54];
    int idFirst;
    int idSecond;
    int idThird;
};

void* FUN_1421e6400(void* handle);
void FUN_1421cee90(void* object, int offset);

void FUN_142415d00(Slots_142415d00* self, void* unused, Source_142415d00* src, int id)
{
    int offset = 0;
    if (id == self->idThird)
        offset = 12;
    else if (id == self->idFirst)
        offset = 4;
    else if (id == self->idSecond)
        offset = 8;
    FUN_1421cee90(FUN_1421e6400(src->handle), offset);
}
}   // namespace f4m_142415d00

// @f4 0x142415e50
namespace f4m_142415e50 {
namespace Scaleform { namespace GFx {

class DisplayObjectBase
{
public:
    virtual void unk00(); virtual void unk01(); virtual void unk02(); virtual void unk03();
    virtual void unk04(); virtual void unk05(); virtual void unk06(); virtual void unk07();
    virtual void unk08(); virtual void unk09(); virtual void unk0A(); virtual void unk0B();
    virtual void unk0C(); virtual void unk0D(); virtual void unk0E(); virtual void unk0F();
    virtual void unk10(); virtual void unk11(); virtual void unk12(); virtual void unk13();
    virtual void unk14(); virtual void unk15(); virtual void unk16(); virtual void unk17();
    virtual void unk18(); virtual void unk19(); virtual void unk1A(); virtual void unk1B();
    virtual void unk1C(); virtual void unk1D(); virtual void unk1E(); virtual void unk1F();
    virtual void unk20(); virtual void unk21(); virtual void unk22(); virtual void unk23();
    virtual void unk24(); virtual void unk25(); virtual void unk26(); virtual void unk27();
    virtual void unk28(); virtual void unk29(); virtual void unk2A(); virtual void unk2B();
    virtual void unk2C(); virtual void unk2D(); virtual void unk2E(); virtual void unk2F();
    virtual void unk30(); virtual void unk31(); virtual void unk32(); virtual void unk33();
    virtual void unk34(); virtual void unk35(); virtual void unk36(); virtual void unk37();
    virtual void unk38(); virtual void unk39(); virtual void unk3A(); virtual void unk3B();
    virtual void unk3C(); virtual void unk3D(); virtual void unk3E(); virtual void unk3F();
    virtual void unk40(); virtual void unk41(); virtual void unk42(); virtual void unk43();
    virtual void unk44(); virtual void unk45(); virtual void unk46(); virtual void unk47();
    virtual void unk48(); virtual void unk49(); virtual void unk4A(); virtual void unk4B();
    virtual void unk4C(); virtual void unk4D(); virtual void unk4E(); virtual void unk4F();
    virtual void unk50(); virtual void unk51(); virtual void unk52(); virtual void unk53();
    virtual void unk54(); virtual void unk55(); virtual void unk56(); virtual void unk57();
    virtual void unk58(); virtual void unk59(); virtual void unk5A(); virtual void unk5B();
    virtual void unk5C(); virtual void unk5D(); virtual void unk5E(); virtual void unk5F();
    virtual void unk60(); virtual void unk61(); virtual void unk62(); virtual void unk63();
    virtual void unk64(); virtual void unk65(); virtual void unk66(); virtual void unk67();
    virtual void unk68(); virtual void unk69();
    virtual void SetFocusGroupMask(unsigned focusGroupMask);   // vtable +0x350
};

class MovieImpl;

namespace AS3 {

class Value;
class MovieRoot
{
public:
    MovieImpl* GetMovieImpl() const { return movieImpl; }

    uint64_t unk00, unk08;
    MovieImpl* movieImpl;   // +0x10
};

class VM
{
public:
    MovieRoot& GetMovieRoot() const { return *movieRoot; }
    bool AreExtensionsEnabled() const { return extensionsEnabled; }

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48;
    uint64_t unk50, unk58, unk60, unk68, unk70, unk78, unk80, unk88, unk90, unk98;
    uint64_t unkA0, unkA8, unkB0, unkB8, unkC0, unkC8, unkD0, unkD8, unkE0, unkE8;
    uint64_t unkF0, unkF8, unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178, unk180, unk188;
    uint64_t unk190, unk198, unk1A0, unk1A8, unk1B0, unk1B8, unk1C0, unk1C8, unk1D0, unk1D8;
    uint64_t unk1E0, unk1E8, unk1F0, unk1F8, unk200, unk208, unk210, unk218, unk220, unk228;
    uint64_t unk230, unk238, unk240, unk248, unk250, unk258, unk260, unk268, unk270, unk278;
    uint64_t unk280, unk288, unk290, unk298, unk2A0, unk2A8, unk2B0, unk2B8, unk2C0, unk2C8;
    MovieRoot* movieRoot;   // +0x2D0
    uint64_t unk2D8, unk2E0, unk2E8, unk2F0, unk2F8, unk300, unk308, unk310, unk318, unk320;
    uint64_t unk328, unk330, unk338, unk340, unk348, unk350, unk358, unk360, unk368, unk370;
    uint64_t unk378, unk380, unk388, unk390, unk398, unk3A0, unk3A8, unk3B0, unk3B8;
    bool extensionsEnabled;   // +0x3C0
};

class Traits
{
public:
    VM& GetVM() const { return *vm; }

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48;
    uint64_t unk50, unk58, unk60, unk68, unk70, unk78;
    VM* vm;   // +0x80
};

namespace Instances { namespace fl_display {
class InteractiveObject
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48;
    uint64_t unk50, unk58;
    DisplayObjectBase* pDispObj;   // +0x60
};
} }

namespace Classes { namespace fl_gfx {

class FocusManager
{
public:
    void setFocusGroupMask(const Value& result, Instances::fl_display::InteractiveObject* object, unsigned long focusGroupMask);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* traits;   // +0x28
};

// src: STRING "setFocusGroupMask" (method of the ActionScript class FocusManager)
void FocusManager::setFocusGroupMask(const Value& result, Instances::fl_display::InteractiveObject* object, unsigned long focusGroupMask)
{
    if (traits->GetVM().AreExtensionsEnabled() && object)
        object->pDispObj->SetFocusGroupMask(focusGroupMask);
}

} }   // namespace Classes::fl_gfx

} } }   // namespace Scaleform::GFx::AS3
}   // namespace f4m_142415e50

// @f4 0x142415e80
namespace f4m_142415e80 {
namespace Scaleform { namespace GFx {

class DisplayObjectBase
{
public:
    enum { Mask_TopmostLevel = 0x02, Mask_InteractiveObject = 0x80 };
    bool IsInteractiveObject() const { return (flags & Mask_InteractiveObject) != 0; }
    bool IsTopmostLevelFlagSet() const { return (flags & Mask_TopmostLevel) != 0; }
    void SetTopmostLevelFlag(bool topmost)
    {
        if (topmost)
            flags |= Mask_TopmostLevel;
        else
            flags &= ~Mask_TopmostLevel;
    }

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48;
    uint64_t unk50, unk58, unk60;
    uint16_t unk68;
    uint16_t flags;   // +0x6A
    uint32_t unk6C;
};

class InteractiveObject : public DisplayObjectBase
{
public:
    enum { Flag_HitTestDisable = 0x800 };
    bool IsHitTestDisabled() const { return (interactiveFlags & Flag_HitTestDisable) != 0; }
    void SetHitTestDisable(bool disable)
    {
        if (disable)
            interactiveFlags |= Flag_HitTestDisable;
        else
            interactiveFlags &= ~Flag_HitTestDisable;
    }

    uint64_t unk70, unk78, unk80, unk88, unk90, unk98, unkA0, unkA8, unkB0;
    uint32_t interactiveFlags;   // +0xB8
};

namespace AS3 {

class Value;

namespace Instances { namespace fl_display {
class InteractiveObject
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48;
    uint64_t unk50, unk58;
    DisplayObjectBase* pDispObj;   // +0x60
};
} }

namespace Classes { namespace fl_gfx {

class InteractiveObjectEx
{
public:
    void setHitTestDisable(const Value& result, Instances::fl_display::InteractiveObject* object, bool disable);

    uint64_t unk00, unk08, unk10, unk18, unk20;
};

// src: STRING "setHitTestDisable" (method of the ActionScript class InteractiveObjectEx)
void InteractiveObjectEx::setHitTestDisable(const Value& result, Instances::fl_display::InteractiveObject* object, bool disable)
{
    if (object && object->pDispObj && object->pDispObj->IsInteractiveObject())
        static_cast<GFx::InteractiveObject*>(object->pDispObj)->SetHitTestDisable(disable);
}

} }   // namespace Classes::fl_gfx

} } }   // namespace Scaleform::GFx::AS3
}   // namespace f4m_142415e80

// @f4 0x142415ec0
namespace f4m_142415ec0 {
// src: PC_PDB_2019 0x142415ec0

namespace Scaleform {
namespace GFx {

class IMECandidateListStyle {
public:
    int32_t TextColor;
    int32_t BackgroundColor;
    int32_t IndexBackgroundColor;
    int32_t SelectedTextColor;
    int32_t SelectedBackgroundColor;
    int32_t SelectedIndexBackgroundColor;
    int32_t ReadingWindowTextColor;
    int32_t ReadingWindowBackgroundColor;
    int32_t FontSize;
    int32_t ReadingWindowFontSize;
    uint16_t Flags;

    IMECandidateListStyle() : Flags(0) {}
};

class MovieImpl {
public:
    void SetIMECandidateListStyle(const IMECandidateListStyle& style);
};

namespace AS3 {

class Value {
public:
    uint64_t unk00[4];
};

namespace Instances {
namespace fl_gfx {

class IMECandidateListStyle {
public:
    uint64_t unk00[8];
    int32_t textColor;
    int32_t backgroundColor;
    int32_t indexBackgroundColor;
    int32_t selectedTextColor;
    int32_t selectedBackgroundColor;
    int32_t selectedIndexBackgroundColor;
    int32_t readingWindowTextColor;
    int32_t readingWindowBackgroundColor;
    int32_t fontSize;
    int32_t readingWindowFontSize;
};

} // namespace fl_gfx
} // namespace Instances

namespace Classes {
namespace fl_gfx {

struct IMEManagerHolder {
    uint64_t unk00[2];
    MovieImpl* pMovie;
};

struct AS3MovieRoot {
    uint64_t unk00[90];
    IMEManagerHolder* pIMEManager;
};

struct AS3VM {
    uint64_t unk00[16];
    AS3MovieRoot* pMovieRoot;
};

class IMEEx {
public:
    uint64_t unk00[5];
    AS3VM* pVM;

    void setIMECandidateListStyle(const Value& result, Instances::fl_gfx::IMECandidateListStyle* pstyle);
};

void IMEEx::setIMECandidateListStyle(const Value& result, Instances::fl_gfx::IMECandidateListStyle* pstyle) {
    IMECandidateListStyle style;
    MovieImpl* pmovie = pVM->pMovieRoot->pIMEManager->pMovie;
    if (!pmovie) {
        return;
    }
    if (pstyle->textColor != -1) {
        style.Flags |= 1;
        style.TextColor = pstyle->textColor;
    }
    if (pstyle->backgroundColor != -1) {
        style.Flags |= 8;
        style.SelectedTextColor = pstyle->backgroundColor;
    }
    if (pstyle->backgroundColor != -1) {
        style.Flags |= 8;
        style.SelectedTextColor = pstyle->backgroundColor;
    }
    if (pstyle->indexBackgroundColor != -1) {
        style.Flags |= 0x40;
        style.FontSize = pstyle->indexBackgroundColor;
    }
    if (pstyle->selectedTextColor != -1) {
        style.Flags |= 2;
        style.BackgroundColor = pstyle->selectedTextColor;
    }
    if (pstyle->selectedBackgroundColor != -1) {
        style.Flags |= 0x10;
        style.SelectedBackgroundColor = pstyle->selectedBackgroundColor;
    }
    if (pstyle->selectedIndexBackgroundColor != -1) {
        style.Flags |= 4;
        style.IndexBackgroundColor = pstyle->selectedIndexBackgroundColor;
    }
    if (pstyle->readingWindowTextColor != -1) {
        style.Flags |= 0x20;
        style.SelectedIndexBackgroundColor = pstyle->readingWindowTextColor;
    }
    if (pstyle->readingWindowBackgroundColor != -1) {
        style.Flags |= 0x80;
        style.ReadingWindowTextColor = pstyle->readingWindowBackgroundColor;
    }
    if (pstyle->fontSize != -1) {
        style.Flags |= 0x100;
        style.ReadingWindowBackgroundColor = pstyle->fontSize;
    }
    if (pstyle->readingWindowFontSize != -1) {
        style.Flags |= 0x200;
        style.ReadingWindowFontSize = pstyle->readingWindowFontSize;
    }
    pmovie->SetIMECandidateListStyle(style);
}

} // namespace fl_gfx
} // namespace Classes
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_142415ec0

// @f4 0x142415ff0
namespace f4m_142415ff0 {
// src: PC_PDB_2019 0x142415ff0

struct ASStringNode
{
    char pad[0x18];
    int32_t refCount;
};

struct VMError
{
    int32_t id;
    ASStringNode* message;
};

struct VMHandle
{
    char pad[0x80];
    void* vm;
};

struct AS3Object
{
    char pad[0x28];
    VMHandle* handle;
};

VMError* FUN_14205fb80(VMError* error, int32_t id, void* vm);
void FUN_1420d83e0(void* vm, const VMError* error);
void FUN_1421aca00(ASStringNode* node);

namespace Scaleform { namespace GFx { namespace AS3 {

class Value
{
public:
    uint32_t Flags;
    char pad1[4];
    char Bonus[8];
    char value[16];
};

class Class : public AS3Object
{
};

namespace Instances { namespace fl_text {

struct TextFieldImpl
{
    char pad[0xfc];
    uint32_t flags;
};

class TextField : public Class
{
public:
    char pad[0x30];
    TextFieldImpl* pImpl;  // 0x60
};

}}

namespace Classes { namespace fl_gfx {

class TextFieldEx : public Class
{
public:
    void setIMEEnabled(const AS3::Value& result, AS3::Instances::fl_text::TextField* textField, bool isEnabled);
};

}}

}}}

void Scaleform::GFx::AS3::Classes::fl_gfx::TextFieldEx::setIMEEnabled(
    const Scaleform::GFx::AS3::Value& result,
    Scaleform::GFx::AS3::Instances::fl_text::TextField* textField,
    bool isEnabled)
{
    if (!textField)
    {
        void* vm = handle->vm;
        VMError error;
        FUN_1420d83e0(vm, FUN_14205fb80(&error, 0x5e3, vm));
        ASStringNode* node = error.message;
        if (--node->refCount == 0)
            FUN_1421aca00(node);
        return;
    }

    if (!isEnabled)
        textField->pImpl->flags |= 0x800;
    else
        textField->pImpl->flags &= ~0x800;
}
}   // namespace f4m_142415ff0
