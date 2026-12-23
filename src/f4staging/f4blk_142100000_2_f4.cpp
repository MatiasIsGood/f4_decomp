// src/f4staging/f4blk_142100000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142102110
namespace f4m_142102110 {
// src: PC_PDB_2019 0x142102110 (function name)
// src: PDB 1.10.155 (class, struct, member and layout of the stand-in types; the gaps and virtual slots are named by offset)
namespace Scaleform
{
    // src: PDB 1.10.155 (class, the key modifier bits)
    class KeyModifiers
    {
    public:
        enum
        {
            Key_CapsToggled = 0x08,
            Key_NumToggled = 0x10,
            Key_ScrollToggled = 0x20,
            Key_ExtendedKey = 0x40,
            Initialized_Bit = 0x80,
            Initialized_Mask = 0xFF
        };

        KeyModifiers() : States(0) {}
        KeyModifiers(unsigned char st) : States((unsigned char)(st | Initialized_Bit)) {}

        bool IsCapsToggled() const { return (States & Key_CapsToggled) != 0; }
        bool IsNumToggled() const { return (States & Key_NumToggled) != 0; }
        bool IsScrollToggled() const { return (States & Key_ScrollToggled) != 0; }
        bool IsExtendedKey() const { return (States & Key_ExtendedKey) != 0; }
        bool IsInitialized() const { return (States & Initialized_Mask) != 0; }

        unsigned char States;
    };

    // src: PDB 1.10.155 (struct, the key codes the handler names)
    struct Key
    {
        enum Code
        {
            Shift = 16,
            Control = 17,
            Alt = 18,
            CapsLock = 20,
            NumLock = 144,
            ScrollLock = 145,
            LeftShift = 160,
            RightShift = 161,
            LeftControl = 162,
            RightControl = 163,
            LeftAlt = 164,
            RightAlt = 165
        };
    };

    class String;

    // src: PDB 1.10.155 (class, the base of the reference counted states)
    class RefCountVImpl
    {
    public:
        virtual ~RefCountVImpl();
        void Release();

        unsigned char unknown008[0x10];
    };

    namespace Render
    {
        // src: PDB 1.10.155 (class template, the 2D point)
        template <class T>
        class Point
        {
        public:
            Point() {}
            Point(T x2, T y2) { SetPoint(x2, y2); }

            void SetPoint(T x2, T y2)
            {
                x = x2;
                y = y2;
            }

            T x;
            T y;
        };

        // src: PDB 1.10.155 (class template, the 2x4 matrix: copy, SetInverse, Invert, Transform, TransformByInverse)
        template <class T>
        class Matrix2x4
        {
        public:
            Matrix2x4() {}

            Matrix2x4(const Matrix2x4& m) { SetMatrix(m); }

            void SetMatrix(const Matrix2x4& m)
            {
                M[0][0] = m.M[0][0];
                M[0][1] = m.M[0][1];
                M[0][2] = m.M[0][2];
                M[0][3] = m.M[0][3];
                M[1][0] = m.M[1][0];
                M[1][1] = m.M[1][1];
                M[1][2] = m.M[1][2];
                M[1][3] = m.M[1][3];
            }

            void SetIdentity()
            {
                M[0][0] = 1.0f;
                M[0][1] = 0.0f;
                M[0][2] = 0.0f;
                M[0][3] = 0.0f;
                M[1][0] = 0.0f;
                M[1][1] = 1.0f;
                M[1][2] = 0.0f;
                M[1][3] = 0.0f;
            }

            void SetInverse(const Matrix2x4& m)
            {
                T det = m.M[0][0] * m.M[1][1] - m.M[0][1] * m.M[1][0];
                if (det == 0.0f)
                {
                    SetIdentity();
                    M[0][3] = -m.M[0][3];
                    M[1][3] = -m.M[1][3];
                }
                else
                {
                    T invDet = 1.0f / det;
                    M[0][0] = m.M[1][1] * invDet;
                    M[1][1] = m.M[0][0] * invDet;
                    M[0][1] = -m.M[0][1] * invDet;
                    M[1][0] = -m.M[1][0] * invDet;

                    M[0][3] = -(M[0][0] * m.M[0][3] + M[0][1] * m.M[1][3]);
                    M[1][3] = -(M[1][0] * m.M[0][3] + M[1][1] * m.M[1][3]);
                }
            }

