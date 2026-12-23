// src/f4staging/f4blk_1423b0000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x1423b6300
namespace f4m_1423b6300 {
struct RefObj_1423b33d0;

struct IntermediateC_1423b6300;
struct IntermediateB_1423b6300;
struct IntermediateA_1423b6300;

struct Manager_1423b6300 {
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
    virtual void unk60(void* handle);
};

extern Manager_1423b6300* DAT_146577eb0;

struct IntermediateC_1423b6300 {
    uint8_t unk00[0x208];                
    void* unk208;                        
};

struct IntermediateB_1423b6300 {
    uint8_t unk00[0x10];                 
    IntermediateC_1423b6300* unk10;      
};

struct IntermediateA_1423b6300 {
    uint8_t unk00[0x80];                 
    IntermediateB_1423b6300* unk80;      
};

struct Context_1423b6300 {
    uint64_t unk00;                      
    uint64_t unk08;                      
    uint64_t unk10;                      
    uint64_t unk18;                      
    uint64_t unk20;                      
    IntermediateA_1423b6300* unk28;      
    uint64_t unk30;                      
    uint64_t unk38;                      
    uint8_t unk40;                       
};

struct HandleData_1423b6300 {
    uint64_t value;                      
    long refCount;                       
    uint8_t unk0c;                       
};

struct LocalState_1423b6300 {
    uint64_t handle;                     
};

struct RefObject_1423b6300 {
    uint8_t unk00[0x18];                 
    long refCount;                       
};

void FUN_1422ffc60(void* arg, LocalState_1423b6300* state, int64_t index, int64_t maxIndex, uint8_t flag);

RefObject_1423b6300* FUN_1421ac390(void* arg1, void* arg2, uint64_t arg3);
void FUN_1421aca00(RefObj_1423b33d0*);

void FUN_1423b6300(Context_1423b6300* context, RefObject_1423b6300** slot, int index1, int index2, uint8_t flag)
{
    int adjusted = index2 > index1 ? index2 : index1 + 1;

    LocalState_1423b6300 state;
    FUN_1422ffc60(&context->unk40, &state, (int64_t)index1, (int64_t)adjusted, flag);

    HandleData_1423b6300* base = (HandleData_1423b6300*)(state.handle & ~3ull);
    void* target = context->unk28->unk80->unk10->unk208;
    RefObject_1423b6300* result = FUN_1421ac390(target, &base->unk0c, base->value & 0x7FFFFFFFFFFFFFFFULL);

    result->refCount += 2;

    RefObject_1423b6300* previous = *slot;
    if (--previous->refCount == 0)
        FUN_1421aca00((RefObj_1423b33d0*)previous);

    *slot = result;
    if (--result->refCount == 0)
        FUN_1421aca00((RefObj_1423b33d0*)result);

    HandleData_1423b6300* finalHandle = (HandleData_1423b6300*)(state.handle & ~3ull);
    if (_InterlockedDecrement(&finalHandle->refCount) == 0)
        DAT_146577eb0->unk60(finalHandle);
}
}   // namespace f4m_1423b6300

// @f4 0x1423b63c0
namespace f4m_1423b63c0 {
struct Self;
struct Result;
void FUN_1423b63e0(Self* self, Result** out);

// Clears the out pointer, lets the helper fill it, and returns it.
Result** FUN_1423b63c0(Self* self, Result** out)
{
    *out = 0;
    FUN_1423b63e0(self, out);
    return out;
}
}   // namespace f4m_1423b63c0

// @f4 0x1423b6570
namespace f4m_1423b6570 {
struct Self;
struct Result;
void FUN_1423b6590(Self* self, Result** out);

// Clears the out pointer, lets the helper fill it, and returns it.
Result** FUN_1423b6570(Self* self, Result** out)
{
    *out = 0;
    FUN_1423b6590(self, out);
    return out;
}
}   // namespace f4m_1423b6570

// @f4 0x1423b66c0
namespace f4m_1423b66c0 {
struct Log_1423b66c0
{
    virtual ~Log_1423b66c0();
    virtual void Write(unsigned level, const char* message);
};
struct Services_1423b66c0 { unsigned char unknown[0x20]; Log_1423b66c0* log; };
struct Runtime_1423b66c0 { unsigned char unknown[0x80]; Services_1423b66c0* services; };
struct Binding_1423b66c0 { unsigned char unknown[0x28]; Runtime_1423b66c0* runtime; };
extern const char DAT_142f04ee8[];

void FUN_1423b66c0(const Binding_1423b66c0* binding)
{
    binding->runtime->services->log->Write(2, DAT_142f04ee8);
}
}   // namespace f4m_1423b66c0

