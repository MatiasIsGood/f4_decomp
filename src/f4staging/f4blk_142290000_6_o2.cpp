// src/f4staging/f4blk_142290000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142296280
namespace f4m_142296280 {
// src: PC_PDB_2019 0x142296280 (function name, parameter names)
// src: PDB 1.10.155 (class, struct, member and layout of the stand-in types; the gaps and virtual slots are named by offset)
namespace Scaleform
{
    // src: PDB 1.10.155 (class, member States)
    class KeyModifiers
    {
    public:
        enum
        {
            Initialized_Bit = 0x80
        };

        KeyModifiers() : States(0) {}
        KeyModifiers(unsigned char st) : States((unsigned char)(st | Initialized_Bit)) {}

        unsigned char States;
    };

    namespace GFx
    {
        // src: PDB 1.10.155 (flag helper of the library)
        template <unsigned bitPos>
        inline bool G_IsFlagSet(unsigned long value)
        {
            return ((value >> bitPos) & 1) != 0;
        }

        // src: PDB 1.10.155 (class, members Id, KeyCode, KeyboardIndex, KeysState)
        class EventId
        {
        public:
            enum IdCode
            {
                Event_KeyDown = 0x000040,
                Event_KeyUp = 0x000080
            };

            unsigned long Id;
            unsigned char unknown004[4];
            unsigned long KeyCode;
            unsigned char unknown00c[4];
            unsigned char RollOverCnt;
            char KeyboardIndex;
            KeyModifiers KeysState;
        };

        class InteractiveObject;

        // src: PDB 1.10.155 (class, member IsFocused)
        class FocusGroupDescr
        {
        public:
            bool IsFocused(const InteractiveObject* ch) const;

            unsigned char unknown000[0x60];
        };

        // src: PDB 1.10.155 (class, members FocusGroups, FocusGroupIndexes)
        class MovieImpl
        {
        public:
            unsigned GetFocusGroupIndex(unsigned controllerIdx) const { return FocusGroupIndexes[controllerIdx]; }

            const FocusGroupDescr& GetFocusGroup(unsigned controllerIdx) const
            {
                return FocusGroups[FocusGroupIndexes[controllerIdx]];
            }

            bool IsFocused(const InteractiveObject* ch, unsigned controllerIdx) const
            {
                return GetFocusGroup(controllerIdx).IsFocused(ch);
            }

            unsigned char unknown000[0x2950];
            FocusGroupDescr FocusGroups[16];
            unsigned char unknown2f50[4];
            unsigned char FocusGroupIndexes[1];
        };

        // src: PDB 1.10.155 (class, member pMovieImpl)
        class ASMovieRootBase
        {
        public:
            unsigned char unknown000[0x10];
            MovieImpl* pMovieImpl;
        };

        // src: PDB 1.10.155 (class, the script object of a text field; OnKeyEvent is its 19th virtual, earlier slots are the object's own)
        class AvmTextFieldBase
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
            virtual bool OnKeyEvent(const EventId& id, int* pkeyMask);
        };

        // src: PDB 1.10.155 (class, the script object interface; ToAvmTextFieldBase is its fifth virtual)
        class AvmDisplayObjBase
        {
        public:
            virtual void unknown000();
            virtual void unknown008();
            virtual void unknown010();
            virtual void unknown018();
            virtual AvmTextFieldBase* ToAvmTextFieldBase();
        };

        // src: PDB 1.10.155 (class, base members of the display object)
        class DisplayObjectBase
        {
        public:
            MovieImpl* GetMovieImpl() const { return pASRoot->pMovieImpl; }
            bool HasAvmObject() const { return AvmObjOffset != 0; }
            AvmDisplayObjBase* GetAvmObjImpl()
            {
                return reinterpret_cast<AvmDisplayObjBase*>(reinterpret_cast<unsigned*>(this) + AvmObjOffset);
            }

            virtual void unknown000();

            unsigned char unknown008[0x18];
            ASMovieRootBase* pASRoot;
            unsigned char unknown028[0x6d - 0x28];
            unsigned char AvmObjOffset;
        };

