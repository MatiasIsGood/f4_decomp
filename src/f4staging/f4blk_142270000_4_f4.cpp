// src/f4staging/f4blk_142270000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142274690
namespace f4m_142274690 {
// src: PC_PDB_2019 0x142274690 (function name, class names)
// src: PDB 1.10.155 (member and parameter names, layouts, enum values, virtual slots, helpers)
namespace Scaleform
{
    // src: PDB 1.10.155 (slot 0, member)
    class RefCountNTSImplCore
    {
    public:
        virtual ~RefCountNTSImplCore();

        mutable int RefCount;
    };

    // src: PDB 1.10.155 (AddRef, Release)
    class RefCountNTSImpl : public RefCountNTSImplCore
    {
    public:
        void AddRef() const { RefCount++; }
        void Release() const;
    };

    // src: PDB 1.10.155 (member, constructor from a pointer, destructor)
    template <class T>
    class Ptr
    {
    public:
        Ptr(T* p)
        {
            if (p)
            {
                p->AddRef();
            }
            pObject = p;
        }
        ~Ptr()
        {
            if (pObject)
            {
                pObject->Release();
            }
        }

        T* pObject;
    };

    // src: PDB 1.10.155 (member, constructor)
    class KeyModifiers
    {
    public:
        KeyModifiers() : States(0) {}

        unsigned char States;
    };

    namespace GFx
    {
        // src: PDB 1.10.155 (members, constructor, ConvertKeyCodeToAscii, enum values)
        class EventId
        {
        public:
            enum IdCode
            {
                Event_KeyDown = 0x40,
                Event_Press = 0x400,
                Event_Release = 0x800,
                Event_KeyPress = 0x20000
            };

            EventId(unsigned long kind, unsigned long code, unsigned char character, unsigned long wide = 0,
                    unsigned char keyboard = 0)
                : Id(kind), WcharCode(wide), KeyCode(code), AsciiCode(character), RollOverCnt(0), MouseWheelDelta(0)
            {
                KeyboardIndex = static_cast<char>(keyboard);
            }

            unsigned char ConvertKeyCodeToAscii() const;

            unsigned long Id;
            unsigned long WcharCode;
            unsigned long KeyCode;
            union { unsigned char AsciiCode; uint8_t unknown00c[0x4]; };
            unsigned char RollOverCnt;
            union { char KeyboardIndex; uint8_t unknown011[0x1]; };
            KeyModifiers KeysState;
            char MouseWheelDelta;
        };

        class InteractiveObject;

        // src: PDB 1.10.155 (members, slot 24, IsKeyboardFocused, IsAlwaysEnableKeyboardPress)
        class MovieImpl
        {
        public:
            virtual ~MovieImpl();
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
            virtual float Advance(float delta, unsigned int catchUp, bool capture);
            bool IsKeyboardFocused(const InteractiveObject* object, unsigned int controller) const;

            // a three-way flag: 0 unset, 1 true, 3 false
            bool IsAlwaysEnableKeyboardPress() const
            {
                unsigned long state = (Flags >> 26) & 3;
                return ((state == 3) ? -1 : static_cast<int>(state)) == 1;
            }

            uint8_t unknownData008[0x2f78];
            unsigned long Flags;
        };

        // src: PDB 1.10.155 (members, GetMovieImpl)
        class ASMovieRootBase
        {
        public:
            MovieImpl* GetMovieImpl() const { return pMovieImpl; }

            uint8_t unknown000[0x10];
            MovieImpl* pMovieImpl;
        };

        // src: PDB 1.10.155 (slot 24)
        class AvmButtonBase
        {
        public:
            virtual ~AvmButtonBase();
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
            virtual bool OnButtonKeyEvent(const EventId& id, int* keyMask) = 0;
        };

        // src: PDB 1.10.155 (slot 3)
        class AvmDisplayObjBase
        {
        public:
            virtual ~AvmDisplayObjBase();
            virtual void unknown008();
            virtual void unknown010();
            virtual AvmButtonBase* ToAvmButttonBase() = 0;
        };

        // src: PDB 1.10.155 (members, HasAvmObject, GetAvmObjImpl, GetMovieImpl)
        class DisplayObjectBase : public RefCountNTSImpl
        {
        public:
            bool HasAvmObject() const { return AvmObjOffset != 0; }
            AvmDisplayObjBase* GetAvmObjImpl()
            {
                // the script object sits AvmObjOffset dwords after this one
                return reinterpret_cast<AvmDisplayObjBase*>(reinterpret_cast<unsigned int*>(this) + AvmObjOffset);
            }
            MovieImpl* GetMovieImpl() const { return pASRoot->GetMovieImpl(); }