// @f4 0x1423b66f0
namespace f4m_1423b66f0 {
struct Log_1423b66f0
{
    virtual ~Log_1423b66f0();
    virtual void Write(unsigned level, const char* message);
};
struct Services_1423b66f0 { unsigned char unknown[0x20]; Log_1423b66f0* log; };
struct Runtime_1423b66f0 { unsigned char unknown[0x80]; Services_1423b66f0* services; };
struct Binding_1423b66f0 { unsigned char unknown[0x28]; Runtime_1423b66f0* runtime; };
extern const char DAT_142f04f28[];

void FUN_1423b66f0(const Binding_1423b66f0* binding)
{
    binding->runtime->services->log->Write(2, DAT_142f04f28);
}
}   // namespace f4m_1423b66f0

// @f4 0x1423b6720
namespace f4m_1423b6720 {
namespace Scaleform {
namespace UTF8Util { unsigned long DecodeNextChar_Advance0(const char** putf8Buffer); }
namespace Render {
class Font {
public:
    virtual ~Font();
    virtual void v1();
    virtual int GetGlyphIndex(uint16_t code);
};
}
template <class C> class Ptr {
public:
    C* operator->() const { return pObject; }
    operator C*() const { return pObject; }
    C* pObject;
};
namespace GFx {
struct ASStringNode {
    const char* pData;   // 00
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t Size;       // 20
};
class ASString {
public:
    const char* ToCStr() const { return pNode->pData; }
    uint32_t GetSize() const { return pNode->Size; }
    ASStringNode* pNode;
};
namespace AS3 { namespace Instances { namespace fl_text {
class Font {
public:
    void hasGlyphs(bool& result, const ASString& str);
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    Ptr<Render::Font> pFont;   // 40
};
}}}
}
}

using namespace Scaleform;

// src: PC_PDB_2019 0x1423b6720
void Scaleform::GFx::AS3::Instances::fl_text::Font::hasGlyphs(bool& result, const ASString& str) {
    if (pFont) {
        const char* pstr = str.ToCStr();
        const char* pend = pstr + str.GetSize();
        result = true;
        while (pstr < pend) {
            unsigned long ch = UTF8Util::DecodeNextChar_Advance0(&pstr);
            if (ch == 0)
                --pstr;
            if (pFont->GetGlyphIndex(static_cast<uint16_t>(ch)) < 0) {
                result = false;
                return;
            }
        }
    } else {
        result = false;
    }
}
}   // namespace f4m_1423b6720

// @f4 0x1423b67c0
namespace f4m_1423b67c0 {
struct PhysicsWorld
{
    void* vtable;
};

struct PhysicsScene
{
    uint8_t sceneState[0x40];
    PhysicsWorld world;
};

int32_t FUN_1422ffd90(PhysicsWorld* world, float x, float y, float z);

void FUN_1423b67c0(PhysicsScene* scene, double* result, double x, double y, double z)
{
    const double unitsPerCoordinate = 20.0;
    *result = static_cast<double>(FUN_1422ffd90(&scene->world,
        static_cast<float>(x * unitsPerCoordinate),
        static_cast<float>(y * unitsPerCoordinate),
        static_cast<float>(z * unitsPerCoordinate)));
}
}   // namespace f4m_1423b67c0

// @f4 0x1423b6820
namespace f4m_1423b6820 {
// ASStringNode: ref-counted string node // src: PDB 1.10.155
struct ASStringNode {
    int32_t pad0;       // 0x00
    int32_t pad4;       // 0x04
    int32_t pad8;       // 0x08
    int32_t padC;       // 0x0C
    int32_t pad10;      // 0x10
    int32_t pad14;      // 0x14
    int32_t RefCount;   // 0x18
};

// ASString: holds pointer to ASStringNode // src: PDB 1.10.155
struct ASString {
    ASStringNode *pNode;
};

// Forward declarations of callees
ASString * __fastcall FUN_142293cd0(void *pDispObj, ASString *outStr);  // TextField::GetHtml // src: PDB 1.10.155
void __fastcall FUN_1421aca00(ASStringNode *pNode);  // ASStringNode::ReleaseNode // src: PDB 1.10.155

// Scaleform::GFx::AS3::Instances::fl_text::TextField::htmlTextGet // src: PDB 1.10.155
void __fastcall FUN_1423b6820(void *pTextField, ASString *result) {
    ASString tempStr;
    ASString *htmlStr = FUN_142293cd0(*(void **)((uint8_t *)pTextField + 0x60), &tempStr);
    ASStringNode *pNode = htmlStr->pNode;
    pNode->RefCount++;
    ASStringNode *oldNode = result->pNode;
    if (--oldNode->RefCount == 0) {
        FUN_1421aca00(oldNode);
    }
    result->pNode = pNode;
    ASStringNode *tempNode = tempStr.pNode;
    if (--tempNode->RefCount == 0) {
        FUN_1421aca00(tempNode);
    }
}
}   // namespace f4m_1423b6820