            Matrix2x4& Invert()
            {
                SetInverse(Matrix2x4<T>(*this));
                return *this;
            }

            void Transform(Point<T>* result, const Point<T>& p) const
            {
                result->x = M[0][0] * p.x + M[0][1] * p.y + M[0][3];
                result->y = M[1][0] * p.x + M[1][1] * p.y + M[1][3];
            }

            void TransformByInverse(Point<T>* result, const Point<T>& p) const;

            T M[2][4];
        };

        template <class T>
        void Matrix2x4<T>::TransformByInverse(Point<T>* result, const Point<T>& p) const
        {
            Matrix2x4<T>(*this).Invert().Transform(result, p);
        }
    }

    namespace GFx
    {
        // src: PDB 1.10.155 (flag test and set helpers of the library)
        template <unsigned flagBit, class T>
        inline bool G_IsFlagSet(T flags)
        {
            return (flags & flagBit) != 0;
        }

        template <unsigned flagBit, class T>
        inline void G_SetFlag(T& flags, bool state)
        {
            if (state)
                flags |= flagBit;
            else
                flags &= ~flagBit;
        }

        // src: PDB 1.10.155 (class, the event base: Type and Modifiers)
        class Event
        {
        public:
            enum EventType
            {
                Unknown = 0,
                MouseMove = 1,
                MouseDown = 2,
                MouseUp = 3,
                MouseWheel = 4,
                KeyDown = 5,
                KeyUp = 6,
                SetFocus = 8,
                KillFocus = 9,
                GamePadAnalog = 18,
                Accelerometer = 26,
                Geolocation = 27,
                Status = 28,
                Char = 29,
                IME = 30
            };

            EventType Type;
            KeyModifiers Modifiers;
        };

        // src: PDB 1.10.155 (class, the mouse event)
        class MouseEvent : public Event
        {
        public:
            float x;
            float y;
            float ScrollDelta;
            unsigned int Button;
            unsigned int MouseIndex;
        };

        // src: PDB 1.10.155 (class, the keyboard event)
        class KeyEvent : public Event
        {
        public:
            Key::Code KeyCode;
            unsigned char AsciiCode;
            unsigned int WcharCode;
            unsigned char KeyboardIndex;
        };

        // src: PDB 1.10.155 (class, the character event)
        class CharEvent : public Event
        {
        public:
            unsigned long WcharCode;
            unsigned char KeyboardIndex;
        };

        // src: PDB 1.10.155 (class, the set-focus event with the keys states)
        class SetFocusEvent : public Event
        {
        public:
            KeyModifiers KeysStates[1];
        };

        // src: PDB 1.10.155 (class, the analog gamepad event)
        class GamePadAnalogEvent : public Event
        {
        public:
            unsigned long Code;
            unsigned char ControllerIndex;
            float AnalogX;
            float AnalogY;
        };

        // src: PDB 1.10.155 (class, the accelerometer event)
        class AccelerometerEvent : public Event
        {
        public:
            int idAcc;
            double timestamp;
            double accelerationX;
            double accelerationY;
            double accelerationZ;
        };

        // src: PDB 1.10.155 (class, the geolocation event)
        class GeolocationEvent : public Event
        {
        public:
            int idGeo;
            double latitude;
            double longitude;
            double altitude;
            double hAccuracy;
            double vAccuracy;
            double speed;
            double heading;
            double timestamp;
        };

        // src: PDB 1.10.155 (class, the status event)
        class StatusEvent : public Event
        {
        public:
            String* code;
            String* level;
            String* extensionId;
            String* contextId;
        };

        // src: PDB 1.10.155 (class, the IME event)
        class IMEEvent : public Event
        {
        public:
            int IMEEvtType;
        };

        class Movie;

        // src: PDB 1.10.155 (class, the IME manager: HandleIMEEvent and SetActiveMovie)
        class IMEManagerBase : public RefCountVImpl
        {
        public:
            virtual void unknown008();
            virtual void unknown010();
            virtual void unknown018();
            virtual unsigned int HandleIMEEvent(Movie* pmovie, const IMEEvent& imeEvent);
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
            virtual void SetActiveMovie(Movie* pmovie);
        };