        // src: PDB 1.10.155 (class, base of the text field; key mask of the interactive object)
        class InteractiveObject : public DisplayObjectBase
        {
        public:
            enum
            {
                KeyMask_FocusedItemHandledMask = 0xFFFF
            };

            unsigned char unknown070[0xd8 - 0x70];
        };

        // src: PDB 1.10.155 (class, member Flags)
        class TextFieldDef
        {
        public:
            enum
            {
                Flags_WasStaticBit = 12
            };

            bool WasStatic() const { return G_IsFlagSet<Flags_WasStaticBit>(Flags); }

            unsigned char unknown000[0x80];
            unsigned short Flags;
        };

        namespace Text
        {
            // src: PDB 1.10.155 (class, members Flags, OnKeyDown, OnKeyUp)
            class EditorKit
            {
            public:
                enum
                {
                    Flags_OverwriteMode = 0x80
                };

                bool OnKeyDown(int keyCode, const KeyModifiers& mods);
                bool OnKeyUp(int keyCode, const KeyModifiers& mods);
                bool IsOverwriteMode() const { return (Flags & Flags_OverwriteMode) != 0; }

                unsigned char unknown000[0xa0];
                unsigned short Flags;
            };

            // src: PDB 1.10.155 (class, member pEditorKit)
            class DocView
            {
            public:
                bool HasEditorKit() const { return pEditorKit != 0; }

                unsigned char unknown000[0xd8];
                EditorKit* pEditorKit;
            };
        }

        // src: PDB 1.10.155 (class, base InteractiveObject, members pDef, pDocument)
        class TextField : public InteractiveObject
        {
        public:
            enum
            {
                Key_Insert = 0x2d
            };

            virtual bool OnKeyEvent(const EventId& id, int* pkeyMask);
            bool IsReadOnly() const;
            bool IsSelectable() const;
            void SetOverwriteMode(bool overwMode);

            bool IsOverwriteMode() const
            {
                if (pDocument->HasEditorKit())
                    return pDocument->pEditorKit->IsOverwriteMode();
                return false;
            }

            AvmTextFieldBase* GetAvmTextField() { return GetAvmObjImpl()->ToAvmTextFieldBase(); }
            Text::EditorKit* GetEditorKit() const { return pDocument->pEditorKit; }

            TextFieldDef* pDef;
            Text::DocView* pDocument;
        };

        bool TextField::OnKeyEvent(const EventId& id, int* pkeyMask)
        {
            if (pDef->WasStatic())
                return false;

            MovieImpl* proot = GetMovieImpl();
            unsigned focusGroup = proot->GetFocusGroupIndex(id.KeyboardIndex);
            if (!((*pkeyMask) & ((1 << focusGroup) & InteractiveObject::KeyMask_FocusedItemHandledMask)))
            {
                if (proot && proot->IsFocused(this, id.KeyboardIndex))
                {
                    if (HasAvmObject())
                        GetAvmTextField()->OnKeyEvent(id, pkeyMask);
                    if (pDocument->HasEditorKit() && (!IsReadOnly() || IsSelectable()))
                    {
                        if (id.Id == EventId::Event_KeyDown)
                        {
                            GetEditorKit()->OnKeyDown((int)id.KeyCode, id.KeysState.States);

                            if (id.KeyCode == Key_Insert)
                            {
                                SetOverwriteMode(!IsOverwriteMode());
                            }
                        }
                        else if (id.Id == EventId::Event_KeyUp)
                        {
                            GetEditorKit()->OnKeyUp((int)id.KeyCode, id.KeysState.States);
                        }
                    }
                    (*pkeyMask) |= ((1 << focusGroup) & InteractiveObject::KeyMask_FocusedItemHandledMask);
                    return true;
                }
            }
            return false;
        }
    }
}
}   // namespace f4m_142296280

// @f4 0x142296450
namespace f4m_142296450 {
// Constant affirmative answer for the interior-cell world location query.
bool FUN_142296450()
{
    return true;
}
}   // namespace f4m_142296450