// @f4 0x1423b6870
namespace f4m_1423b6870 {
namespace Scaleform {
namespace GFx {

struct ASStringNode
{
    const char* pData;
};

class ASString
{
public:
    const char* ToCStr() const { return pNode->pData; }

    ASStringNode* pNode;
};

class TextField
{
public:
    enum { Flag_Html = 0x02 };

    bool SetTextValue(const char* text, bool html, bool notifyVariable);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    uint64_t unk80, unk88, unk90, unk98, unkA0, unkA8, unkB0, unkB8;
    uint64_t unkC0, unkC8, unkD0, unkD8, unkE0, unkE8, unkF0;
    uint32_t unkF8;
    uint32_t flags;
};

namespace AS3 {

class Value;

namespace Instances {
namespace fl_text {

class TextField
{
public:
    void htmlTextSet(const Value& result, const ASString& value);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58;
    GFx::TextField* pField;
};

// src: STRING "htmlText" (property setter of the ActionScript class flash.text.TextField)
void TextField::htmlTextSet(const Value&, const ASString& value)
{
    GFx::TextField* const field = pField;
    field->flags |= GFx::TextField::Flag_Html;
    field->SetTextValue(value.ToCStr(), true, true);
}

}
}
}
}
}
}   // namespace f4m_1423b6870

// @f4 0x1423b6890
namespace f4m_1423b6890 {
// Same code as 0x141f92bb0 (matched). Original name unknown.

struct Object;

struct Object
{
    uint8_t pad0[0x120];
    unsigned char m120;
};

void FUN_142080fd0(void*, void*);

void FUN_1423b6890(Object* apArg1, void* apArg2)
{
    FUN_142080fd0(apArg2, &apArg1->m120);
}
}   // namespace f4m_1423b6890

// @f4 0x1423b68b0
#pragma push_macro("AS3_VALUE_ASSIGN_DECL")
namespace f4m_1423b68b0 {
#ifndef AS3_VALUE_ASSIGN_DECL
#define AS3_VALUE_ASSIGN_DECL
namespace Scaleform { namespace GFx { namespace AS3 {
class Value
{
public:
    void Assign_142080fd0(const Value&);
};
}}}
#endif
struct Binding_1423b68b0
{
    unsigned char unknown[0x120];
    Scaleform::GFx::AS3::Value value;
};

void FUN_1423b68b0(Binding_1423b68b0* self, void*, const Scaleform::GFx::AS3::Value& source)
{
    self->value.Assign_142080fd0(source);
}
}   // namespace f4m_1423b68b0
#pragma pop_macro("AS3_VALUE_ASSIGN_DECL")

// @f4 0x1423b68c0
#pragma push_macro("AS3_VALUE_ASSIGN_DECL")
namespace f4m_1423b68c0 {
#ifndef AS3_VALUE_ASSIGN_DECL
#define AS3_VALUE_ASSIGN_DECL
namespace Scaleform { namespace GFx { namespace AS3 {
class Value
{
public:
    void Assign_142080fd0(const Value&);
};
}}}
#endif
struct Binding_1423b68c0
{
    unsigned char unknown[0x100];
    Scaleform::GFx::AS3::Value value;
};

void FUN_1423b68c0(const Binding_1423b68c0* self, Scaleform::GFx::AS3::Value& result)
{
    result.Assign_142080fd0(self->value);
}
}   // namespace f4m_1423b68c0
#pragma pop_macro("AS3_VALUE_ASSIGN_DECL")

// @f4 0x1423b68e0
#pragma push_macro("AS3_VALUE_ASSIGN_DECL")
namespace f4m_1423b68e0 {
#ifndef AS3_VALUE_ASSIGN_DECL
#define AS3_VALUE_ASSIGN_DECL
namespace Scaleform { namespace GFx { namespace AS3 {
class Value
{
public:
    void Assign_142080fd0(const Value&);
};
}}}
#endif
struct Binding_1423b68e0
{
    unsigned char unknown[0x100];
    Scaleform::GFx::AS3::Value value;
};

void FUN_1423b68e0(Binding_1423b68e0* self, void*, const Scaleform::GFx::AS3::Value& source)
{
    self->value.Assign_142080fd0(source);
}
}   // namespace f4m_1423b68e0
#pragma pop_macro("AS3_VALUE_ASSIGN_DECL")

