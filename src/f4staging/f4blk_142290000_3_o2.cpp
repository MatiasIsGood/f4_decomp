// src/f4staging/f4blk_142290000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x142293040
namespace f4m_142293040 {
// src: PC_PDB_2019 0x142293040
void FUN_14210ecb0(void* self);

class Manager
{
public:
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual void slot8();
    virtual void slot9();
    virtual void slot10();
    virtual void slot11();
    virtual void reclaim();
};

extern Manager* DAT_146577eb0;

struct ValueNode
{
    void* m_ptr;
    void* m_ref;
};

struct Entry
{
    __int64 m_next;
    unsigned __int64 m_hash;
    ValueNode m_value;
};

void FUN_142293040(Entry* self)
{
    if (self->m_value.m_ref)
        FUN_14210ecb0(self->m_value.m_ref);
    void* p = (void*)((unsigned __int64)self->m_value.m_ptr & ~3ull);
    if (_InterlockedDecrement((long*)((char*)p + 8)) == 0)
    {
        Manager* manager = DAT_146577eb0;
        manager->reclaim();
    }
    self->m_next = -2;
}
}   // namespace f4m_142293040

// @f4 0x142293100
namespace f4m_142293100 {
namespace Scaleform
{
    typedef size_t UPInt;

    namespace Alg
    {
        template<class T>
        inline const T PMin(const T a, const T b)
        {
            return (a < b) ? a : b;
        }
    }

    template<class C>
    class Ptr
    {
    public:
        C* operator->() const { return pObject; }
        C* GetPtr() const { return pObject; }

        C* pObject;
    };

    class RefCountImplCore
    {
    public:
        virtual ~RefCountImplCore();

        volatile int RefCount;
    };

    namespace Render { namespace Text
    {
        class DocView;

        class EditorKitBase : public RefCountImplCore
        {
        public:
            UPInt GetBeginSelection() const;

            Ptr<DocView> pDocView;
        };

        class DocView : public RefCountImplCore
        {
        public:
            bool HasEditorKit() const { return pEditorKit.GetPtr() != 0; }
            EditorKitBase* GetEditorKit() const { return pEditorKit.GetPtr(); }
            UPInt GetBeginSelection() const { return Alg::PMin(BeginSelection, EndSelection); }

        uint64_t unk10;
        uint64_t unk18;
        uint64_t unk20;
        uint64_t unk28;
        uint64_t unk30;
            UPInt BeginSelection;
            UPInt EndSelection;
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
            Ptr<EditorKitBase> pEditorKit;
        };

        inline UPInt EditorKitBase::GetBeginSelection() const
        {
            return pDocView->GetBeginSelection();
        }
    } }

    namespace GFx
    {
        class TextFieldDef;

        class InteractiveObject
        {
        public:
            virtual ~InteractiveObject();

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
        };

        class TextField : public InteractiveObject
        {
        public:
            UPInt GetBeginIndex() const;

            Ptr<TextFieldDef>          pDef;
            Ptr<Render::Text::DocView> pDocument;
        };

        // src: PC_PDB_2019 0x142293100
        UPInt TextField::GetBeginIndex() const
        {
            if (pDocument->HasEditorKit())
                return pDocument->GetEditorKit()->GetBeginSelection();
            return 0;
        }
    }
}
}   // namespace f4m_142293100

// @f4 0x142293130
namespace f4m_142293130 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace Scaleform {
namespace Render {
namespace Text {

class DocView
{
public:
    uint8_t unknown000[0x38];
    uint64_t BeginSelection;
    uint64_t EndSelection;
};

}
}
}

uint64_t FUN_142293130(const Scaleform::Render::Text::DocView* object)
{
    uint64_t endSelection = object->EndSelection;
    if (object->BeginSelection < endSelection)
        return object->BeginSelection;
    return endSelection;
}
}   // namespace f4m_142293130

// @f4 0x142293140
namespace f4m_142293140 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

struct EditorKitData
{
    uint8_t unknown000[0x38];
    uint64_t unknown038;
    uint64_t unknown040;
};

struct EditorKit
{
    uint8_t unknown000[0x10];
    EditorKitData* unknown010;
};

uint64_t FUN_142293140(const EditorKit* object)
{
    EditorKitData* data = object->unknown010;
    uint64_t value = data->unknown040;
    if (data->unknown038 < value)
        value = data->unknown038;
    return value;
}
}   // namespace f4m_142293140

// @f4 0x142293160
namespace f4m_142293160 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0xe0];
    Object2* me0; // +0xe0
};

