// src/f4staging/f4blk_142290000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x142294320
namespace f4m_142294320 {
namespace Scaleform {
struct ArrayDefaultPolicy {};
template <class T> class RangeData { public: intptr_t Index; intptr_t Length; T Data; };
template <class T, int SID, class P> class Array { public: T* Data; size_t Size; size_t Policy; size_t GetSize() const { return Size; } };
template <class T, class ArrayType>
class RangeDataArray {
public:
    class Iterator {
    public:
        Iterator(RangeDataArray& arr, intptr_t index = 0) : pArray(&arr), Index(index) {}
        RangeDataArray* pArray;
        intptr_t Index;
    };
    Iterator GetIteratorByNearestIndex(intptr_t index);
private:
    size_t FindNearestRangeIndex(intptr_t index) const;
public:
    ArrayType Ranges;
};
namespace GFx { class TextField { public: class CSSHolderBase { public: struct UrlZone { uint64_t a; }; }; }; }
}

using namespace Scaleform;
typedef GFx::TextField::CSSHolderBase::UrlZone UZ;
typedef RangeDataArray<UZ, Array<RangeData<UZ>, 2, ArrayDefaultPolicy> > UZArray;

// src: PC_PDB_2019 0x142294320
template <>
UZArray::Iterator UZArray::GetIteratorByNearestIndex(intptr_t index) {
    intptr_t i = static_cast<intptr_t>(FindNearestRangeIndex(index));
    Iterator it(*this);
    if (i < 0)
        it.Index = 0;
    else if (static_cast<size_t>(i) >= Ranges.GetSize())
        it.Index = static_cast<intptr_t>(Ranges.GetSize()) - 1;
    else
        it.Index = i;
    return it;
}
}   // namespace f4m_142294320

// @f4 0x142294560
namespace f4m_142294560 {
struct Object;

struct Object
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
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61(void*);
};


void* FUN_142294560(Object* apArg1, void* apArg2)
{
    apArg1->vf61(apArg2);
    return apArg2;
}
}   // namespace f4m_142294560

// @f4 0x142294580
namespace f4m_142294580 {
void FUN_1421281b0(void* payload);
void FUN_142128e20(void* ptr);

struct Object_142294580 {
    void* object;

    Object_142294580& operator=(void* value)
    {
        if (value != 0)
            FUN_1421281b0(value);
        if (object != 0)
            FUN_142128e20(object);
        object = value;
        return *this;
    }
};

struct Result_142294580 {
    Object_142294580 unk00;
    void* unk08;
};

struct Source_142294580 {
    int kind;
    int unk04;
    void* payload;
};

void FUN_1420aba00(void* a, Result_142294580* result, int value);

Result_142294580* FUN_142294580(void* a, Result_142294580* result, Source_142294580* source)
{
    result->unk00.object = 0;
    result->unk08 = 0;

    if (source->kind == 1) {
        FUN_1420aba00(a, result, *(int*)((char*)source + 8));
        return result;
    }

    result->unk08 = a;

    result->unk00 = source->kind == 0 ? source->payload : 0;
    return result;
}
}   // namespace f4m_142294580

// @f4 0x1422945f0
namespace f4m_1422945f0 {
struct Inner_1422945f0
{
    uint8_t unk00[0xd8];
    void* target;                
};

struct Outer_1422945f0
{
    uint8_t unk00[0xe0];
    Inner_1422945f0* inner;      
};

void* FUN_1423ee970(void* target);

void* FUN_1422945f0(Outer_1422945f0* outer)
{
    void* target = outer->inner->target;
    if (target != 0)
        return FUN_1423ee970(target);
    return 0;
}
}   // namespace f4m_1422945f0

// @f4 0x142294610
namespace f4m_142294610 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0xe0];
    Object2* me0; // +0xe0
};

struct Object2
{
    uint8_t pad0[0xd8];
    Object3* md8; // +0xd8
};

struct Object3
{
    uint8_t pad0[0x90];
    int m90; // +0x90
};


int FUN_142294610(Object* apArg1)
{
    if (apArg1->me0->md8 != 0)
    {
        return apArg1->me0->md8->m90;
    }
    return 0xff000000;
}
}   // namespace f4m_142294610

// @f4 0x142294630
namespace f4m_142294630 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0xe0];
    Object2* me0; // +0xe0
};

struct Object2
{
    uint8_t pad0[0xd8];
    Object3* md8; // +0xd8
};

struct Object3
{
    uint8_t pad0[0x94];
    int m94; // +0x94
};


int FUN_142294630(Object* apArg1)
{
    if (apArg1->me0->md8 != 0)
    {
        return apArg1->me0->md8->m94;
    }
    return -1;
}
}   // namespace f4m_142294630

