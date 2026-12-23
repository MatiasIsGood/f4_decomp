// src/f4staging/f4blk_142290000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stddef.h>
#include <stdint.h>
#include <new>

// @f4 0x142295050
namespace f4m_142295050 {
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


void* FUN_142295050(Object* apArg1, Object2* apArg2)
{
    apArg2->m0 = apArg1->vf3(1);
    return apArg2;
}
}   // namespace f4m_142295050

// @f4 0x142295070
namespace f4m_142295070 {
// Fixed result: always reports four.
int FUN_142295070()
{
    return 4;
}
}   // namespace f4m_142295070

// @f4 0x142295080
namespace f4m_142295080 {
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


void* FUN_142295080(Object* apArg1, Object2* apArg2)
{
    apArg2->m0 = apArg1->vf3(9);
    return apArg2;
}
}   // namespace f4m_142295080

// @f4 0x1422951f0
namespace f4m_1422951f0 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace Scaleform {
namespace GFx {

class Translator
{
public:
    virtual void* unknown000(uint32_t flags);
    virtual uint32_t GetCaps() const;
};

}
}

bool FUN_1422951f0(const Scaleform::GFx::Translator* object)
{
    return (object->GetCaps() >> 2) & 1;
}
}   // namespace f4m_1422951f0

// @f4 0x142295220
namespace f4m_142295220 {
class Object
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual bool unknown010();
};

bool FUN_142295220(Object* object)
{
    return !object->unknown010();
}
}   // namespace f4m_142295220

// @f4 0x142295270
namespace f4m_142295270 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

struct StyleSheet;

namespace Scaleform {
namespace GFx {

struct TextField
{
    struct CSSHolderBase
    {
        virtual void* unknown000();
        virtual void* unknown008();
        virtual void* unknown010();
        virtual void* unknown018();
        virtual StyleSheet* unknown020();
    };

    uint32_t unknown000[0x1b];
    uint8_t unknown06c;
    uint8_t unknown06d;
};

}
}

struct StyleSheet
{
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
    virtual bool unknown0b8();
};

bool FUN_142295270(const Scaleform::GFx::TextField* object)
{
    uint8_t index = object->unknown06d;
    if (index != 0)
    {
        Scaleform::GFx::TextField::CSSHolderBase* holder =
            (Scaleform::GFx::TextField::CSSHolderBase*)&object->unknown000[index];
        StyleSheet* sheet = holder->unknown020();
        return sheet->unknown0b8();
    }
    return false;
}
}   // namespace f4m_142295270

// @f4 0x1422952b0
namespace f4m_1422952b0 {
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
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void* vf7(void*, void*, int);
};

void FUN_14210ebf0(void*);
void FUN_14210ec90(void*);
void* FUN_1421e6400(Object*);
void FUN_1423eeaf0(void*, void*, void*, int);
void FUN_1423f2a90(void*);

void FUN_1422952b0(Object* apArg1, void* apArg2, void* apArg3, int apArg4)
{
    if (apArg1->me0->md8 != 0)
    {
        void* result = apArg1->me0->md8->vf7(apArg2, apArg3, apArg4);
        if (result != 0)
        {
            FUN_14210ebf0(result);
            FUN_1423eeaf0(result, apArg2, apArg3, apArg4);
            void* result4 = FUN_1421e6400(apArg1);
            FUN_1423f2a90(result4);
            FUN_14210ec90(result);
        }
    }
}
}   // namespace f4m_1422952b0

// @f4 0x142295370
namespace f4m_142295370 {
extern "C" void* FUN_142936d6e(void* dst, const void* src, size_t n);

namespace sf_ia_142295370 {

struct RefObj {
    uint64_t f00;
    int32_t refCount;
};

struct RefPtr {
    RefObj* pObject;
    RefPtr(const RefPtr& src) {
        if (src.pObject) {
            ++src.pObject->refCount;
        }
        pObject = src.pObject;
    }
};

struct SpanHeader {
    uint64_t a;
    uint64_t b;
    SpanHeader(const SpanHeader& o) {
        uint64_t t0 = o.a;
        uint64_t t1 = o.b;
        a = t0;
        b = t1;
    }
};

struct UrlZoneRange {
    SpanHeader p;
    RefPtr ptr;
    uint32_t f18;
    uint32_t f1c;
};

struct ArrayData {
    UrlZoneRange* Data;
    size_t Size;
    size_t Policy;
};

struct ArrayBase {
    ArrayData Data;
    __forceinline void InsertAt(size_t index, const UrlZoneRange& val);
};

} // namespace sf_ia_142295370

extern "C" void FUN_142297990(sf_ia_142295370::ArrayData* self, size_t newSize);

namespace sf_ia_142295370 {

__forceinline void ArrayBase::InsertAt(size_t index, const UrlZoneRange& val) {
    FUN_142297990(&Data, Data.Size + 1);
    if (index < Data.Size - 1) {
        FUN_142936d6e(Data.Data + index + 1, Data.Data + index, (Data.Size - index - 1) * sizeof(UrlZoneRange));
    }
    UrlZoneRange* dst = Data.Data + index;
    if (dst) {
        ::new (dst) UrlZoneRange(val);
    }
}

} // namespace sf_ia_142295370

extern "C" void FUN_142295370(sf_ia_142295370::ArrayBase* self, size_t index, const sf_ia_142295370::UrlZoneRange& val) {
    self->InsertAt(index, val);
}
}   // namespace f4m_142295370