// @f4 0x1423b68f0
#pragma push_macro("AS3_VALUE_ASSIGN_DECL")
namespace f4m_1423b68f0 {
#ifndef AS3_VALUE_ASSIGN_DECL
#define AS3_VALUE_ASSIGN_DECL
namespace Scaleform { namespace GFx { namespace AS3 {
class Value
{
public:
    void Assign_142080fd0(const Value&);
};
}}}
#endif
struct Binding_1423b68f0
{
    unsigned char unknown[0x140];
    Scaleform::GFx::AS3::Value value;
};

void FUN_1423b68f0(const Binding_1423b68f0* self, Scaleform::GFx::AS3::Value& result)
{
    result.Assign_142080fd0(self->value);
}
}   // namespace f4m_1423b68f0
#pragma pop_macro("AS3_VALUE_ASSIGN_DECL")

// @f4 0x1423b6910
#pragma push_macro("AS3_VALUE_ASSIGN_DECL")
namespace f4m_1423b6910 {
#ifndef AS3_VALUE_ASSIGN_DECL
#define AS3_VALUE_ASSIGN_DECL
namespace Scaleform { namespace GFx { namespace AS3 {
class Value
{
public:
    void Assign_142080fd0(const Value&);
};
}}}
#endif
struct Binding_1423b6910
{
    unsigned char unknown[0x140];
    Scaleform::GFx::AS3::Value value;
};

void FUN_1423b6910(Binding_1423b6910* self, void*, const Scaleform::GFx::AS3::Value& source)
{
    self->value.Assign_142080fd0(source);
}
}   // namespace f4m_1423b6910
#pragma pop_macro("AS3_VALUE_ASSIGN_DECL")

// @f4 0x1423b6920
#pragma push_macro("AS3_VALUE_ASSIGN_DECL")
namespace f4m_1423b6920 {
#ifndef AS3_VALUE_ASSIGN_DECL
#define AS3_VALUE_ASSIGN_DECL
namespace Scaleform { namespace GFx { namespace AS3 {
class Value
{
public:
    void Assign_142080fd0(const Value&);
};
}}}
#endif
struct Binding_1423b6920
{
    unsigned char unknown[0x160];
    Scaleform::GFx::AS3::Value value;
};

void FUN_1423b6920(const Binding_1423b6920* self, Scaleform::GFx::AS3::Value& result)
{
    result.Assign_142080fd0(self->value);
}
}   // namespace f4m_1423b6920
#pragma pop_macro("AS3_VALUE_ASSIGN_DECL")

// @f4 0x1423b6940
#pragma push_macro("AS3_VALUE_ASSIGN_DECL")
namespace f4m_1423b6940 {
#ifndef AS3_VALUE_ASSIGN_DECL
#define AS3_VALUE_ASSIGN_DECL
namespace Scaleform { namespace GFx { namespace AS3 {
class Value
{
public:
    void Assign_142080fd0(const Value&);
};
}}}
#endif
struct Binding_1423b6940
{
    unsigned char unknown[0x160];
    Scaleform::GFx::AS3::Value value;
};

void FUN_1423b6940(Binding_1423b6940* self, void*, const Scaleform::GFx::AS3::Value& source)
{
    self->value.Assign_142080fd0(source);
}
}   // namespace f4m_1423b6940
#pragma pop_macro("AS3_VALUE_ASSIGN_DECL")

// @f4 0x1423b6950
#pragma push_macro("AS3_VALUE_ASSIGN_DECL")
namespace f4m_1423b6950 {
#ifndef AS3_VALUE_ASSIGN_DECL
#define AS3_VALUE_ASSIGN_DECL
namespace Scaleform { namespace GFx { namespace AS3 {
class Value
{
public:
    void Assign_142080fd0(const Value&);
};
}}}
#endif
struct Binding_1423b6950
{
    unsigned char unknown[0x180];
    Scaleform::GFx::AS3::Value value;
};

void FUN_1423b6950(const Binding_1423b6950* self, Scaleform::GFx::AS3::Value& result)
{
    result.Assign_142080fd0(self->value);
}
}   // namespace f4m_1423b6950
#pragma pop_macro("AS3_VALUE_ASSIGN_DECL")

// @f4 0x1423b6970
#pragma push_macro("AS3_VALUE_ASSIGN_DECL")
namespace f4m_1423b6970 {
#ifndef AS3_VALUE_ASSIGN_DECL
#define AS3_VALUE_ASSIGN_DECL
namespace Scaleform { namespace GFx { namespace AS3 {
class Value
{
public:
    void Assign_142080fd0(const Value&);
};
}}}
#endif
struct Binding_1423b6970
{
    unsigned char unknown[0x180];
    Scaleform::GFx::AS3::Value value;
};

void FUN_1423b6970(Binding_1423b6970* self, void*, const Scaleform::GFx::AS3::Value& source)
{
    self->value.Assign_142080fd0(source);
}
}   // namespace f4m_1423b6970
#pragma pop_macro("AS3_VALUE_ASSIGN_DECL")