struct Object2
{
    uint8_t pad0[0x138];
    int m138; // +0x138
};


int FUN_142293160(Object* apArg1)
{
    return apArg1->me0->m138;
}
}   // namespace f4m_142293160

// @f4 0x142293170
namespace f4m_142293170 {
namespace Scaleform {
namespace Render {
namespace Text {

// A doc view's layout up to the border colour. The class stores its state in a reference-counted
// base and a set of view members; only the border colour is read here, so the preceding span is
// left as one named region at the offset the class records.
class DocView {
public:
    unsigned long GetBorderColor() const;

private:
    unsigned char m_viewState[0x138];
    unsigned long BorderColor;   // +0x138
};

} // namespace Text
} // namespace Render
} // namespace Scaleform

// src: PC_PDB_2019 0x142293170
unsigned long Scaleform::Render::Text::DocView::GetBorderColor() const
{
    return BorderColor;
}
}   // namespace f4m_142293170

// @f4 0x142293180
namespace f4m_142293180 {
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
    uint8_t pad0[0x138];
    int m138; // +0x138
};

struct Object3
{
    int m0; // +0x0
};


void* FUN_142293180(Object* apArg1, Object3* apArg2)
{
    apArg2->m0 = apArg1->me0->m138;
    return apArg2;
}
}   // namespace f4m_142293180

// @f4 0x1422931e0
namespace f4m_1422931e0 {
struct Object;

struct Object
{
    uint8_t pad0[0x108];
    void* m108; // +0x108
};


void* FUN_1422931e0(Object* apArg1)
{
    return apArg1->m108;
}
}   // namespace f4m_1422931e0

// @f4 0x1422931f0
namespace f4m_1422931f0 {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *FUN_1422931f0();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::FUN_1422931f0()
{
    return form;
}
}   // namespace f4m_1422931f0

// @f4 0x142293200
namespace f4m_142293200 {
// FUN_142293200: returns the 64-bit value stored at offset 0x10 of its object.
struct FUN_14231e9c0_Object
{
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    uint64_t unk10;
};

uint64_t FUN_142293200(FUN_14231e9c0_Object *object)
{
    return object->unk10;
}
}   // namespace f4m_142293200

// @f4 0x142293210
namespace f4m_142293210 {
// FUN_142293210: returns the 64-bit value stored at offset 0x10 of its object.
struct FUN_14231e9c0_Object
{
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    uint64_t unk10;
};

uint64_t FUN_142293210(FUN_14231e9c0_Object *object)
{
    return object->unk10;
}
}   // namespace f4m_142293210

// @f4 0x142293220
namespace f4m_142293220 {
namespace Scaleform
{
    typedef size_t UPInt;
    typedef intptr_t SPInt;

    template<class C>
    class Ptr
    {
    public:
        C* operator->() const { return pObject; }
        C* GetPtr() const { return pObject; }

        C* pObject;
    };

    class RefCountImplCore
    {
    public:
        virtual ~RefCountImplCore();

        volatile int RefCount;
    };

    namespace Render { namespace Text
    {
        class EditorKitBase : public RefCountImplCore
        {
        public:
            virtual void VirtualSlot01();
            virtual bool IsReadOnly() const;

            enum { Flags_Selectable = 0x2 };

            bool IsSelectable() const { return (Flags & Flags_Selectable) != 0; }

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
            uint8_t Flags;
        };

        class DocView : public RefCountImplCore
        {
        public:
            bool HasEditorKit() const { return pEditorKit.GetPtr() != 0; }
            EditorKitBase* GetEditorKit() const { return pEditorKit.GetPtr(); }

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
            Ptr<EditorKitBase> pEditorKit;
        };
    } }

    namespace GFx
    {
        namespace Text
        {
            class EditorKit : public Render::Text::EditorKitBase
            {
            public:
                UPInt GetCursorPos() const;
            };
        }

        class TextFieldDef
        {
        public:
            virtual ~TextFieldDef();

            enum
            {
                Flags_ReadOnly = 0x08,
                Flags_Selectable = 0x20
            };

            bool IsReadOnly() const { return (Flags & Flags_ReadOnly) != 0; }
            bool IsSelectable() const { return (Flags & Flags_Selectable) != 0; }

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
            uint8_t Flags;
        };

        class InteractiveObject
        {
        public:
            virtual ~InteractiveObject();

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
        };