// @f4 0x142295420
namespace f4m_142295420 {
struct StackObj20
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
    int m18; // +0x18
    int m1c; // +0x1c
};

struct Object;
struct Object2;

struct Object
{
    Object2* m0; // +0x0
    int m8; // +0x8
    int mc; // +0xc
};

struct Object2
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};

void FUN_14210ecb0(void*);
void FUN_142292e10(void*, void*, void*, void*);
void FUN_142298af0(void*, void*);

void FUN_142295420(void* apArg1, void* apArg2, void* apArg3, Object* apArg4)
{
    StackObj20 tmp;
    FUN_142292e10(apArg1, apArg2, apArg3, apArg4);
    Object2* value2 = apArg4->m0;
    tmp.m0 = apArg2;
    tmp.m8 = apArg3;
    if (value2 != 0)
    {
        ++value2->m8;
    }
    tmp.m10 = apArg4->m0;
    tmp.m18 = apArg4->m8;
    tmp.m1c = apArg4->mc;
    FUN_142298af0(apArg1, &tmp);
    if (tmp.m10 != 0)
    {
        FUN_14210ecb0(tmp.m10);
    }
}
}   // namespace f4m_142295420

// @f4 0x1422955a0
namespace f4m_1422955a0 {
// src: PC_PDB_2019 0x1422955a0

// A range array keeps its element count in the second member; its iterator holds
// the array and the current index. The template hierarchy behind them is not
// described by the shared headers.
struct RangeArrayBase
{
    unsigned char* m_data;
    unsigned long long m_size;
};

struct RangeIterator
{
    const RangeArrayBase* m_array;
    long long m_index;
};

bool FUN_1422955a0(const RangeIterator* iterator)
{
    return iterator->m_index < 0 || (unsigned long long)iterator->m_index >= iterator->m_array->m_size;
}
}   // namespace f4m_1422955a0

// @f4 0x1422955c0
namespace f4m_1422955c0 {
// Scaleform::GFx::TextField::IsFocusAllowed: a text field that cannot take focus refuses it; otherwise it must belong
// to the asking controller (or to all of them) and pass the interactive-object test.
// src: symbol map (?IsFocusAllowed@TextField@GFx@Scaleform@@UEAA_NPEAVMovieImpl@23@I@Z)

namespace Scaleform
{
namespace GFx
{
    class MovieImpl;

    struct TextDocView1422955c0
    {
        uint8_t unk00[0x80];
        uint16_t Flags;

        bool IsNoFocus() const { return (uint16_t)(Flags >> 12) & 1; }
    };

    class InteractiveObject
    {
    public:
        virtual bool IsFocusAllowed(MovieImpl* proot, unsigned int controllerIdx);
    };

    class TextField : public InteractiveObject
    {
    public:
        virtual bool IsFocusAllowed(MovieImpl* proot, unsigned int controllerIdx);

        uint8_t unk08[0xd8 - 0x08];
        TextDocView1422955c0* pDocument;
        uint8_t unke0[0x128 - 0xe0];
        unsigned int FocusGroupMask;
    };

    bool TextField::IsFocusAllowed(MovieImpl* proot, unsigned int controllerIdx)
    {
        if (pDocument->IsNoFocus())
            return false;
        return (FocusGroupMask == ~0u || FocusGroupMask == controllerIdx) &&
               InteractiveObject::IsFocusAllowed(proot, controllerIdx);
    }
}
}
}   // namespace f4m_1422955c0

// @f4 0x142295610
namespace f4m_142295610 {
// virtual bool Scaleform::GFx::TextField::IsFocusAllowed(Scaleform::GFx::MovieImpl* proot, unsigned int controllerIdx) const
// src: PC_PDB_2019 0x142295610
namespace Scaleform { namespace GFx {

class MovieImpl;

class TextFieldDef
{
public:
    char pad[0x80];
    unsigned short Flags;
    bool IsFlag12Set() const { return ((Flags >> 12) & 1) != 0; }
};

class InteractiveObject
{
public:
    virtual bool IsFocusAllowed(MovieImpl* proot, unsigned int controllerIdx) const;
};

class TextField : public InteractiveObject
{
public:
    char pad[0xd0];
    TextFieldDef* pDef;
    char pad2[0x128 - 0xe0];
    unsigned int FocusedControllerIdx;
    virtual bool IsFocusAllowed(MovieImpl* proot, unsigned int controllerIdx) const;
};

// src: PC_PDB_2019 0x142295610
bool TextField::IsFocusAllowed(MovieImpl* proot, unsigned int controllerIdx) const
{
    if (pDef->IsFlag12Set())
        return false;
    return (FocusedControllerIdx == ~0u || FocusedControllerIdx == controllerIdx) &&
           InteractiveObject::IsFocusAllowed(proot, controllerIdx);
}

}}
}   // namespace f4m_142295610