// @f4 0x1423b6980
namespace f4m_1423b6980 {
struct Object;
struct Type1_60;
struct Type2_e0;
struct Arg1;

struct Object
{
	char pad00[0x60];
	Type1_60* p60;
};

struct Type1_60
{
	char pad00[0xe0];
	Type2_e0* pe0;
};

struct Type2_e0
{
	char pad00[0x10];
	unsigned __int64 u10;
};

struct Arg1
{
	unsigned int u0;
};

unsigned int FUN_14227c8d0(unsigned __int64);

void FUN_1423b6980(Object* apThis, Arg1* apArg1)
{
	Type1_60* v0 = apThis->p60;
	unsigned int r0 = FUN_14227c8d0(apThis->p60->pe0->u10);
	unsigned __int64 v1 = r0;
	apArg1->u0 = (unsigned int)v1;
}
}   // namespace f4m_1423b6980

// @f4 0x1423b69b0
#pragma push_macro("AS3_VALUE_ASSIGN_DECL")
namespace f4m_1423b69b0 {
#ifndef AS3_VALUE_ASSIGN_DECL
#define AS3_VALUE_ASSIGN_DECL
namespace Scaleform { namespace GFx { namespace AS3 {
class Value
{
public:
    void Assign_142080fd0(const Value&);
};
}}}
#endif
struct Binding_1423b69b0
{
    unsigned char unknown[0x1c0];
    Scaleform::GFx::AS3::Value value;
};

void FUN_1423b69b0(const Binding_1423b69b0* self, Scaleform::GFx::AS3::Value& result)
{
    result.Assign_142080fd0(self->value);
}
}   // namespace f4m_1423b69b0
#pragma pop_macro("AS3_VALUE_ASSIGN_DECL")

// @f4 0x1423b69d0
#pragma push_macro("AS3_VALUE_ASSIGN_DECL")
namespace f4m_1423b69d0 {
#ifndef AS3_VALUE_ASSIGN_DECL
#define AS3_VALUE_ASSIGN_DECL
namespace Scaleform { namespace GFx { namespace AS3 {
class Value
{
public:
    void Assign_142080fd0(const Value&);
};
}}}
#endif
struct Binding_1423b69d0
{
    unsigned char unknown[0x1c0];
    Scaleform::GFx::AS3::Value value;
};

void FUN_1423b69d0(Binding_1423b69d0* self, void*, const Scaleform::GFx::AS3::Value& source)
{
    self->value.Assign_142080fd0(source);
}
}   // namespace f4m_1423b69d0
#pragma pop_macro("AS3_VALUE_ASSIGN_DECL")

// @f4 0x1423b69e0
namespace f4m_1423b69e0 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

struct Object_1423b69e0;
struct Object2_1423b69e0;
struct Object3_1423b69e0;
struct Object4_1423b69e0;

struct Object_1423b69e0
{
    uint8_t pad0[0x60];
    Object3_1423b69e0* m60; // +0x60
};

struct Object2_1423b69e0
{
    int m0; // +0x0
};

struct Object3_1423b69e0
{
    uint8_t pad0[0xe0];
    Object4_1423b69e0* me0; // +0xe0
};

struct Object4_1423b69e0
{
    uint8_t pad0[0xc8];
    int mc8; // +0xc8
};


void FUN_1423b69e0(Object_1423b69e0* apArg1, Object2_1423b69e0* apArg2)
{
    Object3_1423b69e0* value = apArg1->m60;
    apArg2->m0 = 0;
    if (value->me0->mc8 != 0)
    {
        apArg2->m0 = value->me0->mc8;
    }
}
}   // namespace f4m_1423b69e0

// @f4 0x1423b6a00
namespace f4m_1423b6a00 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

struct Object_1423b6a00;
struct Object2_1423b6a00;
struct Object3_1423b6a00;

struct Object_1423b6a00
{
    uint8_t pad0[0x60];
    Object2_1423b6a00* m60; // +0x60
};

struct Object2_1423b6a00
{
    uint8_t pad0[0xe0];
    Object3_1423b6a00* me0; // +0xe0
};

struct Object3_1423b6a00
{
    uint8_t pad0[0xc8];
    int mc8; // +0xc8
};


void FUN_1423b6a00(Object_1423b6a00* apArg1, void* apArg2, int apArg3)
{
    if (apArg3 >= 0)
    {
        apArg1->m60->me0->mc8 = apArg3;
    }
}
}   // namespace f4m_1423b6a00