        class TextField : public InteractiveObject
        {
        public:
            Text::EditorKit* GetEditorKit() const { return static_cast<Text::EditorKit*>(pDocument->GetEditorKit()); }
            bool HasEditorKit() const { return pDocument->HasEditorKit(); }

            bool IsReadOnly() const { return HasEditorKit() ? GetEditorKit()->IsReadOnly() : pDef->IsReadOnly(); }
            bool IsSelectable() const { return HasEditorKit() ? GetEditorKit()->IsSelectable() : pDef->IsSelectable(); }

            SPInt GetCaretIndex() const;

            Ptr<TextFieldDef>          pDef;
            Ptr<Render::Text::DocView> pDocument;
        };

        // -1 when the field has no caret (read-only and not selectable, or no editor).
        // src: PC_PDB_2019 0x142293220
        SPInt TextField::GetCaretIndex() const
        {
            if (!IsReadOnly() || IsSelectable())
            {
                if (HasEditorKit())
                    return GetEditorKit()->GetCursorPos();
            }
            return -1;
        }
    }
}
}   // namespace f4m_142293220

// @f4 0x1422932c0
namespace f4m_1422932c0 {
struct Object;

struct Object
{
    uint8_t pad0[0xd8];
    void* md8; // +0xd8
};


void* FUN_1422932c0(Object* apArg1)
{
    return apArg1->md8;
}
}   // namespace f4m_1422932c0

// @f4 0x1422932d0
namespace f4m_1422932d0 {
void FUN_142122ec0(void*, void*);

void* FUN_1422932d0(void* apArg1, void* apArg2)
{
    FUN_142122ec0(apArg2, apArg2);
    return apArg2;
}
}   // namespace f4m_1422932d0

// @f4 0x1422932f0
namespace f4m_1422932f0 {
extern void FUN_142122ec0(uint64_t);
extern void FUN_1421e56d0(uint64_t, uint64_t);

uint64_t FUN_1422932f0(int64_t argument1,uint64_t argument2)
{
  FUN_142122ec0((uint64_t)(argument2));
  FUN_1421e56d0((uint64_t)(argument1 + -0x130), (uint64_t)(argument2));
  return argument2;
}
}   // namespace f4m_1422932f0

// @f4 0x142293330
namespace f4m_142293330 {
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


void* FUN_142293330(Object* apArg1, Object2* apArg2)
{
    apArg2->m0 = apArg1->vf3(0x19);
    return apArg2;
}
}   // namespace f4m_142293330

// @f4 0x142293350
namespace f4m_142293350 {
struct Result_142293350
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void* unk18() = 0;
};

struct Service_142293350
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual void unk28() = 0;
    virtual void unk30() = 0;
    virtual Result_142293350* unk38() = 0;
};

struct Intermediate_142293350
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
    Service_142293350* unkD8; 
};

struct Root_142293350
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
    Intermediate_142293350* unkE0; 
};

void FUN_14210ebf0(Result_142293350* result);
void FUN_14210ec90(void*);

void* FUN_142293350(Root_142293350* root)
{
    Service_142293350* service = root->unkE0->unkD8;
    Result_142293350* result = service->unk38();
    if (result) {
        FUN_14210ebf0(result);
        void* value = result->unk18();
        FUN_14210ec90((void*)result);
        return value;
    }
    return 0;
}
}   // namespace f4m_142293350

// @f4 0x1422933b0
namespace f4m_1422933b0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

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
    virtual Object4* vf7();
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    virtual void* vf2();
};

void FUN_14210ebf0(Object4*);
void FUN_14210ec90(Object4*);

void* FUN_1422933b0(Object* apArg1)
{
    if (apArg1->me0->md8 != 0)
    {
        Object4* result = apArg1->me0->md8->vf7();
        if (result != 0)
        {
            FUN_14210ebf0(result);
            void* result3 = result->vf2();
            FUN_14210ec90(result);
            return result3;
        }
    }
    return 0;
}
}   // namespace f4m_1422933b0

// @f4 0x142293410
namespace f4m_142293410 {
struct Result_142293350;

struct Found_142293410;
struct Interface_142293410;
struct Middle_142293410;

struct Root_142293410 {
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
    Middle_142293410* middle; 
};

struct Middle_142293410 {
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
    Interface_142293410* target; 
};

struct Interface_142293410 {
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual void unk28() = 0;
    virtual void unk30() = 0;
    virtual Found_142293410* unk38() = 0;
};

struct Found_142293410 {
    virtual void unk00() = 0;
    virtual int64_t unk08() = 0;
};
void FUN_14210ebf0(Result_142293350*);
void FUN_14210ec90(void*);

int64_t FUN_142293410(Root_142293410* root)
{
    Middle_142293410* middle = root->middle;
    Interface_142293410* iface = middle->target;
    if (iface != 0) {
        Found_142293410* object = iface->unk38();
        if (object != 0) {
            FUN_14210ebf0((Result_142293350*)object);
            int64_t value = object->unk08();
            FUN_14210ec90((void*)object);
            return value;
        }
    }
    return -1;
}
}   // namespace f4m_142293410