// @f4 0x142295660
namespace f4m_142295660 {
namespace Scaleform { namespace GFx {
enum FocusMovedType { GFx_FocusMovedByMouse = 1 };
class AvmTextFieldBase {
public:
    virtual void VUnk000();
    virtual void VUnk001();
    virtual void VUnk002();
    virtual void VUnk003();
    virtual void VUnk004();
    virtual void VUnk005();
    virtual void VUnk006();
    virtual void VUnk007();
    virtual void VUnk008();
    virtual void VUnk009();
    virtual void VUnk010();
    virtual void VUnk011();
    virtual void VUnk012();
    virtual void VUnk013();
    virtual void VUnk014();
    virtual void VUnk015();
    virtual void VUnk016();
    virtual void VUnk017();
    virtual void VUnk018();
    virtual void VUnk019();
    virtual bool IsFocusEnabled(FocusMovedType fmt) const;   // a0
};
class AvmDisplayObjBase {
public:
    virtual void VUnk000();
    virtual void VUnk001();
    virtual void VUnk002();
    virtual void VUnk003();
    virtual AvmTextFieldBase* ToAvmTextFieldBase();   // 20
};
class TextField {
public:
    virtual bool IsFocusEnabled(FocusMovedType fmt) const;
    bool HasAvmObject() const { return AvmObjOffset != 0; }
    AvmDisplayObjBase* GetAvmObjImpl() const { return (AvmDisplayObjBase*)((uint32_t*)this + AvmObjOffset); }
    AvmTextFieldBase* GetAvmTextField() const { return GetAvmObjImpl()->ToAvmTextFieldBase(); }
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
    uint32_t unk68;
    uint8_t unk6c;
    uint8_t AvmObjOffset;   // 6d
};
}}

using namespace Scaleform::GFx;

// src: PC_PDB_2019 0x142295660
bool TextField::IsFocusEnabled(FocusMovedType fmt) const {
    if (HasAvmObject())
        return GetAvmTextField()->IsFocusEnabled(fmt);
    return false;
}
}   // namespace f4m_142295660

// @f4 0x1422956a0
namespace f4m_1422956a0 {
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool FUN_1422956a0()
{
    return false;
}
}   // namespace f4m_1422956a0

// @f4 0x1422956b0
namespace f4m_1422956b0 {
// src: PC_PDB_2019 0x1422956b0
// Scaleform::GFx::TextField::IsHandCursor

namespace Scaleform
{
namespace GFx
{

// The interactive-object base of a display object; its state is not used here.
class InteractiveObject
{
public:
	char m_state[0xd8];
};

class TextField : public InteractiveObject
{
public:
	bool IsHandCursor() const;

	void* pDef;                         // 0xd8
	void* pDocument;                    // 0xe0
	void* pBinding;                     // 0xe8
	void* pFilters;                     // 0xf0
	int Alignment;                      // 0xf8
	unsigned long Flags;                // 0xfc
};

bool TextField::IsHandCursor() const
{
	return (Flags >> 15) & 1;
}

}   // namespace GFx
}   // namespace Scaleform
}   // namespace f4m_1422956b0

// @f4 0x1422956c0
namespace f4m_1422956c0 {
namespace Scaleform {
namespace GFx {

// A text field. Its base state and own members run up to the flags word; only that word is read here.
class TextField {
public:
    bool IsForceOneTimeAdvance() const;

private:
    unsigned char m_textFieldState[0xFC];
    unsigned long Flags;   // +0xFC
};

} // namespace GFx
} // namespace Scaleform

// src: PC_PDB_2019 0x1422956c0
bool Scaleform::GFx::TextField::IsForceOneTimeAdvance() const
{
    return (Flags >> 14) & 1;
}
}   // namespace f4m_1422956c0

// @f4 0x1422956d0
namespace f4m_1422956d0 {
struct UnkObject_1422956d0 {
    uint8_t unk00[0xfc];
    uint32_t flags;   
};

uint32_t FUN_1422956d0(UnkObject_1422956d0* obj)
{
    return (obj->flags >> 5) & 1;
}
}   // namespace f4m_1422956d0

// @f4 0x1422956e0
namespace f4m_1422956e0 {
struct UnkObject_1422956e0
{
    uint8_t unk00[0x80];
    uint16_t flags;                 
};

uint32_t FUN_1422956e0(const UnkObject_1422956e0* obj)
{
    return (obj->flags >> 7) & 1;
}
}   // namespace f4m_1422956e0

