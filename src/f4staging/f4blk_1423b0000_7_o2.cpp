// src/f4staging/f4blk_1423b0000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>

// @f4 0x1423b7b20
namespace f4m_1423b7b20 {
namespace Scaleform {
namespace GFx {

class ASStringManager
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60;
    uint8_t emptyNode;
};
struct ASStringNode
{
    const char* pData;
    ASStringManager* pManager;
};

class ASString
{
public:
    bool IsEmpty() const { return pNode == reinterpret_cast<const ASStringNode*>(&pNode->pManager->emptyNode); }

    ASStringNode* pNode;
};

class TextField
{
public:
    void FUN_142292010();       // no restriction: every character may be entered
    bool SetRestrict(const ASString& characters);
};

namespace AS3 {

class Value;

namespace Instances {
namespace fl_text {

class TextField
{
public:
    void restrictSet(const Value& result, const ASString& value);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58;
    GFx::TextField* pField;
};

// src: STRING "restrict" (property setter of the ActionScript class flash.text.TextField)
void TextField::restrictSet(const Value&, const ASString& value)
{
    if (value.IsEmpty())
        pField->FUN_142292010();
    else
        pField->SetRestrict(value);
}

}
}
}
}
}
}   // namespace f4m_1423b7b20

// @f4 0x1423b7b40
namespace f4m_1423b7b40 {
namespace Scaleform {
namespace GFx {

class ASString;

namespace AS3 {

class Value
{
public:
    void Assign(const Value& other);
    void Assign(const ASString& text);

    uint64_t unk00, unk08, unk10, unk18;
};

namespace Instances {
namespace fl_text {

class TextFormat
{
public:
    void rightMarginGet(Value& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    uint64_t unk80, unk88, unk90, unk98, unkA0, unkA8, unkB0, unkB8;
    uint64_t unkC0, unkC8, unkD0, unkD8, unkE0, unkE8, unkF0, unkF8;
    uint64_t unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178;
    uint64_t unk180, unk188, unk190, unk198;
    Value rightMargin;
};

// src: STRING "rightMargin" (property getter of the ActionScript class flash.text.TextFormat)
void TextFormat::rightMarginGet(Value& result)
{
    result.Assign(rightMargin);
}

}
}
}
}
}
}   // namespace f4m_1423b7b40

// @f4 0x1423b7b60
#pragma push_macro("AS3_VALUE_ASSIGN_DECL")
namespace f4m_1423b7b60 {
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
struct Binding_1423b7b60
{
    unsigned char unknown[0x1a0];
    Scaleform::GFx::AS3::Value value;
};

void FUN_1423b7b60(Binding_1423b7b60* self, void*, const Scaleform::GFx::AS3::Value& source)
{
    self->value.Assign_142080fd0(source);
}
}   // namespace f4m_1423b7b60
#pragma pop_macro("AS3_VALUE_ASSIGN_DECL")

// @f4 0x1423b7b70
namespace f4m_1423b7b70 {
uint64_t FUN_142289840(uint64_t);

extern double DAT_142d46b20;

int32_t FUN_1423b7b70(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x60);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(value1 + 0xe0);
    const uint64_t callResult1 = FUN_142289840(value2);
    const double value4 = DAT_142d46b20;
    *reinterpret_cast<uint32_t*>(arg2) = static_cast<uint32_t>(static_cast<int32_t>((static_cast<double>(static_cast<int64_t>(static_cast<uint64_t>(static_cast<uint32_t>(callResult1)))) * value4)));
    return static_cast<int32_t>((static_cast<double>(static_cast<int64_t>(static_cast<uint64_t>(static_cast<uint32_t>(callResult1)))) * value4));
}
}   // namespace f4m_1423b7b70

// @f4 0x1423b7bb0
namespace f4m_1423b7bb0 {
struct Movie_1423b7bb0
{
    char pad000[0xe0];
    void* timeline;             // 0xE0
};

struct Player_1423b7bb0
{
    char pad00[0x60];
    Movie_1423b7bb0* movie;     // 0x60
};

void FUN_14228d530(void* timeline, __int64 ticks);
void FUN_1422982b0(Movie_1423b7bb0* movie);

// Seeks the movie to the given frame (negative clamps to 0; 20 ticks per frame) and refreshes it.
void FUN_1423b7bb0(Player_1423b7bb0* player, void* unused, int frame)
{
    Movie_1423b7bb0* movie = player->movie;
    if (frame < 0)
        frame = 0;
    FUN_14228d530(movie->timeline, (__int64)(frame * 20.0));
    FUN_1422982b0(movie);
}
}   // namespace f4m_1423b7bb0