// @f4 0x1422935a0
namespace f4m_1422935a0 {
struct Inner_1422935a0
{
    uint8_t unk00[0x80];
    uint8_t flags80;
};

struct Middle_1422935a0
{
    uint8_t unk00[0xa0];
    uint8_t flagsA0;
};

struct Outer_1422935a0
{
    uint8_t unk00[0xd8];
    Middle_1422935a0* inner;
};

struct Object_1422935a0
{
    uint8_t unk00[0xd8];
    Inner_1422935a0* innerD8;
    Outer_1422935a0* outerE0;
    uint8_t unkE8[0xfc - 0xe8];
    uint32_t flagsFC;
};

int FUN_142204570(Object_1422935a0* object);

int FUN_1422935a0(Object_1422935a0* object)
{
    if ((uint8_t)(object->flagsFC >> 5) & 1)
        return 1;

    Outer_1422935a0* outer = object->outerE0;
    Middle_1422935a0* middle = outer->inner;

    uint8_t bit;
    if (middle != 0)
        bit = (uint8_t)(middle->flagsA0 >> 1) & 1;
    else
        bit = (uint8_t)(object->innerD8->flags80 >> 5) & 1;

    if (bit)
        return 2;

    return FUN_142204570(object);
}
}   // namespace f4m_1422935a0

// @f4 0x142293600
namespace f4m_142293600 {
struct Obj_142293600
{
    char pad[16];
    char f;
};

void* FUN_142293600(Obj_142293600* p)
{
    return &p->f;
}
}   // namespace f4m_142293600

// @f4 0x142293610
namespace f4m_142293610 {
struct Obj_142293610
{
    char pad[48];
    void* f;
    void* FUN_142293610();
};

void* Obj_142293610::FUN_142293610()
{
    return f;
}
}   // namespace f4m_142293610

// @f4 0x142293620
namespace f4m_142293620 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x10];
    Object2* m10; // +0x10
};

struct Object2
{
    uint8_t pad0[0x30];
    void* m30; // +0x30
};


void* FUN_142293620(Object* apArg1)
{
    return apArg1->m10->m30;
}
}   // namespace f4m_142293620

// @f4 0x142293630
namespace f4m_142293630 {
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
    uint8_t pad0[0x10];
    Object3* m10; // +0x10
};

struct Object3
{
    uint8_t pad0[0x30];
    void* m30; // +0x30
};


void* FUN_142293630(Object* apArg1)
{
    return apArg1->me0->m10->m30;
}
}   // namespace f4m_142293630

// @f4 0x142293640
namespace f4m_142293640 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x10];
    Object2* m10; // +0x10
};

struct Object2
{
    uint8_t pad0[0x38];
    void* m38; // +0x38
};


void* FUN_142293640(Object* apArg1)
{
    return apArg1->m10->m38;
}
}   // namespace f4m_142293640

// @f4 0x142293650
namespace f4m_142293650 {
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
    uint8_t pad0[0x10];
    Object3* m10; // +0x10
};

struct Object3
{
    uint8_t pad0[0x38];
    void* m38; // +0x38
};


void* FUN_142293650(Object* apArg1)
{
    return apArg1->me0->m10->m38;
}
}   // namespace f4m_142293650

// @f4 0x142293660
namespace f4m_142293660 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0xe0];
    Object2* me0; // +0xe0
};

struct Object2
{
    uint8_t pad0[0xd8];
    void* md8; // +0xd8
};


void* FUN_142293660(Object* apArg1)
{
    return apArg1->me0->md8;
}
}   // namespace f4m_142293660

// @f4 0x142293670
namespace f4m_142293670 {
namespace Scaleform
{
    typedef size_t UPInt;

    namespace Alg
    {
        template<class T>
        inline const T PMax(const T a, const T b)
        {
            return (b < a) ? a : b;
        }
    }

    template<class C>
    class Ptr
    {
    public:
        C* operator->() const { return pObject; }
        C* GetPtr() const { return pObject; }

        C* pObject;
    };