// @f4 0x1422956f0
namespace f4m_1422956f0 {
// src: PC_PDB_2019 0x1422956f0

namespace Scaleform
{
    namespace Render
    {
        // The font; only the italic bit of its flags is read here.
        class Font
        {
        public:
            bool IsItalic() const;

        private:
            uint8_t m_reserved[0x1c];
            unsigned int Flags;
        };

        // src: PC_PDB_2019 0x1422956f0
        bool Font::IsItalic() const
        {
            return (Flags & 1) != 0;
        }
    }
}
}   // namespace f4m_1422956f0

// @f4 0x142295700
namespace f4m_142295700 {
struct Object;

struct Object
{
    uint8_t pad0[0x28];
    int m28; // +0x28
};


bool FUN_142295700(Object* apArg1)
{
    return (apArg1->m28 == 1);
}
}   // namespace f4m_142295700

// @f4 0x142295710
namespace f4m_142295710 {
struct Object;

struct Object
{
    uint8_t pad0[0x28];
    int m28; // +0x28
};


bool FUN_142295710(Object* apArg1)
{
    return (apArg1->m28 == 2);
}
}   // namespace f4m_142295710

// @f4 0x142295720
namespace f4m_142295720 {
struct UnkObject_142295720 {
    uint8_t unk00[0xa0];
    uint16_t flags;             
};

uint32_t FUN_142295720(const UnkObject_142295720* obj)
{
    return (obj->flags >> 5) & 1;
}
}   // namespace f4m_142295720

// @f4 0x142295730
namespace f4m_142295730 {
struct UnkObject_142295730 {
    uint8_t unk000[0xfc];
    uint32_t flags;      
};

uint32_t FUN_142295730(UnkObject_142295730* obj)
{
    return (obj->flags >> 7) & 1;
}
}   // namespace f4m_142295730

// @f4 0x142295740
namespace f4m_142295740 {
// Constant affirmative answer for the interior-cell world location query.
bool FUN_142295740()
{
    return true;
}
}   // namespace f4m_142295740

// @f4 0x142295750
namespace f4m_142295750 {
// Constant affirmative answer for the interior-cell world location query.
bool FUN_142295750()
{
    return true;
}
}   // namespace f4m_142295750

// @f4 0x142295760
namespace f4m_142295760 {
uint8_t FUN_142295760(int64_t argument1)
{
  return (*(uint8_t *)(*(int64_t *)(argument1 + 0xe0) + 0x148) >> 2) & 1;
}
}   // namespace f4m_142295760

// @f4 0x142295780
namespace f4m_142295780 {
struct UnkObject_142295780 {
    uint8_t unk00[0x80];
    uint16_t flags;                 
};

uint32_t FUN_142295780(const UnkObject_142295780* obj)
{
    return (obj->flags >> 1) & 1;
}
}   // namespace f4m_142295780

// @f4 0x142295790
namespace f4m_142295790 {
struct Object;

struct Object
{
    uint8_t pad0[0xfe];
    unsigned short mfe; // +0xfe
};


int FUN_142295790(Object* apArg1)
{
    return apArg1->mfe & 1;
}
}   // namespace f4m_142295790

// @f4 0x1422957a0
namespace f4m_1422957a0 {
struct UnkObject_1422957a0 {
    uint8_t unk000[0xfc];
    uint32_t flags;      
};

uint32_t FUN_1422957a0(UnkObject_1422957a0* obj)
{
    return (obj->flags >> 10) & 1;
}
}   // namespace f4m_1422957a0

// @f4 0x1422957b0
namespace f4m_1422957b0 {
struct UnkObject_1422957b0 {
    uint8_t unk00[0xfc];
    uint32_t flags;      
};

bool FUN_1422957b0(UnkObject_1422957b0* obj)
{
    return (obj->flags >> 3) & 1;
}
}   // namespace f4m_1422957b0

// @f4 0x1422957c0
namespace f4m_1422957c0 {
struct UnkObject_1422957c0 {
    uint8_t unk00[0xfc];
    uint32_t flags;      
};

uint32_t FUN_1422957c0(UnkObject_1422957c0* obj)
{
    return (obj->flags >> 12) & 1;
}
}   // namespace f4m_1422957c0

// @f4 0x1422957d0
namespace f4m_1422957d0 {
struct UnkObject_1422957d0 {
    uint8_t unk00[0xa0];
    uint16_t flags;             
};

uint32_t FUN_1422957d0(const UnkObject_1422957d0* obj)
{
    return (obj->flags >> 7) & 1;
}
}   // namespace f4m_1422957d0