// @f4 0x1423b6a20
namespace f4m_1423b6a20 {
uint64_t FUN_142289ed0(uint64_t);

extern double DAT_142d46b20;

int32_t FUN_1423b6a20(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x60);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(value1 + 0xe0);
    const uint64_t callResult1 = FUN_142289ed0(value2);
    const double value4 = DAT_142d46b20;
    *reinterpret_cast<uint32_t*>(arg2) = static_cast<uint32_t>(static_cast<int32_t>((static_cast<double>(static_cast<int64_t>(static_cast<uint64_t>(static_cast<uint32_t>(callResult1)))) * value4)));
    return static_cast<int32_t>((static_cast<double>(static_cast<int64_t>(static_cast<uint64_t>(static_cast<uint32_t>(callResult1)))) * value4));
}
}   // namespace f4m_1423b6a20

// @f4 0x1423b6a60
namespace f4m_1423b6a60 {
extern "C" {
    uint32_t FUN_142289fa0(void* param1);
}

struct TargetObject {
    uint64_t unk_field_0;
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    void* unk_field_7;
    uint64_t unk_field_8;
    uint64_t unk_field_9;
    uint64_t unk_field_a;
    uint64_t unk_field_b;
    uint64_t unk_field_c;
    uint64_t unk_field_d;
    uint64_t unk_field_e;
    void* unk_field_f;
};

void FUN_1423b6a60(TargetObject* self, uint32_t* out_param) {
    void* unk_ptr = *(void**)((uint8_t*)self + 0x60);
    void* arg_rcx = *(void**)((uint8_t*)unk_ptr + 0xe0);
    
    uint32_t result = FUN_142289fa0(arg_rcx);
    
    out_param[0] = result + 1;
}
}   // namespace f4m_1423b6a60

// @f4 0x1423b6a90
namespace f4m_1423b6a90 {
struct Data_1423b6a90 { unsigned char unknown[0xfc]; unsigned flags; };
struct Binding_1423b6a90 { unsigned char unknown[0x60]; Data_1423b6a90* data; };

void FUN_1423b6a90(const Binding_1423b6a90* self, unsigned char* result)
{
    *result = (self->data->flags & 0x80u) != 0;
}
}   // namespace f4m_1423b6a90

// @f4 0x1423b6ab0
namespace f4m_1423b6ab0 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

struct Object_1423b6ab0;
struct Object2_1423b6ab0;

struct Object_1423b6ab0
{
    uint8_t pad0[0x60];
    Object2_1423b6ab0* m60; // +0x60
};

struct Object2_1423b6ab0
{
    uint8_t pad0[0xfc];
    int mfc; // +0xfc
};


void* FUN_1423b6ab0(Object_1423b6ab0* apArg1, void* apArg2, unsigned char apArg3)
{
    if (apArg3 != 0)
    {
        void* value = apArg1->m60;
        apArg1->m60->mfc |= 0x80;
        return value;
    }
    void* value2 = apArg1->m60;
    apArg1->m60->mfc &= -0x81;
    return value2;
}
}   // namespace f4m_1423b6ab0

// @f4 0x1423b6ad0
namespace f4m_1423b6ad0 {
namespace Scaleform {
namespace GFx {

// Lays out and draws the text of a text field.
class TextDocumentView
{
public:
    enum { Flag_Multiline = 0x04 };
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    uint64_t unk80, unk88, unk90, unk98, unkA0, unkA8, unkB0, unkB8;
    uint64_t unkC0, unkC8, unkD0, unkD8, unkE0, unkE8, unkF0, unkF8;
    uint64_t unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    uint64_t unk140;
    uint8_t flags;
};

// The text field on the stage that belongs to the ActionScript object.
class TextField
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    uint64_t unk80, unk88, unk90, unk98, unkA0, unkA8, unkB0, unkB8;
    uint64_t unkC0, unkC8, unkD0, unkD8;
    TextDocumentView* pDocument;
};

namespace AS3 {

namespace Instances {
namespace fl_text {

class TextField
{
public:
    void multilineGet(bool& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58;
    GFx::TextField* pTextField;
};

// src: STRING "multiline" (property getter of the ActionScript class flash.text.TextField)
void TextField::multilineGet(bool& result)
{
    result = (pTextField->pDocument->flags & TextDocumentView::Flag_Multiline) != 0;
}

}
}
}
}
}
}   // namespace f4m_1423b6ad0