        // src: PDB 1.10.155 (class template, the smart pointer)
        template <class ObjT>
        class Ptr
        {
        public:
            Ptr() : pObject(0) {}
            Ptr(ObjT& robj) : pObject(&robj) {}
            ~Ptr()
            {
                if (pObject)
                    pObject->Release();
            }

            ObjT* GetPtr() const { return pObject; }
            operator ObjT*() const { return pObject; }
            ObjT* operator->() const { return pObject; }

            ObjT* pObject;
        };

        // src: PDB 1.10.155 (class, the state base: the type code at 0x10)
        class State : public RefCountVImpl
        {
        public:
            enum StateType
            {
                State_IMEManager = 27
            };

            StateType SType;
        };

        // src: PDB 1.10.155 (class, the state bag interface: GetStateAddRef is its fourth virtual; GetIMEManager)
        class StateBag
        {
        public:
            virtual StateBag* GetStateBagImpl() const;
            virtual void unknown008();
            virtual void unknown010();
            virtual State* GetStateAddRef(State::StateType state) const;

            inline Ptr<IMEManagerBase> GetIMEManager() const
            {
                return *(IMEManagerBase*)GetStateAddRef(State::State_IMEManager);
            }
        };

        // src: PDB 1.10.155 (class, the keyboard state of one keyboard: size 0x688)
        class KeyboardState
        {
        public:
            void SetKeyToggled(int keyCode, bool state);
            void SetKeyDown(int code, unsigned char ascii, KeyModifiers mods = 0, bool putInQueue = true);
            void SetKeyUp(int code, unsigned char ascii, KeyModifiers mods = 0, bool putInQueue = true);
            void ResetState();

            unsigned char unknown000[0x688];
        };

        // src: PDB 1.10.155 (class, the mouse state of one mouse: size 0x50)
        class MouseState
        {
        public:
            void ResetState();

            unsigned char unknown000[0x50];
        };

        // src: PDB 1.10.155 (class, the input events queue: size 0x1f60)
        class InputEventsQueue
        {
        public:
            enum
            {
                MouseButton_Released = 0x80
            };

            void AddMouseMove(unsigned mouseIndex, const Render::Point<float>& pos);
            void AddMouseButtonEvent(unsigned mouseIndex, const Render::Point<float>& pos, unsigned buttonsSt, unsigned flags);
            void AddMouseWheel(unsigned mouseIndex, const Render::Point<float>& pos, int delta);
            void AddKeyEvent(unsigned long code, unsigned char ascii, unsigned long wcharCode, bool isKeyDown,
                             KeyModifiers specialKeysState = 0, unsigned char keyboardIndex = 0);
            void AddGamePadAnalogEvent(unsigned long code, float analogx, float analogy, unsigned controllerIdx);
            void AddAccelerometerEvent(int idAcc, double timestamp, double accelerationX, double accelerationY, double accelerationZ);
            void AddGeolocationEvent(int idGeo, double latitude, double longitude, double altitude, double hAccuracy,
                                     double vAccuracy, double speed, double heading, double timestamp);
            void AddStatusEvent(String* code, String* level, String* extensionId, String* contextId);

            void AddMousePress(unsigned mouseIndex, const Render::Point<float>& pos, unsigned buttonsSt)
            {
                AddMouseButtonEvent(mouseIndex, pos, buttonsSt, 0);
            }

            void AddMouseRelease(unsigned mouseIndex, const Render::Point<float>& pos, unsigned buttonsSt)
            {
                AddMouseButtonEvent(mouseIndex, pos, buttonsSt, MouseButton_Released);
            }

            void AddKeyDown(unsigned long code, unsigned char ascii, KeyModifiers specialKeysState = 0,
                            unsigned char keyboardIndex = 0)
            {
                AddKeyEvent(code, ascii, 0, true, specialKeysState, keyboardIndex);
            }

            void AddKeyUp(unsigned long code, unsigned char ascii, KeyModifiers specialKeysState = 0,
                          unsigned char keyboardIndex = 0)
            {
                AddKeyEvent(code, ascii, 0, false, specialKeysState, keyboardIndex);
            }

            void AddCharTyped(unsigned long wcharCode, unsigned char keyboardIndex = 0)
            {
                AddKeyEvent(0, 0, wcharCode, true, 0, keyboardIndex);
            }