// @f4 0x142296460
namespace f4m_142296460 {
struct EventId;

struct TextFieldDef
{
    uint8_t pad00[0x80];
    uint16_t flags;
};

struct AvmInteractiveObjBase
{
    virtual ~AvmInteractiveObjBase();
    virtual void vf08(); virtual void vf10(); virtual void vf18();
    virtual void vf20(); virtual void vf28(); virtual void vf30(); virtual void vf38();
    virtual void vf40(); virtual void vf48(); virtual void vf50(); virtual void vf58();
    virtual void vf60(); virtual void vf68(); virtual void vf70(); virtual void vf78();
    virtual void vf80(); virtual void vf88(); virtual void vf90(); virtual void vf98();
    virtual void vfA0(); virtual void vfA8(); virtual void vfB0(); virtual void vfB8();
    virtual void vfC0(); virtual void vfC8();
    virtual bool OnMouseEvent(const EventId& event);
};

struct AvmDisplayObjBase
{
    virtual ~AvmDisplayObjBase();
    virtual void vf08();
    virtual void vf10();
    virtual void vf18();
    virtual AvmInteractiveObjBase* ToAvmInteractiveObjBase();
};

namespace Scaleform {
namespace GFx {

struct TextField
{
    virtual ~TextField();
    virtual void vf008(); virtual void vf010(); virtual void vf018();
    virtual void vf020(); virtual void vf028(); virtual void vf030(); virtual void vf038();
    virtual void vf040(); virtual void vf048(); virtual void vf050(); virtual void vf058();
    virtual void vf060(); virtual void vf068(); virtual void vf070(); virtual void vf078();
    virtual void vf080(); virtual void vf088(); virtual void vf090(); virtual void vf098();
    virtual void vf0a0(); virtual void vf0a8(); virtual void vf0b0(); virtual void vf0b8();
    virtual void vf0c0(); virtual void vf0c8(); virtual void vf0d0(); virtual void vf0d8();
    virtual void vf0e0(); virtual void vf0e8(); virtual void vf0f0(); virtual void vf0f8();
    virtual void vf100(); virtual void vf108(); virtual void vf110(); virtual void vf118();
    virtual void vf120(); virtual void vf128(); virtual void vf130(); virtual void vf138();
    virtual void vf140(); virtual void vf148(); virtual void vf150(); virtual void vf158();
    virtual void vf160(); virtual void vf168(); virtual void vf170(); virtual void vf178();
    virtual void vf180(); virtual void vf188(); virtual void vf190(); virtual void vf198();
    virtual void vf1a0(); virtual void vf1a8(); virtual void vf1b0(); virtual void vf1b8();
    virtual void vf1c0(); virtual void vf1c8(); virtual void vf1d0(); virtual void vf1d8();
    virtual void vf1e0(); virtual void vf1e8(); virtual void vf1f0(); virtual void vf1f8();
    virtual void vf200(); virtual void vf208(); virtual void vf210(); virtual void vf218();
    virtual void vf220(); virtual void vf228(); virtual void vf230(); virtual void vf238();
    virtual void vf240(); virtual void vf248(); virtual void vf250(); virtual void vf258();
    virtual void vf260(); virtual void vf268(); virtual void vf270(); virtual void vf278();
    virtual void vf280(); virtual void vf288(); virtual void vf290(); virtual void vf298();
    virtual void vf2a0(); virtual void vf2a8(); virtual void vf2b0(); virtual void vf2b8();
    virtual void vf2c0(); virtual void vf2c8(); virtual void vf2d0(); virtual void vf2d8();
    virtual void vf2e0(); virtual void vf2e8(); virtual void vf2f0(); virtual void vf2f8();
    virtual void vf300(); virtual void vf308(); virtual void vf310();
    virtual void NotifyChanged();

    uint8_t pad08[0x65];
    uint8_t avmObjOffset;
    uint8_t pad6E[0x6A];
    TextFieldDef* pDef;