// @f4 0x1423b6af0
namespace f4m_1423b6af0 {
// rewrite: vol (insights L0646)

// src: PC_PDB_2019 0x1423b6af0 (declaration types; members are read and written at byte offsets)

void FUN_1422982b0(uint8_t*);
void FUN_1423b30e0(uint8_t*);

struct Vol1423b6af0_148_uint8_t
{
    uint8_t pad0[0x148];
    uint8_t volatile f;
};

void FUN_1423b6af0(uint8_t* self, uint8_t* a1, bool a2)
{
    uint64_t t0;
    uint64_t t1;
    t0 = *(uint64_t*)(self + 0x60);
    t1 = *(uint64_t*)((uint8_t*)(uint8_t*)t0 + 0xe0);
    if (((uint8_t)((uint8_t)((uint8_t)((Vol1423b6af0_148_uint8_t*)((uint8_t*)(uint8_t*)t1))->f >> (uint8_t)0x2) & (uint8_t)0x1) != (uint8_t)a2)) {
        if (((uint8_t)a2 != (uint8_t)0x0)) {
            *(uint8_t*)((uint8_t*)(uint8_t*)t1 + 0x148) = (uint8_t)(*(uint8_t*)((uint8_t*)(uint8_t*)t1 + 0x148) | (uint8_t)0x4);
            FUN_1423b30e0(self);
            FUN_1422982b0((uint8_t*)t0);
            return;
        } else {
            *(uint8_t*)((uint8_t*)(uint8_t*)t1 + 0x148) = (uint8_t)(*(uint8_t*)((uint8_t*)(uint8_t*)t1 + 0x148) & (uint8_t)0xfb);
            FUN_1423b30e0(self);
            FUN_1422982b0((uint8_t*)t0);
            return;
        }
    } else {
        FUN_1422982b0((uint8_t*)t0);
        return;
    }
}
}   // namespace f4m_1423b6af0

// @f4 0x1423b6b50
namespace f4m_1423b6b50 {
uint64_t FUN_142289ea0(uint64_t);

uint64_t FUN_1423b6b50(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x60);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(value1 + 0xe0);
    const uint64_t callResult1 = FUN_142289ea0(value2);
    *reinterpret_cast<uint32_t*>(arg2) = static_cast<uint32_t>(callResult1);
    return callResult1;
}
}   // namespace f4m_1423b6b50

// @f4 0x1423b6b80
namespace f4m_1423b6b80 {
uint64_t FUN_1424569b0(uint64_t, uint64_t, uint32_t);

uint64_t FUN_1423b6b80(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg3);
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(value1 + 0x20);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(value1);
    const uint64_t callResult1 = FUN_1424569b0((arg1 + 0x58), value3, value2);
    if (!(static_cast<uint8_t>(callResult1) == 0)) {
        const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arg1 + 0x28);
        *reinterpret_cast<uint32_t*>(arg1 + 0x80) = 2;
        const uint64_t value7 = *reinterpret_cast<const uint64_t*>(value5 + 0x80);
        const uint64_t value8 = *reinterpret_cast<const uint64_t*>(value7 + 0x2d0);
        const uint64_t value9 = *reinterpret_cast<const uint64_t*>(value8 + 0x10);
        *reinterpret_cast<uint32_t*>(value9 + 0x2f80) = (*reinterpret_cast<const uint32_t*>(value9 + 0x2f80) | 0x80000);
        return value8;
    }
    *reinterpret_cast<uint32_t*>(arg1 + 0x80) = 3;
    return callResult1;
}
}   // namespace f4m_1423b6b80

// @f4 0x1423b6e70
namespace f4m_1423b6e70 {
long FUN_142936e9c(const char* str, char** endPtr, int base);
int FUN_142936c92(const char* a, const char* b, size_t n);

extern void* DAT_146577eb0;

struct ASStringNode {
    const char* pData;
};

struct ASString {
    ASStringNode* pNode;
};

struct StringBuffer {
    const char* pData;
    size_t size;
    uint64_t field10;
    uint64_t field18;
    uint64_t field20;
    uint64_t field28;
};

struct ASValue {
    struct ValueUnion {
        union {
            uint32_t u32;
            uint64_t raw0;
        };
        uint64_t raw1;

        ValueUnion() {}
        explicit ValueUnion(uint32_t v) : u32(v) {}
    };

    uint32_t flags;
    uint32_t pad04;
    uint64_t field08;
    ValueUnion value;