            unsigned char unknown000[0x1f60];
        };

        // src: PDB 1.10.155 (class, the script root: OnMovieFocus is its 28th virtual)
        class ASMovieRootBase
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
            virtual void OnMovieFocus(bool set);
        };

        // src: PDB 1.10.155 (class, the movie interface: the reference count slots, 41 virtuals before IsMovieFocused)
        class MovieBase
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
            virtual void unknown130();
            virtual void unknown138();
            virtual void unknown140();

            unsigned char padRefCount[8];
        };

        // src: PDB 1.10.155 (class, the movie: the state bag base at 0x10 and the script root at 0x18)
        class Movie : public MovieBase, public StateBag
        {
        public:
            ASMovieRootBase* pASMovieRoot;
        };

        // src: PDB 1.10.155 (class, members ViewportMatrix, InputEventsQueue, mMouseState, MouseCursorCount, KeyboardStates, Flags)
        class MovieImpl : public Movie
        {
        public:
            enum
            {
                Flag_MovieIsFocused = 0x40000
            };

            enum
            {
                HE_NotHandled = 0,
                HE_Handled = 1,
                HE_Completed = 3
            };

            enum
            {
                GFX_MAX_KEYBOARD_SUPPORTED = 1
            };

            virtual bool IsMovieFocused() const;
            virtual unsigned HandleEvent(const Event& event);
            void OnMovieFocus(bool set);

            KeyboardState* GetKeyboardState(unsigned keyboardIndex)
            {
                if (keyboardIndex < GFX_MAX_KEYBOARD_SUPPORTED)
                    return &KeyboardStates[keyboardIndex];
                return 0;
            }

            // src: PDB 1.10.155 (the mouse reset of the library, called by OnMovieFocus)
            void ResetMouseState()
            {
                for (unsigned i = 0; i < sizeof(mMouseState) / sizeof(mMouseState[0]); ++i)
                {
                    mMouseState[i].ResetState();
                }
            }

            // src: PDB 1.10.155 (the keyboard reset of the library, called by OnMovieFocus)
            void ResetKeyboardState()
            {
                for (unsigned i = 0; i < sizeof(KeyboardStates) / sizeof(KeyboardStates[0]); ++i)
                {
                    KeyboardStates[i].ResetState();
                }
            }

            unsigned char unknown020[0x110 - 0x20];
            Render::Matrix2x4<float> ViewportMatrix;
            unsigned char unknown130[0x268 - 0x130];
            InputEventsQueue InputEventsQueue;
            unsigned char unknown21c8[0x21d0 - 0x21c8];
            MouseState mMouseState[1];
            unsigned int MouseCursorCount;
            unsigned char unknown2224[0x2230 - 0x2224];
            KeyboardState KeyboardStates[1];
            unsigned char unknown28b8[0x2f80 - 0x28b8];
            unsigned long Flags;
        };

        // src: PC_PDB_2019 0x142104720 (function name)
        inline void MovieImpl::OnMovieFocus(bool set)
        {
            if (!set)
            {
                ResetKeyboardState();
                ResetMouseState();
            }
            G_SetFlag<Flag_MovieIsFocused>(Flags, set);
            Ptr<IMEManagerBase> pIMEManager = GetIMEManager();
            if (pIMEManager)
            {
                pIMEManager->SetActiveMovie(set ? this : 0);
            }
            pASMovieRoot->OnMovieFocus(set);
        }