    // src: PC_PDB_2019 0x142296460
    bool OnMouseEvent(const EventId& event);
};

bool TextField::OnMouseEvent(const EventId& event)
{
    if ((static_cast<uint8_t>(pDef->flags >> 12) & 1) != 0)
    {
        return false;
    }

    NotifyChanged();

    if (avmObjOffset != 0)
    {
        AvmDisplayObjBase* avm = reinterpret_cast<AvmDisplayObjBase*>(
            reinterpret_cast<uint32_t*>(this) + avmObjOffset);
        return avm->ToAvmInteractiveObjBase()->OnMouseEvent(event);
    }
    return false;
}

} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_142296460

// @f4 0x1422964d0
namespace f4m_1422964d0 {
struct Outer_142297c60;

struct Object_1422964d0
{
    char unk00[0xE0];
    void* buffer;
    uint32_t unkE8;
    char unkEC[0x10];
    uint32_t flags;
};

uint32_t FUN_14228a800(void* buffer);
uint32_t FUN_142289fa0(void* buffer);
void FUN_14228dcf0(void* buffer, uint32_t count);
void* FUN_1421e6400(Outer_142297c60*);
void* FUN_1423f2a90(void*);

bool FUN_1422964d0(Object_1422964d0* object, uint32_t amount)
{
    if (((uint8_t)(object->flags >> 7) & 1) != 0)
    {
        uint32_t available = FUN_14228a800(object->buffer);
        uint32_t remaining = available - amount;
        if ((int32_t)remaining < 0)
            remaining = 0;

        uint32_t capacity = FUN_142289fa0(object->buffer);
        if ((int32_t)remaining > (int32_t)capacity)
            remaining = FUN_142289fa0(object->buffer);

        FUN_14228dcf0(object->buffer, remaining);
        FUN_1423f2a90(FUN_1421e6400((Outer_142297c60*)object));
        return true;
    }
    return false;
}
}   // namespace f4m_1422964d0

// @f4 0x142296570
namespace f4m_142296570 {
struct Result_142296570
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
};

struct Object_142296570
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual Result_142296570* unk20();
};

void FUN_142296570(uint8_t* base)
{
    uint8_t count = base[-0xc3];
    if (count == 0)
        return;

    uint8_t* objAddr = (uint8_t*)((uint32_t*)base + count);
    objAddr += -0x130;
    Object_142296570* obj = (Object_142296570*)objAddr;
    Result_142296570* result = obj->unk20();
    result->unke0();
}
}   // namespace f4m_142296570

// @f4 0x1422965b0
namespace f4m_1422965b0 {
// src: PC_PDB_2019 0x1422965b0
namespace Scaleform {
namespace Render {
template <class T> class Point { public: T x, y; };
template <class T> class Rect
{
public:
    T x1, y1, x2, y2;
    bool Contains(const Point<T>& pt) const
    {
        return (pt.x <= x2) && (pt.x >= x1) && (pt.y <= y2) && (pt.y >= y1);
    }
};
namespace Text {
class DocView
{
public:
    const Rect<float>& GetViewRect();
};
}
}
namespace GFx {

class TextField
{
public:
    struct VTable
    {
        void* slots[59];
        bool (*Slot59)(const TextField* self); // vtable +0x1d8
    };
    VTable* vtbl;
    char pad08[0xb0];
    unsigned int Flags; // +0xb8
    char padbc[0x24];
    Render::Text::DocView* pDocument; // +0xe0

    bool IsFlag11() const { return (Flags >> 11) & 1; }
    bool PointTestLocal(const Render::Point<float>& pt, unsigned char hitTestMask) const;
};

bool TextField::PointTestLocal(const Render::Point<float>& pt, unsigned char hitTestMask) const
{
    if (IsFlag11())
        return false;
    if ((hitTestMask & 2) && !vtbl->Slot59(this))
        return false;
    return pDocument->GetViewRect().Contains(pt);
}

}
}
}   // namespace f4m_1422965b0