    void Release();
    void SetUInt32(uint32_t v);
};

void FUN_142122f90(StringBuffer* buf, void* heap);
void FUN_142123710(StringBuffer* buf);
void FUN_142087eb0(const ASValue* val, bool* ok, StringBuffer* outBuf);
void FUN_1420c6b30(ASValue* val);
void FUN_1420c6890(ASValue* val);
void FUN_142080fd0(ASValue* dst, const ASValue* src);
double FUN_14210fdc0(const char* str, char** endPtr);
void FUN_1420ce7d0(ASValue* dst, bool v);
void FUN_1420d0e90(ASValue* dst, double v);

inline void ASValue::Release() {
    uint32_t f = flags;
    if (static_cast<int32_t>(f & 0x1f) > 9) {
        if (static_cast<uint8_t>(f >> 9) & 1) {
            FUN_1420c6b30(this);
        } else {
            FUN_1420c6890(this);
        }
    }
}

inline void ASValue::SetUInt32(uint32_t v) {
    Release();
    flags = (flags & ~0x1fu) | 3u;
    ValueUnion vu(v);
    value = vu;
}

struct TextFormat {
    ASValue field00;
    ASValue field20;
    ASValue textAlign;      // +0x40
    ASValue field60;
    ASValue field80;
    ASValue bold;           // +0xa0
    ASValue color;          // +0xc0
    ASValue fontFamily;     // +0xe0
    ASValue italic;         // +0x100
    ASValue textIndent;     // +0x120
    ASValue kerning;        // +0x140
    ASValue leading;        // +0x160
    ASValue marginLeft;     // +0x180
    ASValue marginRight;    // +0x1a0
    ASValue letterSpacing;  // +0x1c0
    ASValue fontSize;       // +0x1e0
    ASValue field200;
    uint64_t field220;
    ASValue underline;      // +0x228

    void FUN_1423b6e70(const ASString* propName, const ASValue* val);
};

static inline size_t MinSize(size_t a, size_t b) {
    return (a < b) ? a : b;
}

void TextFormat::FUN_1423b6e70(const ASString* propName, const ASValue* val) {
    StringBuffer strBuf;
    FUN_142122f90(&strBuf, DAT_146577eb0);
    bool ok;
    FUN_142087eb0(val, &ok, &strBuf);

    const char* str = strBuf.pData ? strBuf.pData : "";
    size_t len = strBuf.size;
    char* endPtr = 0;
    const char* name = propName->pNode->pData;

    if (strcmp(name, "color") == 0) {
        uint32_t rgb = static_cast<uint32_t>(FUN_142936e9c(str + 1, &endPtr, 16));
        color.SetUInt32(rgb);
    } else if (strcmp(name, "display") == 0) {
    } else if (strcmp(name, "fontFamily") == 0) {
        FUN_142080fd0(&fontFamily, val);
    } else if (strcmp(name, "fontSize") == 0) {
        float v = static_cast<float>(FUN_14210fdc0(str, &endPtr));
        FUN_1420d0e90(&fontSize, v);
    } else if (strcmp(name, "fontStyle") == 0) {
        if (FUN_142936c92("normal", str, MinSize(len, 4)) == 0) {
            FUN_1420ce7d0(&italic, false);
        } else if (FUN_142936c92("italic", str, MinSize(len, 9)) == 0) {
            FUN_1420ce7d0(&italic, true);
        }
    } else if (strcmp(name, "fontWeight") == 0) {
        if (FUN_142936c92("normal", str, MinSize(len, 6)) == 0) {
            FUN_1420ce7d0(&bold, false);
        } else if (FUN_142936c92("bold", str, MinSize(len, 4)) == 0) {
            FUN_1420ce7d0(&bold, true);
        }
    } else if (strcmp(name, "kerning") == 0) {
        if (FUN_142936c92("false", str, MinSize(len, 5)) == 0) {
            FUN_1420ce7d0(&kerning, false);
        } else if (FUN_142936c92("true", str, MinSize(len, 4)) == 0) {
            FUN_1420ce7d0(&kerning, true);
        }
    } else if (strcmp(name, "leading") == 0) {
        float v = static_cast<float>(FUN_14210fdc0(str, &endPtr));
        FUN_1420d0e90(&leading, v);
    } else if (strcmp(name, "letterSpacing") == 0) {
        float v = static_cast<float>(FUN_14210fdc0(str, &endPtr));
        FUN_1420d0e90(&letterSpacing, v);
    } else if (strcmp(name, "marginLeft") == 0) {
        float v = static_cast<float>(FUN_14210fdc0(str, &endPtr));
        FUN_1420d0e90(&marginLeft, v);
    } else if (strcmp(name, "marginRight") == 0) {
        float v = static_cast<float>(FUN_14210fdc0(str, &endPtr));
        FUN_1420d0e90(&marginRight, v);
    } else if (strcmp(name, "textAlign") == 0) {
        FUN_142080fd0(&textAlign, val);
    } else if (strcmp(name, "textDecoration") == 0) {
        if (FUN_142936c92("none", str, MinSize(len, 4)) == 0) {
            FUN_1420ce7d0(&underline, false);
        } else if (FUN_142936c92("underline", str, MinSize(len, 9)) == 0) {
            FUN_1420ce7d0(&underline, true);
        }
    } else if (strcmp(name, "textIndent") == 0) {
        float v = static_cast<float>(FUN_14210fdc0(str, &endPtr));
        FUN_1420d0e90(&textIndent, v);
    }

    FUN_142123710(&strBuf);
}
}   // namespace f4m_1423b6e70