// @f4 0x1423b7c00
namespace f4m_1423b7c00 {
extern "C" {
    uint32_t FUN_14228a800(void* param1);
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

void FUN_1423b7c00(TargetObject* self, uint32_t* out_param) {
    void* unk_ptr = *(void**)((uint8_t*)self + 0x60);
    void* arg_rcx = *(void**)((uint8_t*)unk_ptr + 0xe0);
    
    uint32_t result = FUN_14228a800(arg_rcx);
    
    out_param[0] = result + 1;
}
}   // namespace f4m_1423b7c00

// @f4 0x1423b7c30
namespace f4m_1423b7c30 {
extern "C" void FUN_14228dcf0(void* self, int index);
extern "C" void FUN_1422982b0(void* self);

extern "C" void FUN_1423b7c30(void* self, int unused, int count)
{
    void* obj = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x60);
    void* target = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(obj) + 0xE0);
    if (count < 1) {
        count = 1;
    }
    FUN_14228dcf0(target, count - 1);
    FUN_1422982b0(obj);
}
}   // namespace f4m_1423b7c30

// @f4 0x1423b7c70
namespace f4m_1423b7c70 {
struct Object;
struct Arg1;

struct Object
{
	char pad00[0x60];
	unsigned __int64 u60;
};

struct Arg1
{
	unsigned char u0;
};

unsigned char FUN_1422958a0(unsigned __int64);

void FUN_1423b7c70(Object* apThis, Arg1* apArg1)
{
	unsigned char r0 = FUN_1422958a0(apThis->u60);
	unsigned __int64 v0 = r0;
	apArg1->u0 = (unsigned char)v0;
}
}   // namespace f4m_1423b7c70

// @f4 0x1423b7c90
namespace f4m_1423b7c90 {
namespace Scaleform {
namespace GFx {

// The text field on the stage that belongs to the ActionScript object.
class TextField
{
public:
    void SetSelectable(bool value);
};

namespace AS3 {

class Value;

namespace Instances {
namespace fl_text {

class TextField
{
public:
    void selectableSet(const Value& result, bool value);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58;
    GFx::TextField* pTextField;
};

// src: STRING "selectable" (property setter of the ActionScript class flash.text.TextField)
void TextField::selectableSet(const Value&, bool value)
{
    pTextField->SetSelectable(value);
}

}
}
}
}
}
}   // namespace f4m_1423b7c90

// @f4 0x1423b7ca0
namespace f4m_1423b7ca0 {
extern "C" {
    int32_t FUN_142293100(void* param);
}

struct TargetObject {
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    uint64_t unk_field_7;
    uint64_t unk_field_8;
    uint64_t unk_field_9;
    uint64_t unk_field_10;
    uint64_t unk_field_11;
    uint64_t unk_field_12;
    void* member;
};

void FUN_1423b7ca0(TargetObject* self, void* out_ptr) {
    void* target = *(void**)((uint8_t*)self + 0x60);
    int32_t result = FUN_142293100(target);
    *(int32_t*)out_ptr = result;
}
}   // namespace f4m_1423b7ca0

// @f4 0x1423b7cc0
namespace f4m_1423b7cc0 {
extern "C" {
    int32_t FUN_142293670(void* param);
}

struct TargetObject {
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    uint64_t unk_field_7;
    uint64_t unk_field_8;
    uint64_t unk_field_9;
    uint64_t unk_field_10;
    uint64_t unk_field_11;
    uint64_t unk_field_12;
    void* member;
};

void FUN_1423b7cc0(TargetObject* self, void* out_ptr) {
    void* target = *(void**)((uint8_t*)self + 0x60);
    int32_t result = FUN_142293670(target);
    *(int32_t*)out_ptr = result;
}
}   // namespace f4m_1423b7cc0

// @f4 0x1423b7ce0
namespace f4m_1423b7ce0 {
void FUN_142301400(void*, void*);

void FUN_1423b7ce0(void* obj, void* unused, uint32_t value)
{
    uint32_t temp = value;
    ((uint8_t*)&temp)[3] = 0xff;
    FUN_142301400((uint8_t*)obj + 0x40, &temp);
}
}   // namespace f4m_1423b7ce0

// @f4 0x1423b7d10
namespace f4m_1423b7d10 {
namespace Scaleform { namespace GFx {
class StaticTextSnapshotData { public: void SetSelected(uint64_t, uint64_t, bool) const; };
}}
struct SnapshotBinding { unsigned char unknown[0x40]; Scaleform::GFx::StaticTextSnapshotData snapshot; };

void FUN_1423b7d10(const SnapshotBinding* self, void*, int start, int end, bool selected)
{
    if (end <= start) end = start + 1;
    self->snapshot.SetSelected(start, end, selected);
}
}   // namespace f4m_1423b7d10