// @f4 0x1422957e0
namespace f4m_1422957e0 {
struct Inner_1422957e0 {
    uint8_t unk00[0xa0];
    uint16_t flags; 
};

struct Middle_1422957e0 {
    uint8_t unk00[0xd8];
    Inner_1422957e0* inner; 
};

struct Outer_1422957e0 {
    uint8_t unk00[0xe0];
    Middle_1422957e0* middle; 
};

bool FUN_1422957e0(Outer_1422957e0* outer)
{
    Inner_1422957e0* inner = outer->middle->inner;
    if (inner)
        return ((inner->flags >> 7) & 1) != 0;
    return false;
}
}   // namespace f4m_1422957e0

// @f4 0x142295810
namespace f4m_142295810 {
struct UnkObject_142295810 {
    uint8_t unk000[0xfc];
    uint32_t unkFC;
};

bool FUN_142295810(UnkObject_142295810* obj)
{
    return (obj->unkFC >> 2) & 1;
}
}   // namespace f4m_142295810

// @f4 0x142295820
namespace f4m_142295820 {
struct UnkObject_142295820 {
    uint8_t unk00[0x80];
    uint16_t flags;                 
};

uint32_t FUN_142295820(const UnkObject_142295820* obj)
{
    return (obj->flags >> 2) & 1;
}
}   // namespace f4m_142295820

// @f4 0x142295830
namespace f4m_142295830 {
namespace Scaleform {
namespace Render {
class TextLayout {
public:
    class Builder;
};

namespace Text {
class EditorKitBase {
public:
    virtual ~EditorKitBase();
    virtual void AddDrawCursorInfo(TextLayout::Builder&);
    virtual bool IsReadOnly() const;
};

class DocView {
public:
    const EditorKitBase* GetEditorKit() const
    {
        return *reinterpret_cast<EditorKitBase* const*>(reinterpret_cast<const char*>(this) + 0xd8);
    }
};
}
}

namespace GFx {
class TextFieldDef {
    struct CharacterFlags {
        unsigned char : 3;
        bool ReadOnly : 1;
    };

public:
    bool IsReadOnly() const
    {
        const CharacterFlags& flags =
            *reinterpret_cast<const CharacterFlags*>(reinterpret_cast<const char*>(this) + 0x80);
        return flags.ReadOnly;
    }
};

class TextField {
    const TextFieldDef* GetTextFieldDef() const
    {
        return *reinterpret_cast<TextFieldDef* const*>(reinterpret_cast<const char*>(this) + 0xd8);
    }

    const Render::Text::DocView* GetDocView() const
    {
        return *reinterpret_cast<Render::Text::DocView* const*>(
            reinterpret_cast<const char*>(this) + 0xe0);
    }

public:
    bool IsReadOnly() const;
};

// src: PC_PDB_2019 0x142295830
bool TextField::IsReadOnly() const
{
    if (const Render::Text::EditorKitBase* editor = GetDocView()->GetEditorKit())
        return editor->IsReadOnly();
    return GetTextFieldDef()->IsReadOnly();
}
}
}
}   // namespace f4m_142295830

// @f4 0x142295870
namespace f4m_142295870 {
struct UnkObject_142295870 {
    uint8_t unk00[0x80];
    uint16_t unk80;
};

uint32_t FUN_142295870(const UnkObject_142295870* obj)
{
    return (obj->unk80 >> 3) & 1;
}
}   // namespace f4m_142295870

// @f4 0x142295880
namespace f4m_142295880 {
// src: PC_PDB_2019 0x142295880

// The translation record the text field fills in; only the flags byte this accessor reads is
// declared here.

class TranslateInfo
{
public:
    bool IsResultHtml() const;

    unsigned char m_unk000[0x18];  // 0x00
    unsigned char m_flags;         // 0x18: bit 1 records that the result is HTML
};

bool TranslateInfo::IsResultHtml() const
{
    return (m_flags >> 1) & 1;
}
}   // namespace f4m_142295880

// @f4 0x142295890
namespace f4m_142295890 {
struct UnkObject_142295890 {
    uint8_t unk00[0xa0];
    uint16_t unkA0;
};

uint32_t FUN_142295890(const UnkObject_142295890* obj)
{
    return (obj->unkA0 >> 1) & 1;
}
}   // namespace f4m_142295890

// @f4 0x1422958a0
namespace f4m_1422958a0 {
struct TextFieldData
{
    uint8_t unknown000[0xa0];
    uint8_t unknown0a0Bit0 : 1;
    uint8_t unknown0a0Bit1 : 1;
    uint8_t unknown0a0Bits2to7 : 6;
};

struct DisplayObject
{
    uint8_t unknown000[0x80];
    uint8_t unknown080Bits0to4 : 5;
    uint8_t unknown080Bit5 : 1;
    uint8_t unknown080Bits6to7 : 2;
    uint8_t unknown081[0x57];
    TextFieldData* textFieldData;
};

class ScaleformGFxTextField
{
public:
    bool FUN_1422958a0() const;