            uint8_t unknown010[0x10];
            ASMovieRootBase* pASRoot;
            uint8_t unknown028[0x45];
            unsigned char AvmObjOffset;
        };

        // src: PDB 1.10.155 (slot 88)
        class InteractiveObject : public DisplayObjectBase
        {
        public:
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
            virtual void unknown130();
            virtual void unknown138();
            virtual void unknown140();
            virtual void unknown148();
            virtual void unknown150();
            virtual void unknown158();
            virtual void unknown160();
            virtual void unknown168();
            virtual void unknown170();
            virtual void unknown178();
            virtual void unknown180();
            virtual void unknown188();
            virtual void unknown190();
            virtual void unknown198();
            virtual void unknown1a0();
            virtual void unknown1a8();
            virtual void unknown1b0();
            virtual void unknown1b8();
            virtual void unknown1c0();
            virtual void unknown1c8();
            virtual void unknown1d0();
            virtual void unknown1d8();
            virtual void unknown1e0();
            virtual void unknown1e8();
            virtual void unknown1f0();
            virtual void unknown1f8();
            virtual void unknown200();
            virtual void unknown208();
            virtual void unknown210();
            virtual void unknown218();
            virtual void unknown220();
            virtual void unknown228();
            virtual void unknown230();
            virtual void unknown238();
            virtual void unknown240();
            virtual void unknown248();
            virtual void unknown250();
            virtual void unknown258();
            virtual void unknown260();
            virtual void unknown268();
            virtual void unknown270();
            virtual void unknown278();
            virtual void unknown280();
            virtual void unknown288();
            virtual void unknown290();
            virtual void unknown298();
            virtual void unknown2a0();
            virtual void unknown2a8();
            virtual void unknown2b0();
            virtual void unknown2b8();
            virtual bool IsFocusRectEnabled() const;
        };

        // src: PDB 1.10.155 (slots 96 and 100, GetAvmButton)
        class Button : public InteractiveObject
        {
        public:
            virtual void unknown2c8();
            virtual void unknown2d0();
            virtual void unknown2d8();
            virtual void unknown2e0();
            virtual void unknown2e8();
            virtual void unknown2f0();
            virtual void unknown2f8();
            virtual bool OnKeyEvent(const EventId& id, int* pkeyMask);
            virtual void unknown308();
            virtual void unknown310();
            virtual void unknown318();
            virtual bool OnMouseEvent(const EventId& id);
            AvmButtonBase* GetAvmButton() { return GetAvmObjImpl()->ToAvmButttonBase(); }
        };

        bool Button::OnKeyEvent(const EventId& id, int* pkeyMask)
        {
            if (HasAvmObject())
                GetAvmButton()->OnButtonKeyEvent(id, pkeyMask);

            if (id.Id == EventId::Event_KeyDown)
            {
                // a key down also counts as a key press (mask bit 0x10000), once
                if (!(*pkeyMask & 0x10000))
                {
                    unsigned char typed = id.AsciiCode;
                    if (!id.AsciiCode)
                    {
                        if (id.WcharCode >= 32 && id.WcharCode < 128)
                            typed = static_cast<unsigned char>(id.WcharCode);
                        else if (id.KeyCode >= 32)
                            typed = id.ConvertKeyCodeToAscii();   // a guess from the key code
                    }
                    if (OnMouseEvent(EventId(EventId::Event_KeyPress, id.KeyCode, typed)))
                    {
                        *pkeyMask |= 0x10000;
                    }
                }

                MovieImpl* root = GetMovieImpl();
                if (root->IsKeyboardFocused(this, id.KeyboardIndex) && (id.KeyCode == 13 || id.KeyCode == 32))
                {
                    if (IsFocusRectEnabled() || root->IsAlwaysEnableKeyboardPress())
                    {
                        // Return or Space on the focused button: a press, then a release
                        OnMouseEvent(EventId(EventId::Event_Press, 13, 0, 0, id.KeyboardIndex));

                        Ptr<InteractiveObject> holder = this;
                        root->Advance(0, 0, true);   // let the press finish first

                        OnMouseEvent(EventId(EventId::Event_Release, 13, 0, 0, id.KeyboardIndex));
                    }
                }
            }
            return true;
        }
    }
}
}   // namespace f4m_142274690