// @f4 0x142294650
namespace f4m_142294650 {
struct UnkObject_142294650 {
    uint8_t unk000[0x118];
    uint32_t unk118;
};

uint32_t FUN_142294650(UnkObject_142294650* obj)
{
    return obj->unk118 & 0xffffff;
}
}   // namespace f4m_142294650

// @f4 0x142294720
namespace f4m_142294720 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct TextField;
struct Object2;
struct Object3;

struct TextField
{
    int GetStyleSheet() const;
    uint8_t pad0[0x6d];
    unsigned char m6d; // +0x6d
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual Object3* vf4();
};

struct Object3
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
    virtual int vf22();
};


// src: PC_PDB_2019 0x142294720
int TextField::GetStyleSheet() const
{
    if (this->m6d != 0)
    {
        Object2* sub = (Object2*)((uint8_t*)this + ((unsigned __int64)(unsigned int)this->m6d) * 4);
        Object3* result = (Object3*)sub->vf4();
        return result->vf22();
    }
    return 0;
}
}   // namespace f4m_142294720

// @f4 0x142294760
namespace f4m_142294760 {
namespace Scaleform {

struct StringStorage {
    uint64_t sizeAndFlags;
    long references;
    char text[1];
};

class StringHeap {
public:
    virtual void Reserved00();
    virtual void Reserved01();
    virtual void Reserved02();
    virtual void Reserved03();
    virtual void Reserved04();
    virtual void Reserved05();
    virtual void Reserved06();
    virtual void Reserved07();
    virtual void Reserved08();
    virtual void Reserved09();
    virtual void Reserved10();
    virtual void Reserved11();
    virtual void Free(void* memory);
};

class String {
    uintptr_t taggedStorage;

    StringStorage* Storage() const {
        return reinterpret_cast<StringStorage*>(taggedStorage & ~uintptr_t(3));
    }

public:
    ~String();
    const char* Text() const { return Storage()->text; }
    uint64_t Size() const { return Storage()->sizeAndFlags & 0x7fffffffffffffffULL; }
};

namespace Render { namespace Text {
class DocView {
public:
    String GetHtml() const;
    String GetText() const;
};
} }

namespace GFx {
struct ASStringNode {
    unsigned char reserved[0x18];
    unsigned int references;
};

class ASStringManager {
public:
    ASStringNode* CreateStringNode(const char* text, uint64_t size) throw();
};

class ASString {
    ASStringNode* node;

public:
    ASString(ASStringManager* manager, const String& text) throw()
        : node(manager->CreateStringNode(text.Text(), text.Size())) {
        ++node->references;
    }
};

class TextFieldScript {
public:
    virtual void Reserved00();
    virtual void Reserved01();
    virtual void Reserved02();
    virtual void Reserved03();
    virtual void Reserved04();
    virtual void Reserved05();
    virtual void Reserved06();
    virtual void Reserved07();
    virtual void Reserved08();
    virtual void Reserved09();
    virtual void Reserved10();
    virtual void Reserved11();
    virtual void Reserved12();
    virtual void Reserved13();
    virtual void Reserved14();
    virtual void Reserved15();
    virtual void Reserved16();
    virtual void Reserved17();
    virtual void Reserved18();
    virtual void Reserved19();
    virtual void Reserved20();
    virtual void Reserved21();
    virtual void Reserved22();
    virtual bool HasSourceText() const;
};

class TextFieldAdapter {
public:
    virtual void Reserved00();
    virtual void Reserved01();
    virtual void Reserved02();
    virtual void Reserved03();
    virtual TextFieldScript* Script() const;
};

class InteractiveObject {
protected:
    unsigned char reserved[0x6d];
    unsigned char adapterOffset;
    unsigned char reservedTail[0x72];

    const TextFieldAdapter* Adapter() const {
        return reinterpret_cast<const TextFieldAdapter*>(reinterpret_cast<const unsigned int*>(this) + adapterOffset);
    }

public:
    ASStringManager* GetStringManager() const;
};

class TextField : public InteractiveObject {
    Render::Text::DocView* document;
    unsigned char reservedText[0x14];
    unsigned int textFlags;
    String sourceText;

public:
    ASString GetText(bool html) const;
};
} }

extern Scaleform::StringHeap* DAT_146577eb0;

inline Scaleform::String::~String() {
    StringStorage* const storage = Storage();
    if (_InterlockedDecrement(&storage->references) == 0) {
        DAT_146577eb0->Free(storage);
    }
}

// src: PC_PDB_2019 0x142294760
Scaleform::GFx::ASString Scaleform::GFx::TextField::GetText(bool html) const {
    ASStringManager* const manager = GetStringManager();
    if (html) {
        if (adapterOffset) {
            if (Adapter()->Script()->HasSourceText()) {
                return ASString(manager, sourceText);
            }
        }
        const unsigned char sourceKind = static_cast<unsigned char>(textFlags >> 1);
        switch (sourceKind & 1u) {
        default:
            return ASString(manager, document->GetHtml());
        case 0u:
            return ASString(manager, document->GetText());
        }
    }
    return ASString(manager, document->GetText());
}
}   // namespace f4m_142294760