// @f4 0x1423b7d40
namespace f4m_1423b7d40 {
namespace Scaleform { namespace GFx { class TextField { public: void SetSelection(int64_t, int64_t); }; }}
struct Record_1423b7d40 { unsigned char unknown[0x60]; Scaleform::GFx::TextField* field; };

void FUN_1423b7d40(Record_1423b7d40* self, void*, int start, int end)
{
    self->field->SetSelection(start, end);
}
}   // namespace f4m_1423b7d40

// @f4 0x1423b7d50
namespace f4m_1423b7d50 {
// Global heap interface (virtual slots in table order).
struct MemoryHeap
{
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
    virtual void* Alloc(size_t size, const void* info);
    virtual void Unk11();
    virtual void Free(void* block);
};

extern MemoryHeap* DAT_146577eb0;

// Reference-counted UTF-8 string; the low two bits of the data pointer are flags.
struct StringData
{
    uint64_t size;
    long refCount;
    char data[1];
};

struct String
{
    uintptr_t dataPointer;

    String() { FUN_142122ec0(); }
    String* FUN_142122ec0();
    void FUN_142123f80(uint32_t ch);
    void FUN_142124140(const char* text, intptr_t length);

    StringData* GetData() const { return reinterpret_cast<StringData*>(dataPointer & ~static_cast<uintptr_t>(3)); }
    const char* ToCStr() const { return GetData()->data; }
    size_t GetSize() const { return static_cast<size_t>(GetData()->size & 0x7fffffffffffffffULL); }
    void Release()
    {
        StringData* data = GetData();
        long count = _InterlockedExchangeAdd(&data->refCount, -1);
        if (--count == 0)
            DAT_146577eb0->Free(data);
    }
};

// Interned script string node.
struct ASStringNode
{
    const char* text;
    void* manager;
    void* nextAlloc;
    uint32_t refCount;
    uint32_t hashFlags;
    uint32_t size;
};

struct ASString
{
    ASStringNode* node;

    const char* ToCStr() const { return node->text; }
    uint32_t GetSize() const { return node->size; }
};

struct ScriptObject;

// Script value: kind in the low five bits of the flags word.
struct Value
{
    uint32_t flags;
    uint32_t unk04;
    uint64_t unk08;
    ScriptObject* object;

    uint32_t GetKind() const { return flags & 0x1f; }
    bool IsObject() const { return GetKind() >= 12 && GetKind() <= 15; }
    bool IsNull() const { return (IsObject() || GetKind() == 10) && object == 0; }
};

void FUN_1423b1af0(String& out, ScriptObject* object);

struct TextWriter
{
    void FUN_142454990(int member, const char* text, intptr_t length);
    bool FUN_1424569b0(const char* text, size_t length);
};

struct MemberWriter
{
    uint8_t unk00[0x58];
    TextWriter writer;

    void FUN_1423b7d50(const void* owner, const ASString& name, const Value& value);
};

// Writes one named member: a null value as its bare name (names starting with '.' are
// marked), an object value as "name{...}" with the object's contents in braces.
void MemberWriter::FUN_1423b7d50(const void* owner, const ASString& name, const Value& value)
{
    if (name.GetSize() == 0)
        return;
    if (value.IsNull())
    {
        if (name.GetSize() > 0)
        {
            if (name.ToCStr()[0] == '.')
                writer.FUN_142454990(1, name.ToCStr(), -1);
            else
                writer.FUN_142454990(0, name.ToCStr(), -1);
        }
        return;
    }

    if (value.IsObject())
    {
        ScriptObject* object = value.object;
        String text;
        text.FUN_142124140(name.ToCStr(), -1);
        text.FUN_142123f80('{');
        FUN_1423b1af0(text, object);
        text.FUN_142123f80('}');
        writer.FUN_1424569b0(text.ToCStr(), text.GetSize());
        text.Release();
    }
}
}   // namespace f4m_1423b7d50