    uint8_t unknown000[0xd8];
    DisplayObject* unknown0d8;
    DisplayObject* unknown0e0;
};

bool ScaleformGFxTextField::FUN_1422958a0() const
{
    DisplayObject* object = unknown0e0;
    TextFieldData* data = object->textFieldData;
    if (data != nullptr)
    {
        return data->unknown0a0Bit1;
    }
    DisplayObject* fallback = unknown0d8;
    return fallback->unknown080Bit5;
}
}   // namespace f4m_1422958a0

// @f4 0x1422958e0
namespace f4m_1422958e0 {
struct UnkObject_1422958e0 {
    uint8_t unk00[0x80];
    uint16_t flags;             
};

uint32_t FUN_1422958e0(const UnkObject_1422958e0* obj)
{
    return (obj->flags >> 5) & 1;
}
}   // namespace f4m_1422958e0

// @f4 0x1422958f0
namespace f4m_1422958f0 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace Scaleform { namespace GFx {

class InteractiveObject
{
public:
    bool FUN_1422958f0() const;

    uint8_t unknown000[0xb8];
    unsigned long Flags;
};

bool InteractiveObject::FUN_1422958f0() const
{
    unsigned long value = Flags & 0x60;
    if (value == 0 || value == 0x60)
        return false;
    return true;
}

} }
}   // namespace f4m_1422958f0

// @f4 0x142295910
namespace f4m_142295910 {
// src: PDB 1.10.155
struct TextFieldDef
{
    char reserved00[0x80];
    unsigned short Flags; // Flags_WasStatic is bit 12
};

// src: PDB 1.10.155
struct DocView
{
    char reserved00[0xd8];
    void* pEditorKit;
};

// src: PDB 1.10.155
struct TextField
{
    void** vtable;                 // 0x00
    char reserved08[0x65];
    unsigned char AvmObjOffset;    // 0x6d
    char reserved6e[0x4a];
    unsigned int Flags;            // 0xb8
    char reservedbc[0x1c];
    TextFieldDef* pDef;            // 0xd8
    DocView* pDocument;            // 0xe0
};

struct Matrix3x4
{
    void** vtable;
};

typedef bool (*BoolCall)(const void*);
typedef Matrix3x4* (*GetMatrixCall)(const void*);
typedef bool (*MatrixBoolCall)(Matrix3x4*);

inline bool IsTabEnabledFlagFalse(const TextField* self)
{
    unsigned int flags = self->Flags & 0x60;
    return flags != 0 && flags != 0x60;
}

// src: PC_PDB_2019 0x142295910
bool FUN_142295910(const TextField* self)
{
    if (((unsigned char)(self->pDef->Flags >> 12) & 1) == 0 &&
        ((BoolCall)self->vtable[0x1d8 / 8])(self))
    {
        void* editorKit = self->pDocument->pEditorKit;
        bool readOnly;
        if (editorKit != nullptr)
            readOnly = ((BoolCall)(*(void***)editorKit)[2])(editorKit);
        else
            readOnly = ((unsigned char)(self->pDef->Flags >> 3) & 1) != 0;

        if (!readOnly)
        {
            unsigned int flags = self->Flags & 0x60;
            if (flags == 0)
            {
                unsigned char offset = self->AvmObjOffset;
                if (offset != 0)
                {
                    unsigned __int64 index = offset;
                    void** subVtable = *(void***)((char*)self + index * 4u);
                    Matrix3x4* matrix = ((GetMatrixCall)subVtable[4])((char*)self + index * 4u);
                    return ((MatrixBoolCall)matrix->vtable[0xa8 / 8])(matrix);
                }
            }
            return !IsTabEnabledFlagFalse(self);
        }
    }
    return false;
}
}   // namespace f4m_142295910

// @f4 0x142295a00
namespace f4m_142295a00 {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_TextField.cpp, TextField::IsUrlTheSame
// src: Scaleform GFx 4.3.28, Src/Kernel/SF_Range.h, Range / RangeData / RangeDataArray
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_TextField.h, TextField::CSSHolderBase
// src: PC_PDB_2019 0x142295a00

namespace Scaleform {

typedef size_t UPInt;
typedef long long SPInt;

class Range
{
public:
    SPInt Index;
    UPInt Length;
    SPInt LastIndex() const { return Index + Length - 1; }
    SPInt FirstIndex() const { return Index; }
    bool Intersects(const Range& r) const { return (r.LastIndex() >= FirstIndex()) && (LastIndex() >= r.FirstIndex()); }
};

template<class T>
class RangeData : public Range
{
public:
    T Data;
};

template<class T>
class ArrayStub
{
public:
    T* pData;
    UPInt Size;
    UPInt Capacity;
    UPInt GetSize() const { return Size; }
};

template<class T>
class RangeDataArray
{
public:
    ArrayStub<RangeData<T> > Ranges;
    UPInt Count() const { return Ranges.GetSize(); }
    RangeData<T>& operator[](UPInt position) { return Ranges.pData[position]; }
    const RangeData<T>& operator[](UPInt position) const { return Ranges.pData[position]; }
};

namespace GFx {

class TextField
{
public:
    struct UrlZone
    {
        void* SavedFmt;
        unsigned HitCount;
        unsigned OverCount;
    };
    struct CSSHolderBase
    {
        virtual ~CSSHolderBase() {}
        RangeDataArray<UrlZone> UrlZones;
        struct MouseStateType
        {
            unsigned UrlZoneIndex;
            bool OverBit;
            bool HitBit;
        } MouseState[1];
    };