// @f4 0x1422948e0
namespace f4m_1422948e0 {
// addr: 0x1422948e0
// src: reasoned

struct Value_1422948e0
{
    uint64_t pad[8];
    uint32_t value;
};

struct LevelB_1422948e0
{
    uint64_t pad[7];
    Value_1422948e0* data;
};

struct LevelA_1422948e0
{
    uint64_t pad[2];
    LevelB_1422948e0* next;
};

struct Outer_1422948e0
{
    uint64_t pad[28];
    LevelA_1422948e0* inner;
};

union Un1422948e0
{
    uint32_t value;
    uint8_t bytes[4];
};

uint32_t FUN_1422948e0(const Outer_1422948e0* outer)
{
    Un1422948e0 u;
    u.value = outer->inner->next->data->value;
    return ((uint32_t)u.bytes[2] << 16) | ((uint32_t)u.bytes[1] << 8) | (uint32_t)u.bytes[0];
}
}   // namespace f4m_1422948e0

// @f4 0x142294920
namespace f4m_142294920 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0xe0];
    Object2* me0; // +0xe0
};

struct Object2
{
    uint8_t pad0[0x10];
    Object3* m10; // +0x10
};

struct Object3
{
    uint8_t pad0[0x38];
    Object4* m38; // +0x38
};

struct Object4
{
    uint8_t pad0[0x40];
    int m40; // +0x40
};

struct Object5
{
    int m0; // +0x0
};


void* FUN_142294920(Object* apArg1, Object5* apArg2)
{
    apArg2->m0 = apArg1->me0->m10->m38->m40;
    return apArg2;
}
}   // namespace f4m_142294920

// @f4 0x142294940
namespace f4m_142294940 {
namespace Scaleform { namespace GFx {

class TextField
{
public:
    // Listener object embedded in the text field; it finds its owner from its own address.
    class TextDocumentListener
    {
    public:
        TextField* GetTextField() const;

        void* Unknown00[3];
    };

    char                 Unknown000[0x130];
    TextDocumentListener TextDocListener;   // offset 0x130
};

// src: PC_PDB_2019 0x142294940
// TextDocumentListener::GetTextField: the owning TextField, from the listener's offset in it.
TextField* TextField::TextDocumentListener::GetTextField() const
{
    return reinterpret_cast<TextField*>(
        reinterpret_cast<char*>(const_cast<TextDocumentListener*>(this)) - offsetof(TextField, TextDocListener));
}

} }
}   // namespace f4m_142294940

// @f4 0x142294950
namespace f4m_142294950 {
extern const float DAT_142c54428;   // 1/20 (twips -> pixels)
namespace Scaleform {
namespace Render { namespace Text { class DocView { public: float GetTextHeight(); }; } }
namespace GFx {
inline float TwipsToPixels(float x) { return x * DAT_142c54428; }
class TextField {
public:
    double GetTextHeight() const;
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
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    Render::Text::DocView* pDocument;   // e0
};
}}

// src: PC_PDB_2019 0x142294950
double Scaleform::GFx::TextField::GetTextHeight() const {
    return pDocument->GetTextHeight() * DAT_142c54428;
}
}   // namespace f4m_142294950

// @f4 0x142294980
namespace f4m_142294980 {
struct Object;
struct Object2;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void* vf3(int);
};

struct Object2
{
    void* m0; // +0x0
};


void* FUN_142294980(Object* apArg1, Object2* apArg2)
{
    apArg2->m0 = apArg1->vf3(0x1a);
    return apArg2;
}
}   // namespace f4m_142294980

// @f4 0x1422949a0
namespace f4m_1422949a0 {
// src: PC_PDB_2019 0x1422949a0
// Scaleform::GFx::TextField::GetTextWidth

extern "C" float FUN_14228a7b0(void* self);

namespace Scaleform { namespace GFx {

class TextField
{
public:
    double GetTextWidth() const;

private:
    unsigned char m_state[0xE0];    // 0x00
    void* pDocument;                // 0xE0
};

double TextField::GetTextWidth() const
{
    return FUN_14228a7b0(pDocument) * 0.05f;
}

} } // namespace Scaleform::GFx
}   // namespace f4m_1422949a0