// @f4 0x1423b7e80
namespace f4m_1423b7e80 {
// src: PC_PDB_2019 0x1423b7e80 (declaration types; members are read and written at byte offsets)

void FUN_14226e920(uint8_t*, uint8_t*);
void FUN_14226e9b0(uint8_t*);
void FUN_14226ea00(uint8_t*);
void FUN_14228d790(uint8_t*, uint8_t*, uint64_t, uint64_t);
void FUN_14228dbf0(uint8_t*, uint8_t*, uint64_t, uint64_t);
void FUN_1422982b0(uint8_t*);
void FUN_1423aff30(uint8_t*, uint8_t*, uint8_t*);

void FUN_1423b7e80(uint8_t* self, uint8_t* a1, uint8_t* a2, int32_t a3, int32_t a4)
{
    uint64_t l88[6];
    uint64_t l58[10];
    uint64_t t0;
    uint64_t t1;
    uint64_t t2;
    uint64_t t3;
    uint64_t t4;
    uint64_t t5;
    uint64_t r6;
    if (((uint64_t)a2 != (uint64_t)0)) {
        if (((int32_t)(((uint32_t)a3 == 0xffffffffu) ? 0 : (uint32_t)a3) <= (int32_t)(((uint32_t)a4 == 0xffffffffu) ? 0x7fffffff : (uint32_t)a4))) {
            t0 = *(uint64_t*)(self + 0x28);
            t1 = *(uint64_t*)(self + 0x60);
            t2 = *(uint64_t*)((uint8_t*)(uint8_t*)t0 + 0x80);
            t3 = *(uint64_t*)((uint8_t*)(uint8_t*)t2 + 0x2d0);
            t4 = *(uint64_t*)((uint8_t*)(uint8_t*)t3 + 0x10);
            t5 = *(uint64_t*)((uint8_t*)(uint8_t*)t4);
            r6 = ((uint64_t (*)(uint64_t))*(uint8_t**)((uint8_t*)(uint8_t*)t5 + 0x180))(t4);
            FUN_14226e920(((uint8_t*)l58), (uint8_t*)r6);
            *(uint64_t*)((uint8_t*)l88) = (uint64_t)0;
            *(uint32_t*)((uint8_t*)l88 + 0x8) = 1;
            *(uint64_t*)((uint8_t*)l88 + 0x10) = (uint64_t)0;
            *(uint64_t*)((uint8_t*)l88 + 0x18) = (uint64_t)0;
            *(uint32_t*)((uint8_t*)l88 + 0x20) = 0;
            FUN_1423aff30(a2, ((uint8_t*)l88), ((uint8_t*)l58));
            FUN_14228dbf0((uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t1 + 0xe0), ((uint8_t*)l58), (uint64_t)(((uint32_t)a3 == 0xffffffffu) ? 0 : (uint32_t)a3), (uint64_t)(((uint32_t)a4 == 0xffffffffu) ? 0x7fffffff : (uint32_t)a4));
            FUN_14228d790((uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t1 + 0xe0), ((uint8_t*)l88), (uint64_t)(((uint32_t)a3 == 0xffffffffu) ? 0 : (uint32_t)a3), (uint64_t)(((uint32_t)a4 == 0xffffffffu) ? 0x7fffffff : (uint32_t)a4));
            FUN_1422982b0((uint8_t*)t1);
            FUN_14226e9b0(((uint8_t*)l88));
            FUN_14226ea00(((uint8_t*)l58));
            return;
        } else {
            return;
        }
    } else {
        return;
    }
}
}   // namespace f4m_1423b7e80

// @f4 0x1423b7fb0
namespace f4m_1423b7fb0 {
struct Log_1423b7fb0
{
    virtual ~Log_1423b7fb0();
    virtual void Write(unsigned level, const char* message);
};
struct Services_1423b7fb0 { unsigned char unknown[0x20]; Log_1423b7fb0* log; };
struct Runtime_1423b7fb0 { unsigned char unknown[0x80]; Services_1423b7fb0* services; };
struct Binding_1423b7fb0 { unsigned char unknown[0x28]; Runtime_1423b7fb0* runtime; };
extern const char DAT_142f04f68[];

void FUN_1423b7fb0(const Binding_1423b7fb0* binding)
{
    binding->runtime->services->log->Write(2, DAT_142f04f68);
}
}   // namespace f4m_1423b7fb0

// @f4 0x1423b7fe0
namespace f4m_1423b7fe0 {
struct Log_1423b7fe0
{
    virtual ~Log_1423b7fe0();
    virtual void Write(unsigned level, const char* message);
};
struct Services_1423b7fe0 { unsigned char unknown[0x20]; Log_1423b7fe0* log; };
struct Runtime_1423b7fe0 { unsigned char unknown[0x80]; Services_1423b7fe0* services; };
struct Binding_1423b7fe0 { unsigned char unknown[0x28]; Runtime_1423b7fe0* runtime; };
extern const char DAT_142f04fa8[];

void FUN_1423b7fe0(const Binding_1423b7fe0* binding)
{
    binding->runtime->services->log->Write(2, DAT_142f04fa8);
}
}   // namespace f4m_1423b7fe0