    class RefCountImplCore
    {
    public:
        virtual ~RefCountImplCore();

        volatile int RefCount;
    };

    namespace Render { namespace Text
    {
        class DocView;

        class EditorKitBase : public RefCountImplCore
        {
        public:
            UPInt GetEndSelection() const;

            Ptr<DocView> pDocView;
        };

        class DocView : public RefCountImplCore
        {
        public:
            bool HasEditorKit() const { return pEditorKit.GetPtr() != 0; }
            EditorKitBase* GetEditorKit() const { return pEditorKit.GetPtr(); }
            UPInt GetEndSelection() const { return Alg::PMax(BeginSelection, EndSelection); }

        uint64_t unk10;
        uint64_t unk18;
        uint64_t unk20;
        uint64_t unk28;
        uint64_t unk30;
            UPInt BeginSelection;
            UPInt EndSelection;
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
            Ptr<EditorKitBase> pEditorKit;
        };

        inline UPInt EditorKitBase::GetEndSelection() const
        {
            return pDocView->GetEndSelection();
        }
    } }

    namespace GFx
    {
        class TextFieldDef;

        class InteractiveObject
        {
        public:
            virtual ~InteractiveObject();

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
        };

        class TextField : public InteractiveObject
        {
        public:
            UPInt GetEndIndex() const;

            Ptr<TextFieldDef>          pDef;
            Ptr<Render::Text::DocView> pDocument;
        };

        // src: PC_PDB_2019 0x142293670
        UPInt TextField::GetEndIndex() const
        {
            if (pDocument->HasEditorKit())
                return pDocument->GetEditorKit()->GetEndSelection();
            return 0;
        }
    }
}
}   // namespace f4m_142293670

// @f4 0x1422936a0
namespace f4m_1422936a0 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

struct DocView
{
    uint8_t unknown000[0x38];
    uint64_t unknown038;
    uint64_t unknown040;
};

uint64_t FUN_1422936a0(const DocView* object)
{
    uint64_t selection = object->unknown040;
    if (selection < object->unknown038)
        selection = object->unknown038;
    return selection;
}
}   // namespace f4m_1422936a0

// @f4 0x1422936b0
namespace f4m_1422936b0 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace Scaleform {
namespace Render {
namespace Text {
struct DocView
{
    uint8_t unknown000[0x38];
    uint64_t unknown038;
    uint64_t unknown040;
};
}
}
}

namespace Scaleform {
namespace GFx {
namespace Text {

struct EditorKit
{
    uint8_t unknown000[0x10];
    Scaleform::Render::Text::DocView* pDocView;
    uint8_t unknown018[0x20];
    uint64_t CursorPos;
};

}
}
}

uint64_t FUN_1422936b0(const Scaleform::GFx::Text::EditorKit* object)
{
    Scaleform::Render::Text::DocView* view = object->pDocView;
    uint64_t end = view->unknown040;
    uint64_t start = view->unknown038;
    return end < start ? start : end;
}
}   // namespace f4m_1422936b0

// @f4 0x142293cd0
namespace f4m_142293cd0 {
struct Manager_142290290;

struct Object_142293cd0
{
    void* unk00;
    void* unk08;
    void* unk10;
    long refCount;      
};

struct Global_142293cd0
{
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
    virtual void unk60(void* block);
};

struct Holder_142293cd0
{
    char pad_unk00[0xe0];
    void* unkE0;        
};

extern Manager_142290290* DAT_146577eb0;

void* FUN_142204680(void* self);
void* FUN_142289940(void* ptr, void* out);
void* FUN_1421ac390(void* self, void* data, uint64_t size);

void* FUN_142293cd0(Holder_142293cd0* self, void** out)
{
    void* base = FUN_142204680(self);

    uint64_t token;
    void* entry = FUN_142289940(self->unkE0, &token);

    uint8_t* raw = (uint8_t*)((*(uint64_t*)entry & 0xfffffffffffffffc) + 0xc);
    Object_142293cd0* result = (Object_142293cd0*)FUN_1421ac390(base, raw, *(uint64_t*)(raw - 0xc) & 0x7fffffffffffffff);

    *out = result;
    ++result->refCount;

    uint8_t* ref = (uint8_t*)(token & 0xfffffffffffffffc);
    if (_InterlockedDecrement((long*)(ref + 8)) == 0)
    {
        (*reinterpret_cast<Global_142293cd0**>(&DAT_146577eb0))->unk60(ref);
    }

    return (void*)out;
}
}   // namespace f4m_142293cd0