        unsigned MovieImpl::HandleEvent(const Event& event)
        {
            if (!IsMovieFocused() && event.Type != Event::SetFocus)
                return HE_NotHandled;

            if (event.Type == Event::SetFocus)
            {
                const SetFocusEvent* pfocusEvent = static_cast<const SetFocusEvent*>(&event);

                for (unsigned i = 0; i < GFX_MAX_KEYBOARD_SUPPORTED; ++i)
                {
                    if (pfocusEvent->KeysStates[i].IsInitialized())
                    {
                        KeyboardState* keyboardState = GetKeyboardState(i);
                        keyboardState->SetKeyToggled(Key::NumLock, pfocusEvent->KeysStates[i].IsNumToggled());
                        keyboardState->SetKeyToggled(Key::CapsLock, pfocusEvent->KeysStates[i].IsCapsToggled());
                        keyboardState->SetKeyToggled(Key::ScrollLock, pfocusEvent->KeysStates[i].IsScrollToggled());
                    }
                }
                OnMovieFocus(true);
                return HE_Handled;
            }
            else if (event.Type == Event::KeyDown || event.Type == Event::KeyUp)
            {
                const KeyEvent* pkeyEvent = static_cast<const KeyEvent*>(&event);
                KeyboardState* keyboardState = GetKeyboardState(pkeyEvent->KeyboardIndex);
                if (keyboardState && pkeyEvent->Modifiers.IsInitialized())
                {
                    keyboardState->SetKeyToggled(Key::NumLock, pkeyEvent->Modifiers.IsNumToggled());
                    keyboardState->SetKeyToggled(Key::CapsLock, pkeyEvent->Modifiers.IsCapsToggled());
                    keyboardState->SetKeyToggled(Key::ScrollLock, pkeyEvent->Modifiers.IsScrollToggled());
                }
            }

            switch (event.Type)
            {
            case Event::MouseMove:
            {
                const MouseEvent* pmouseEvent = static_cast<const MouseEvent*>(&event);
                if (pmouseEvent->MouseIndex < MouseCursorCount)
                {
                    Render::Point<float> pt;
                    ViewportMatrix.TransformByInverse(&pt, Render::Point<float>(pmouseEvent->x, pmouseEvent->y));
                    InputEventsQueue.AddMouseMove(pmouseEvent->MouseIndex, pt);
                    return HE_Completed;
                }
                break;
            }

            case Event::MouseUp:
            {
                const MouseEvent* pmouseEvent = static_cast<const MouseEvent*>(&event);
                if (pmouseEvent->MouseIndex < MouseCursorCount)
                {
                    Render::Point<float> pt;
                    ViewportMatrix.TransformByInverse(&pt, Render::Point<float>(pmouseEvent->x, pmouseEvent->y));
                    InputEventsQueue.AddMouseRelease(pmouseEvent->MouseIndex, pt, (1 << pmouseEvent->Button));
                    return HE_Completed;
                }
                break;
            }

            case Event::MouseDown:
            {
                const MouseEvent* pmouseEvent = static_cast<const MouseEvent*>(&event);
                if (pmouseEvent->MouseIndex < MouseCursorCount)
                {
                    Render::Point<float> pt;
                    ViewportMatrix.TransformByInverse(&pt, Render::Point<float>(pmouseEvent->x, pmouseEvent->y));
                    InputEventsQueue.AddMousePress(pmouseEvent->MouseIndex, pt, (1 << pmouseEvent->Button));
                    return HE_Completed;
                }
                break;
            }

            case Event::MouseWheel:
            {
                const MouseEvent* pmouseEvent = static_cast<const MouseEvent*>(&event);
                if (pmouseEvent->MouseIndex < MouseCursorCount)
                {
                    Render::Point<float> pt;
                    ViewportMatrix.TransformByInverse(&pt, Render::Point<float>(pmouseEvent->x, pmouseEvent->y));
                    InputEventsQueue.AddMouseWheel(pmouseEvent->MouseIndex, pt, (int)pmouseEvent->ScrollDelta);
                    return HE_Completed;
                }
                break;
            }

            case Event::KeyDown:
            {
                const KeyEvent* pkeyEvent = static_cast<const KeyEvent*>(&event);
                KeyboardState* keyboardState = GetKeyboardState(pkeyEvent->KeyboardIndex);
                if (keyboardState)
                {
                    keyboardState->SetKeyDown(pkeyEvent->KeyCode, pkeyEvent->AsciiCode, pkeyEvent->Modifiers);
                    switch (pkeyEvent->KeyCode)
                    {
                    case Key::Shift:
                        if (!pkeyEvent->Modifiers.IsExtendedKey())
                            keyboardState->SetKeyDown(Key::LeftShift, 0, 0, false);
                        else
                            keyboardState->SetKeyDown(Key::RightShift, 0, 0, false);
                        break;
                    case Key::Control:
                        if (!pkeyEvent->Modifiers.IsExtendedKey())
                            keyboardState->SetKeyDown(Key::LeftControl, 0, 0, false);
                        else
                            keyboardState->SetKeyDown(Key::RightControl, 0, 0, false);
                        break;
                    case Key::Alt:
                        if (!pkeyEvent->Modifiers.IsExtendedKey())
                            keyboardState->SetKeyDown(Key::LeftAlt, 0, 0, false);
                        else
                            keyboardState->SetKeyDown(Key::RightAlt, 0, 0, false);
                        break;
                    default:;
                    }
                }
                InputEventsQueue.AddKeyDown(pkeyEvent->KeyCode, pkeyEvent->AsciiCode, pkeyEvent->Modifiers,
                                            pkeyEvent->KeyboardIndex);
                if (pkeyEvent->WcharCode == 13 || (pkeyEvent->WcharCode >= 32 && pkeyEvent->WcharCode != 127))
                {
                    InputEventsQueue.AddCharTyped(pkeyEvent->WcharCode, pkeyEvent->KeyboardIndex);
                }
                return HE_Completed;
            }

            case Event::KeyUp:
            {
                const KeyEvent* pkeyEvent = static_cast<const KeyEvent*>(&event);
                KeyboardState* keyboardState = GetKeyboardState(pkeyEvent->KeyboardIndex);
                if (keyboardState)
                {
                    keyboardState->SetKeyUp(pkeyEvent->KeyCode, pkeyEvent->AsciiCode, pkeyEvent->Modifiers);
                    switch (pkeyEvent->KeyCode)
                    {
                    case Key::Shift:
                        if (!pkeyEvent->Modifiers.IsExtendedKey())
                            keyboardState->SetKeyUp(Key::LeftShift, 0, 0, false);
                        else
                            keyboardState->SetKeyUp(Key::RightShift, 0, 0, false);
                        break;
                    case Key::Control:
                        if (!pkeyEvent->Modifiers.IsExtendedKey())
                            keyboardState->SetKeyUp(Key::LeftControl, 0, 0, false);
                        else
                            keyboardState->SetKeyUp(Key::RightControl, 0, 0, false);
                        break;
                    case Key::Alt:
                        if (!pkeyEvent->Modifiers.IsExtendedKey())
                            keyboardState->SetKeyUp(Key::LeftAlt, 0, 0, false);
                        else
                            keyboardState->SetKeyUp(Key::RightAlt, 0, 0, false);
                        break;
                    default:;
                    }
                }
                InputEventsQueue.AddKeyUp(pkeyEvent->KeyCode, pkeyEvent->AsciiCode, pkeyEvent->Modifiers,
                                          pkeyEvent->KeyboardIndex);
                return HE_Completed;
            }

            case Event::Char:
            {
                const CharEvent* pcharEvent = static_cast<const CharEvent*>(&event);
                InputEventsQueue.AddCharTyped(pcharEvent->WcharCode, pcharEvent->KeyboardIndex);
                return HE_Completed;
            }

            case Event::IME:
            {
                const IMEEvent* pimeEvent = static_cast<const IMEEvent*>(&event);
                Ptr<IMEManagerBase> pIMEManager = GetIMEManager();
                if (pIMEManager)
                {
                    return pIMEManager->HandleIMEEvent(this, *pimeEvent);
                }
            }
            break;

            case Event::KillFocus:
                OnMovieFocus(false);
                break;

            case Event::GamePadAnalog:
            {
                const GamePadAnalogEvent* pgamepadAnalogEvent = static_cast<const GamePadAnalogEvent*>(&event);
                InputEventsQueue.AddGamePadAnalogEvent(pgamepadAnalogEvent->Code, pgamepadAnalogEvent->AnalogX,
                                                       pgamepadAnalogEvent->AnalogY, pgamepadAnalogEvent->ControllerIndex);
                return HE_Completed;
            }

            case Event::Accelerometer:
            {
                const AccelerometerEvent* paccelerometerEvent = static_cast<const AccelerometerEvent*>(&event);
                InputEventsQueue.AddAccelerometerEvent(paccelerometerEvent->idAcc, paccelerometerEvent->timestamp,
                                                       paccelerometerEvent->accelerationX,
                                                       paccelerometerEvent->accelerationY,
                                                       paccelerometerEvent->accelerationZ);
                return HE_Completed;
            }

            case Event::Geolocation:
            {
                const GeolocationEvent* pgeolocationEvent = static_cast<const GeolocationEvent*>(&event);
                InputEventsQueue.AddGeolocationEvent(pgeolocationEvent->idGeo, pgeolocationEvent->latitude,
                                                     pgeolocationEvent->longitude, pgeolocationEvent->altitude,
                                                     pgeolocationEvent->hAccuracy, pgeolocationEvent->vAccuracy,
                                                     pgeolocationEvent->speed, pgeolocationEvent->heading,
                                                     pgeolocationEvent->timestamp);
                return HE_Completed;
            }

            case Event::Status:
            {
                const StatusEvent* pstatusEvent = static_cast<const StatusEvent*>(&event);
                InputEventsQueue.AddStatusEvent(pstatusEvent->code, pstatusEvent->level, pstatusEvent->extensionId,
                                                pstatusEvent->contextId);
                return HE_Completed;
            }

            default:
                break;
            }
            return HE_NotHandled;
        }
    }
}
}   // namespace f4m_142102110