    bool IsUrlTheSame(unsigned mouseIndex, const Scaleform::Range& urlRange);

private:
    char pad[0x108];
    CSSHolderBase* pCSSData;
};

bool TextField::IsUrlTheSame(unsigned mouseIndex, const Scaleform::Range& urlRange)
{
    bool rv = true;
    if (pCSSData)
    {
        for (unsigned i = 0, zonesNum = (unsigned)pCSSData->UrlZones.Count(); i < zonesNum; ++i)
        {
            if (pCSSData->UrlZones[i].Intersects(urlRange))
            {
                if (pCSSData->MouseState[mouseIndex].UrlZoneIndex != i + 1)
                {
                    rv = false;
                    break;
                }
            }
        }
    }
    return rv;
}

} // GFx
} // Scaleform
}   // namespace f4m_142295a00

// @f4 0x142295c60
namespace f4m_142295c60 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform {
namespace GFx {

class Translator {
public:
    virtual void unknown000() const;
    virtual uint32_t unknown008() const;

    bool FUN_142295c60() const;
};

bool Translator::FUN_142295c60() const
{
    return (unknown008() >> 1) & 1;
}

}
}
}   // namespace f4m_142295c60

// @f4 0x142295c80
namespace f4m_142295c80 {
struct Outer_142297c60;

struct ResultObj_142295c80
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual void unk28() = 0;
    virtual void unk30() = 0;
    virtual void unk38() = 0;
    virtual void unk40() = 0;
    virtual void unk48() = 0;
    virtual void unk50() = 0;
    virtual void unk58() = 0;
    virtual void unk60() = 0;
    virtual void unk68() = 0;
    virtual void unk70() = 0;
    virtual void unk78() = 0;
    virtual void unk80() = 0;
    virtual void unk88() = 0;
    virtual void unk90() = 0;
    virtual void unk98() = 0;
    virtual void unka0() = 0;
    virtual void unka8() = 0;
    virtual void unkb0() = 0;
    virtual void unkb8() = 0;
    virtual void unkc0() = 0;
};

struct ChildObj_142295c80
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual ResultObj_142295c80* unk20() = 0;
};

struct Object_142295c80
{
    uint32_t slots[0x1b];       
    uint8_t unk6c;              
    uint8_t selector;           
};
void* FUN_1421e6400(Outer_142297c60*);
extern void* FUN_1423f2a90(void* value);

void* FUN_142295c80(Object_142295c80* object)
{
    uint8_t selector = object->selector;
    if (selector != 0)
    {
        ChildObj_142295c80* child = reinterpret_cast<ChildObj_142295c80*>(&object->slots[selector]);
        ResultObj_142295c80* result = child->unk20();
        result->unkc0();
    }
    return FUN_1423f2a90(FUN_1421e6400((Outer_142297c60*)object));
}
}   // namespace f4m_142295c80

// @f4 0x142295cc0
namespace f4m_142295cc0 {
// src: PC_PDB_2019 0x142295cc0
//
// TextField::OnCharEvent feeds a character to the text field when it has the focus. A static
// field ignores characters; a field without an editor kit, or a read-only one that cannot be
// selected, does not take them either. The character is handed to the script object first and
// reaches the editor kit only if that object accepts it.

namespace Scaleform
{
namespace GFx
{

class MovieImpl
{
};

// The object that owns the movie; only the movie pointer this unit reaches is described.
class MovieContext
{
public:
    unsigned char m_reserved[0x10];  // 0x00
    MovieImpl* pMovieImpl;           // 0x10
};

// Reference-counted pointer to an engine object.
template <class T>
class Ptr
{
public:
    T* pObject;  // 0x00

    T* operator->() const
    {
        return pObject;
    }
};

class TextFieldDef
{
public:
    unsigned char m_reserved[0x80];  // 0x00
    unsigned short m_flags;          // 0x80

    bool WasStatic() const
    {
        return ((m_flags >> 12) & 1) != 0;
    }
};

namespace Text
{
class EditorKit;
}

namespace Render
{
namespace Text
{
class DocView
{
public:
    unsigned char m_reserved[0xd8];       // 0x00
    GFx::Text::EditorKit* pEditorKit;     // 0xd8

    bool HasEditorKit() const
    {
        return pEditorKit != 0;
    }
};
}  // namespace Text
}  // namespace Render

namespace AS3
{
class AvmTextField;
class AvmObject;

class AvmObject
{
public:
    virtual void Unused00();
    virtual void Unused01();
    virtual void Unused02();
    virtual void Unused03();
    virtual AvmTextField* GetAvmTextField();
};

class AvmTextField
{
public:
    virtual void Unused00();
    virtual void Unused01();
    virtual void Unused02();
    virtual void Unused03();
    virtual void Unused04();
    virtual void Unused05();
    virtual void Unused06();
    virtual void Unused07();
    virtual void Unused08();
    virtual void Unused09();
    virtual void Unused10();
    virtual void Unused11();
    virtual void Unused12();
    virtual void Unused13();
    virtual void Unused14();
    virtual void Unused15();
    virtual void Unused16();
    virtual void Unused17();
    virtual void Unused18();
    virtual void Unused19();
    virtual void Unused20();
    virtual void Unused21();
    virtual void Unused22();
    virtual void Unused23();
    virtual void Unused24();
    virtual void Unused25();
    virtual void Unused26();
    virtual bool OnCharEvent(unsigned short wcharCode, unsigned int controllerIdx);
};
}  // namespace AS3

namespace Text
{
class EditorKit
{
public:
    virtual void Unused00();
    virtual void Unused01();
    virtual bool IsReadOnly();
    virtual void Unused03();

    bool OnChar(unsigned long wcharCode);
};
}  // namespace Text

class InteractiveObject
{
public:
    virtual void Unused00();

    unsigned char m_displayObject[0x18];             // 0x08
    MovieContext* m_pMovieContext;                   // 0x20
    unsigned char m_displayObjectRest[0x6d - 0x28];  // 0x28
    unsigned char m_avmSlot;                         // 0x6d
    unsigned char m_padding[0xd8 - 0x6e];            // 0x6e
};

class TextField : public InteractiveObject
{
public:
    virtual bool OnCharEvent(unsigned long wcharCode, unsigned int controllerIdx);

    bool IsSelectable() const;

    Ptr<TextFieldDef> pDef;           // 0xd8
    Ptr<Render::Text::DocView> pDocument;  // 0xe0
    unsigned char m_reserved0[0x128 - 0xe8];  // 0xe8
    unsigned int FocusedControllerIdx;        // 0x128

    MovieImpl* GetMovieImpl() const
    {
        return m_pMovieContext->pMovieImpl;
    }

    Text::EditorKit* GetEditorKit() const
    {
        return pDocument->pEditorKit;
    }

    AS3::AvmObject* GetAvmObject() const
    {
        unsigned int* const pSlot = reinterpret_cast<unsigned int*>(const_cast<TextField*>(this)) + m_avmSlot;
        return reinterpret_cast<AS3::AvmObject*>(pSlot);
    }
};

bool TextField::OnCharEvent(unsigned long wcharCode, unsigned int controllerIdx)
{
    if (pDef->WasStatic())
        return false;

    // cursor positioning is available for selectable readonly text fields
    MovieImpl* proot = GetMovieImpl();
    if (!proot || !pDocument->HasEditorKit() ||
        (GetEditorKit()->IsReadOnly() && !IsSelectable()))
        return true;

    if (FocusedControllerIdx != controllerIdx)
        return true;

    AS3::AvmTextField* pavmTextField = GetAvmObject()->GetAvmTextField();
    if (pavmTextField->OnCharEvent((unsigned short)wcharCode, controllerIdx))
        GetEditorKit()->OnChar(wcharCode);

    return true;
}

}  // namespace GFx
}  // namespace Scaleform
}   // namespace f4m_142295cc0

// @f4 0x142295e90
namespace f4m_142295e90 {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
extern void FUN_14210ec90(uint64_t);
extern uint64_t FUN_1421e6400(uint64_t);
extern void FUN_1422049d0(uint64_t);
extern void FUN_1423f2a90(uint64_t);

void FUN_142295e90(int64_t argument1)
{
  int64_t value1;
  uint64_t value2;

  *(uint16_t *)(argument1 + 0x6a) = *(uint16_t *)(argument1 + 0x6a) | 0x1000;
  value1 = *(int64_t *)(*(int64_t *)(argument1 + 0x20) + 0x10);
  if (value1 != 0) {
    value1 = ((Callback2R)(*(uint64_t *)(*(int64_t *)(value1 + 0x10) + 0x18)))((uint64_t)(value1 + 0x10), (uint64_t)(0x1b));
    if (value1 != 0) {
      FUN_14210ec90((uint64_t)(value1));
    }
  }
  value2 = FUN_1421e6400((uint64_t)(argument1));
  FUN_1423f2a90((uint64_t)(value2));
  FUN_1422049d0((uint64_t)(argument1));
  return;
}
}   // namespace f4m_142295e90