// @f4 0x142102e30
namespace f4m_142102e30 {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_PlayerImpl.cpp, MovieImpl::InitFocusKeyInfo
// src: PC_PDB_2019 0x142102e30

class IMemoryHeap {
public:
    virtual void* v00(); virtual void* v01(); virtual void* v02(); virtual void* v03();
    virtual void* v04(); virtual void* v05(); virtual void* v06(); virtual void* v07();
    virtual void* v08(); virtual void* v09(); virtual void* v0a(); virtual void* v0b();
    virtual void Free(void* memory);
};
extern IMemoryHeap* DAT_146577eb0;

namespace Scaleform {

typedef unsigned char  UByte;
typedef unsigned long  UInt32;
typedef unsigned long long UPInt;

class RefCountNTSImpl {
public:
    virtual ~RefCountNTSImpl();
    mutable int RefCount;
    int  GetRefCount() const { return RefCount;  }
    void AddRef() const { RefCount++; }
    void Release() const;
};

template<class C>
class Ptr {
public:
    C* pObject;
    Ptr() : pObject(0) {}
    Ptr(C* pobj) { if (pobj) pobj->AddRef(); pObject = pobj; }
    Ptr(C& r) : pObject(&r) {}
    Ptr(const Ptr<C>& p) : pObject(p.pObject) { if (pObject) pObject->AddRef(); }
    ~Ptr() { if (pObject) pObject->Release(); }
    C* GetPtr() const { return pObject; }
    C* operator->() const { return pObject; }
    operator C*() const { return pObject; }
    const Ptr<C>& operator = (const Ptr<C>& src)
    {
        if (src.pObject) src.pObject->AddRef();
        if (pObject) pObject->Release();
        pObject = src.pObject;
        return *this;
    }
    void Clear() { if (pObject) pObject->Release(); pObject = 0; }
};

class WeakPtrProxy
{
public:
    void AddRef() { RefCount++; }
    void Release()
    {
        RefCount--;
        if (RefCount == 0)
            delete this;
    }
    bool IsAlive() const { return (pObject != 0); }
    RefCountNTSImpl* GetObject() const { return pObject; }
    static void operator delete(void* p) { DAT_146577eb0->Free(p); }
    int              RefCount;
    RefCountNTSImpl* pObject;
};

template<class C>
class WeakPtr
{
public:
    inline operator Ptr<C>() const
    {
        return Ptr<C>(GetObjectThroughProxy());
    }
private:
    inline C* GetObjectThroughProxy() const
    {
        C* pobject = 0;

        if (pProxy)
        {
            if (pProxy->IsAlive())
            {
                pobject = (C*)pProxy->GetObject();
                if (pobject->GetRefCount() == 0)
                    pobject = 0;
            }
            else
            {
                pProxy.Clear();
            }
        }
        return pobject;
    }
    mutable Ptr<WeakPtrProxy> pProxy;
};

template<class T, int SID>
class ArrayDH
{
public:
    T*     Data;
    UPInt  Size;
    UPInt  Policy;
    void*  pHeap;
    UPInt  GetSize() const { return Size; }
    const T& operator [] (UPInt index) const { return Data[index]; }
};

namespace Render {

template<class T>
class Rect
{
public:
    __declspec(align(16)) T x1;
    T y1, x2, y2;
    Rect() { }
    Rect(const Rect& r) : x1(r.x1), y1(r.y1), x2(r.x2), y2(r.y2) { }
    void SetRect(T l, T t, T r, T bb) { x1=l; y1=t; x2=r; y2=bb; }
    const Rect& operator = (const Rect& r) { SetRect(r.x1, r.y1, r.x2, r.y2); return *this; }
};

}

namespace GFx {

class InteractiveObject : public RefCountNTSImpl
{
public:
    int dummy;
};

struct FocusGroupDescr
{
    void*                                      FocusRectNode;
    ArrayDH<Ptr<InteractiveObject>, 327>       TabableArray;
    WeakPtr<InteractiveObject>                 LastFocused;
    void*                                      ModalClip;
    UInt32                                     LastFocusKeyCode;
    Render::Rect<float>                        LastFocusedRect;
    bool                                       FocusRectShown;
    UByte                                      TabableArrayStatus;
    
};

struct ProcessFocusKeyInfo
{
    FocusGroupDescr*         pFocusGroup;
    Ptr<InteractiveObject>   CurFocused;
    int                      CurFocusIdx;
    int                      pad0;
    Render::Rect<float>      Prev_aRect;
    UInt32                   PrevKeyCode;
    UInt32                   KeyCode;
    UByte                    KeyboardIndex;
    UByte                    KeysState;
    bool                     ManualFocus;
    bool                     InclFocusEnabled;
    bool                     Initialized;
};

struct InputEventsQueueEntry
{
    struct KeyEntry
    {
        UInt32 WcharCode;
        UInt32 Code;
        UByte  AsciiCode;
        UByte  KeysState;
        UByte  KeyboardIndex;
        bool   KeyIsDown;
    };
};

class MovieImpl
{
public:
    void InitFocusKeyInfo(ProcessFocusKeyInfo* pfocusInfo, const InputEventsQueueEntry::KeyEntry& keyEntry,
                          bool inclFocusEnabled, FocusGroupDescr* pfocusGroup);
    FocusGroupDescr& GetFocusGroup(unsigned controllerIdx) { return FocusGroups[FocusGroupIndexes[controllerIdx]]; }
protected:
    void FillTabableArray(const ProcessFocusKeyInfo* pfocusInfo);
public:
    char             pad0[0x2950];
    FocusGroupDescr  FocusGroups[1];
    char             pad4[0x2f54 - 0x29b0];
    UByte            FocusGroupIndexes[16];
};

void MovieImpl::InitFocusKeyInfo(ProcessFocusKeyInfo* pfocusInfo, const InputEventsQueueEntry::KeyEntry& keyEntry,
                                 bool inclFocusEnabled, FocusGroupDescr* pfocusGroup)
{
    if (!pfocusInfo->Initialized)
    {
        FocusGroupDescr& focusGroup = (!pfocusGroup) ? GetFocusGroup(keyEntry.KeyboardIndex) : *pfocusGroup;
        pfocusInfo->pFocusGroup     = &focusGroup;
        pfocusInfo->PrevKeyCode     = focusGroup.LastFocusKeyCode;
        pfocusInfo->Prev_aRect      = focusGroup.LastFocusedRect;
        pfocusInfo->InclFocusEnabled= inclFocusEnabled;
        pfocusInfo->ManualFocus     = false;
        pfocusInfo->KeyboardIndex   = keyEntry.KeyboardIndex;
        pfocusInfo->KeyCode         = keyEntry.Code;
        pfocusInfo->KeysState       = keyEntry.KeysState;

        FillTabableArray(pfocusInfo);

        pfocusInfo->CurFocusIdx = -1;
        pfocusInfo->CurFocused  = focusGroup.LastFocused;
        if (pfocusInfo->CurFocused)
        {
            for (UPInt i = 0; i < focusGroup.TabableArray.GetSize(); ++i)
            {
                if (focusGroup.TabableArray[i] == pfocusInfo->CurFocused)
                {
                    pfocusInfo->CurFocusIdx = (int)i;
                    break;
                }
            }
        }
        pfocusInfo->Initialized = true;
    }
}

} }
}   // namespace f4m_142102e30
