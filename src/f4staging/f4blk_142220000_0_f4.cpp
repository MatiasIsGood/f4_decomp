// src/f4staging/f4blk_142220000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142220130
namespace f4m_142220130 {
// src: PC_PDB_2019 0x142220130 (function name, parameter names, local names efe and me)
// src: PDB 1.10.155 (class, struct, union, enumeration, member, method and enumerator names, layouts and template arguments of the stand-in types; the gaps are named by offset)
namespace Scaleform
{
    // src: PDB 1.10.155 (class template, member pObject, the conversion to the pointer)
    template <class Pointee>
    class Ptr
    {
    public:
        // the library's own force-inline marker
        __forceinline operator Pointee*() const { return pObject; }

    private:
        Pointee* pObject;
    };

    template <class Picked>
    class Pickable;

    // src: PDB 1.10.155 (class, member States)
    class KeyModifiers
    {
    public:
        unsigned char States;
    };

    namespace GFx
    {
        class ASStringManager;
        struct ASStringNode;

        // src: PDB 1.10.155 (struct, member pNode)
        struct ASStringNodeHolder
        {
            ASStringNode* pNode;
        };

        // src: PDB 1.10.155 (class, base)
        class ASConstString : protected ASStringNodeHolder
        {
        };

        // src: PDB 1.10.155 (class, base)
        class ASString : public ASConstString
        {
        };

        // src: PDB 1.10.155 (class template, members Builtins, pStringManager and pStaticStrings, GetBuiltinNodeHolder,
        // GetBuiltin)
        template <class Builtin, unsigned int Count>
        class ASStringBuiltinManagerT
        {
        public:
            const ASStringNodeHolder& GetBuiltinNodeHolder(Builtin type) const { return Builtins[type]; }

            // a built-in node holder read as the string it holds
            const ASString& GetBuiltin(Builtin type) const
            {
                return (const ASString&)GetBuiltinNodeHolder(type);
            }

        private:
            ASStringNodeHolder Builtins[Count];
            ASStringManager* pStringManager;
            const char** pStaticStrings;
        };

        // src: PDB 1.10.155 (class, the IdCode enumerators of the events dispatched below, members Id, WcharCode,
        // KeyCode, AsciiCode, ButtonId, TouchID, RollOverCnt, ControllerIndex, MouseIndex, KeyboardIndex, KeysState and
        // MouseWheelDelta)
        class EventId
        {
        public:
            enum IdCode
            {
                Event_EnterFrame = 0x2,
                Event_MouseMove = 0x8,
                Event_MouseDown = 0x10,
                Event_MouseUp = 0x20,
                Event_KeyDown = 0x40,
                Event_KeyUp = 0x80,
                Event_RollOver = 0x2000,
                Event_RollOut = 0x4000,
                Event_MouseOver = 0x100000a,
                Event_MouseOut = 0x100000b,
                Event_Click = 0x100000c,
                Event_DoubleClick = 0x100000d,
                Event_MouseWheel = 0x100000e,
                Event_Activate = 0x1000011,
                Event_Deactivate = 0x1000012,
                Event_Render = 0x1000013,
                Event_Resize = 0x1000014,
                Event_GamePadAnalogChange = 0x1000023,
                Event_AccelerometerUpdate = 0x1000024,
                Event_GeolocationUpdate = 0x1000025,
                Event_Status = 0x1000026
            };

            unsigned long Id;
            unsigned long WcharCode;
            unsigned long KeyCode;
            union
            {
                unsigned char AsciiCode;
                unsigned char ButtonId;
                unsigned int TouchID;
            };
            unsigned char RollOverCnt;
            union
            {
                char ControllerIndex;
                char MouseIndex;
                char KeyboardIndex;
            };
            KeyModifiers KeysState;
            char MouseWheelDelta;
        };

        class AvmDisplayObjBase;

        // src: PDB 1.10.155 (class, member AvmObjOffset, GetAvmObjImpl); the members before it are one gap
        class DisplayObjectBase
        {
        public:
            virtual ~DisplayObjectBase();

            AvmDisplayObjBase* GetAvmObjImpl();

        private:
            unsigned char unknown008[0x65];
            unsigned char AvmObjOffset;
        };

        // src: PDB 1.10.155 (function name)
        // the AS-side object sits AvmObjOffset four-byte words into the display object (the library's own
        // force-inline marker)
        __forceinline AvmDisplayObjBase* DisplayObjectBase::GetAvmObjImpl()
        {
            return reinterpret_cast<AvmDisplayObjBase*>(reinterpret_cast<unsigned int*>(this) + AvmObjOffset);
        }

        // src: PDB 1.10.155 (class, base, member Flags, SetExecutionAborted); the execution-aborted flag is 0x20 (a
        // literal, the PDB lacks the enumerator); the members before Flags are one gap
        class DisplayObject : public DisplayObjectBase
        {
        public:
            void SetExecutionAborted() { Flags |= 0x20; }

        private:
            unsigned char unknown070[0x18];
            unsigned short Flags;
        };

        // src: PDB 1.10.155 (class, base)
        class InteractiveObject : public DisplayObject
        {
        };

        // src: PDB 1.10.155 (class, first slot)
        class AvmDisplayObjBase
        {
        public:
            virtual ~AvmDisplayObjBase();
        };

        namespace AS3
        {
            template <int Id>
            class RefCountCollector;

            class ASRefCountCollector;
            class STPtr;
            class Value;

            // src: PDB 1.10.155 (class template, member RefCount, the States enumeration, the first three virtual slots,
            // Increment, Decrement, IsRefCntZero, SetState, AddRef, Release, ReleaseInternal); the reference count is the
            // low 22 bits, the state the three bits from bit 28 and the to-be-finalized flag 0x400000 (literals, the PDB
            // lacks those enumerators); the collector links before the count are one gap; the strong pointer is a
            // friend, as in the library
            template <int Id>
            class RefCountBaseGC
            {
                friend class RefCountCollector<Id>;
                friend class ASRefCountCollector;
                friend class Value;
                friend class STPtr;
                template <class Pointee>
                friend class SPtr;
                template <class Pointee>
                friend class APtr;
                template <class Picked>
                friend class Scaleform::Pickable;

            public:
                virtual void ForEachChild_GC(RefCountCollector<Id>*, void (*)(RefCountCollector<Id>*, const RefCountBaseGC<Id>**)) const = 0;
                virtual ~RefCountBaseGC();
                virtual void Finalize_GC();

            private:
                enum States
                {
                    State_InUse = 0,
                    State_InCycle = 1,
                    State_Garbage = 2,
                    State_Root = 3,
                    State_Removed = 4,
                    State_TempInUse = 5
                };

                void Increment() const { ++RefCount; }
                unsigned Decrement() const { return (--RefCount) & 0x3fffffu; }

                bool IsRefCntZero() const { return (RefCount & 0x3fffffu) == 0; }

                void SetState(States state) const
                {
                    RefCount = (RefCount & ~(0x7u << 28)) | ((static_cast<unsigned long>(state) & 0x7u) << 28);
                }

                void ReleaseInternal() const;

                void AddRef() const
                {
                    Increment();
                    SetState(State_InUse);
                    RefCount &= ~0x400000u;
                }

                void Release() const;

                unsigned char unknown008[0x18];
                mutable unsigned long RefCount;
            };

            // src: PC_PDB_2019 0x1420c5aa0 (function name; kept copy)
            // the library defines Release after the class (a private member, as in the library)
            template <int Id>
            inline void RefCountBaseGC<Id>::Release() const
            {
                if (IsRefCntZero())
                    return;

                Decrement();
                ReleaseInternal();
            }

            // src: PDB 1.10.155 (class, base)
            class GASRefCountBase : public RefCountBaseGC<328>
            {
            };

            // src: PDB 1.10.155 (class template, member pObject, the constructor from a pointer, the copy constructor,
            // the destructor, operator= from a pointer, SetPtr, operator->, operator*, GetPtr, the conversion to the
            // pointer, AddRef, Release); a pointer with its low bit set holds no reference
            template <class Pointee>
            class SPtr
            {
            public:
                SPtr(Pointee* object = 0) : pObject(object)
                {
                    AddRef();
                }
                SPtr(const SPtr<Pointee>& source) : pObject(source.pObject)
                {
                    AddRef();
                }
                ~SPtr()
                {
                    Release();
                }

                SPtr<Pointee>& operator=(Pointee* object)
                {
                    return SetPtr(object);
                }

                SPtr<Pointee>& SetPtr(Pointee* object)
                {
                    if (object != pObject)
                    {
                        if (object)
                            object->AddRef();
                        Release();

                        pObject = object;
                    }

                    return *this;
                }

                Pointee* operator->() const { return pObject; }
                Pointee& operator*() const { return *pObject; }
                Pointee* GetPtr() const { return pObject; }
                operator Pointee*() const { return pObject; }

            private:
                void AddRef() const
                {
                    if (pObject)
                        pObject->AddRef();
                }
                void Release()
                {
                    if (pObject)
                    {
                        if (reinterpret_cast<unsigned __int64>(pObject) & 1)
                            pObject = reinterpret_cast<Pointee*>(reinterpret_cast<unsigned __int64>(pObject) - 1);
                        else
                            pObject->Release();
                    }
                }

                mutable Pointee* pObject;
            };

            class Class;
            class VM;

            // src: PDB 1.10.155 (class, base, member pVM, GetVM, GetConstructor); the members before pVM are one gap
            class Traits : public GASRefCountBase
            {
            public:
                // Traits::GetConstructor (src: PDB 1.10.155); the shared map has no name for it
                Class& FUN_1420a3b70();

                VM& GetVM() const { return *pVM; }

            private:
                unsigned char unknown028[0x58];
                VM* pVM;
            };

            // src: PDB 1.10.155 (class, base, member pTraits, GetTraits, GetVM, GetClass); the members after pTraits
            // are one gap
            class Object : public GASRefCountBase
            {
            public:
                const Traits& GetTraits() const { return *pTraits; }
                Traits& GetTraits() { return *pTraits; }

                VM& GetVM() const;
                Class& GetClass();

            private:
                SPtr<Traits> pTraits;
                unsigned char unknown030[0x10];
            };

            // src: PDB 1.10.155 (function name)
            // the library defines both after the traits class
            inline Class& Object::GetClass()
            {
                // Traits::GetConstructor (src: PDB 1.10.155)
                return GetTraits().FUN_1420a3b70();
            }

            // src: PDB 1.10.155 (function name)
            inline VM& Object::GetVM() const
            {
                return GetTraits().GetVM();
            }

            // src: PDB 1.10.155 (class, base)
            class Class : public Object
            {
            };

            // src: PDB 1.10.155 (enumeration, the built-in names of the events dispatched below)
            enum BuiltinType
            {
                AS3Builtin_activate = 0x1c,
                AS3Builtin_deactivate = 0x21,
                AS3Builtin_enterFrame = 0x22,
                AS3Builtin_render = 0x2c,
                AS3Builtin_resize = 0x2d,
                AS3Builtin_click = 0x2f,
                AS3Builtin_doubleClick = 0x30,
                AS3Builtin_mouseDown = 0x31,
                AS3Builtin_mouseMove = 0x32,
                AS3Builtin_mouseOut = 0x33,
                AS3Builtin_mouseOver = 0x34,
                AS3Builtin_mouseUp = 0x35,
                AS3Builtin_mouseWheel = 0x36,
                AS3Builtin_rollOut = 0x37,
                AS3Builtin_rollOver = 0x38,
                AS3Builtin_keyDown = 0x39,
                AS3Builtin_keyUp = 0x3a,
                AS3Builtin_gamePadAnalogChange = 0x3b,
                AS3Builtin_update = 0x3c,
                AS3Builtin_status = 0x3d
            };

            // src: PDB 1.10.155 (class, base)
            class StringManager : public ASStringBuiltinManagerT<BuiltinType, 65>
            {
            };

            // src: PDB 1.10.155 (class, members BuiltinsMgr and mMouseState, the nested MouseState with its member
            // LastMouseOverObj, GetBuiltinsMgr, GetAS3MouseState); the gaps are named by offset
            class MovieRoot
            {
            public:
                struct MouseState
                {
                    unsigned char unknown000[0x18];
                    Ptr<InteractiveObject> LastMouseOverObj;
                    unsigned char unknown020[0xc0];
                };

                const StringManager& GetBuiltinsMgr() const { return BuiltinsMgr; }

                // one mouse is supported: the length of the state array (a literal, the PDB lacks the constant)
                const MouseState* GetAS3MouseState(unsigned mouseIndex) const
                {
                    if (mouseIndex >= 1)
                        return 0;
                    return &mMouseState[mouseIndex];
                }

            protected:
                unsigned char unknown000[0x160];
                StringManager BuiltinsMgr;
                unsigned char unknown378[0x8];
                MouseState mMouseState[1];
            };

            // src: PDB 1.10.155 (class); its members are one gap
            class VM
            {
            private:
                unsigned char unknown000[0x2d0];
            };

            // src: PDB 1.10.155 (class, base, member pMovieRoot, GetMovieRoot, GetBuiltin)
            class ASVM : public VM
            {
            public:
                MovieRoot* GetMovieRoot() const { return pMovieRoot; }
                inline const ASString& GetBuiltin(BuiltinType type) const;

            protected:
                MovieRoot* pMovieRoot;
            };

            // src: PDB 1.10.155 (function name)
            // the library defines it after the movie root
            inline const ASString& ASVM::GetBuiltin(BuiltinType type) const
            {
                return GetMovieRoot()->GetBuiltinsMgr().GetBuiltin(type);
            }

            namespace Instances
            {
                namespace fl
                {
                    // src: PDB 1.10.155 (class, base)
                    class Object : public AS3::Object
                    {
                    };
                }

                namespace fl_events
                {
                    class Event;

                    // src: PDB 1.10.155 (class, base, Dispatch, DoDispatchEvent, DispatchSingleEvent); its members are
                    // left out
                    class EventDispatcher : public fl::Object
                    {
                    public:
                        bool Dispatch(const EventId& evtId, DisplayObject* dispObject);

                    protected:
                        void DoDispatchEvent(Event*, DisplayObject*);
                        bool DispatchSingleEvent(Event*, bool);
                    };
                }

                namespace fl_display
                {
                    // src: PDB 1.10.155 (class, base); its members are left out
                    class DisplayObject : public fl_events::EventDispatcher
                    {
                    };

                    // src: PDB 1.10.155 (class, base); its members are left out
                    class InteractiveObject : public DisplayObject
                    {
                    };
                }

                namespace fl_events
                {
                    // src: PDB 1.10.155 (class, base, members Type, CurrentTarget, Target, Phase and the six flag bits,
                    // IsDefaultPrevented)
                    class Event : public fl::Object
                    {
                    public:
                        bool IsDefaultPrevented() const { return DefaultPrevented; }

                        ASString Type;
                        SPtr<fl::Object> CurrentTarget;
                        SPtr<fl::Object> Target;
                        unsigned Phase;
                        bool Bubbles : 1;
                        bool Cancelable : 1;
                        bool DefaultPrevented : 1;
                        bool PropagationStopped : 1;
                        bool ImmPropagationStopped : 1;
                        bool WasDispatched : 1;
                    };

                    // src: PDB 1.10.155 (class, base, members Delta and RelatedObj); the members after them are left out
                    class MouseEvent : public Event
                    {
                    public:
                        int Delta;
                        SPtr<fl_display::InteractiveObject> RelatedObj;
                    };

                    // src: PDB 1.10.155 (class, base); its members are left out
                    class KeyboardEvent : public Event
                    {
                    };

                    // src: PDB 1.10.155 (class, base); its members are left out
                    class AccelerometerEvent : public Event
                    {
                    };

                    // src: PDB 1.10.155 (class, base); its members are left out
                    class GeolocationEvent : public Event
                    {
                    };

                    // src: PDB 1.10.155 (class, base); its members are left out
                    class StatusEvent : public Event
                    {
                    };
                }

                namespace fl_gfx
                {
                    // src: PDB 1.10.155 (class, base); its members are left out
                    class GamePadAnalogEvent : public fl_events::Event
                    {
                    };
                }
            }

            namespace Classes
            {
                namespace fl_events
                {
                    // src: PDB 1.10.155 (class, base, the event factories called below); its members are left out
                    class EventDispatcher : public Class
                    {
                    public:
                        SPtr<Instances::fl_events::Event> CreateEventObject(const ASString& type, bool bubbles = false, bool cancelable = false);
                        SPtr<Instances::fl_events::MouseEvent> CreateMouseEventObject(const EventId& evtId, const ASString& type, Instances::fl::Object* target);
                        SPtr<Instances::fl_events::KeyboardEvent> CreateKeyboardEventObject(const EventId& evtId, const ASString& type, Instances::fl::Object* target);
                        SPtr<Instances::fl_gfx::GamePadAnalogEvent> CreateGamePadAnalogEventObject(const EventId& evtId, const ASString& type, Instances::fl::Object* target);
                        SPtr<Instances::fl_events::StatusEvent> CreateStatusEventObject(const EventId& evtId, const ASString& type, Instances::fl::Object* target);
                        SPtr<Instances::fl_events::AccelerometerEvent> CreateAccelerometerEventObject(const EventId& evtId, const ASString& type, Instances::fl::Object* target);
                        SPtr<Instances::fl_events::GeolocationEvent> CreateGeolocationEventObject(const EventId& evtId, const ASString& type, Instances::fl::Object* target);
                    };
                }
            }

            // src: PDB 1.10.155 (class, base, members pAS3CollectiblePtr and pAS3RawPtr, GetAS3Obj)
            class AvmDisplayObj : public AvmDisplayObjBase
            {
            public:
                inline Instances::fl_display::DisplayObject* GetAS3Obj() const;

            private:
                SPtr<Instances::fl_display::DisplayObject> pAS3CollectiblePtr;
                Instances::fl_display::DisplayObject* pAS3RawPtr;
            };

            // src: PC_PDB_2019 0x1420d89e0 (function name; kept copy)
            // the AS-side display object of a display object (the library's own force-inline marker)
            __forceinline AvmDisplayObj* ToAvmDisplayObj(DisplayObject* display)
            {
                if (!display)
                    return 0;
                return static_cast<AvmDisplayObj*>(display->GetAvmObjImpl());
            }

            // src: PDB 1.10.155 (function name)
            // the script object: the raw pointer, else the collectible one, without the low marker bit (the library's
            // own force-inline marker)
            __forceinline Instances::fl_display::DisplayObject* AvmDisplayObj::GetAS3Obj() const
            {
                union
                {
                    unsigned __int64 bits;
                    Instances::fl_display::DisplayObject* object;
                } held;
                held.object = (pAS3RawPtr) ? pAS3RawPtr : pAS3CollectiblePtr.GetPtr();
                if (held.bits & 1)
                    held.bits -= 1;
                return held.object;
            }

            namespace Instances
            {
                namespace fl_events
                {
                    // Written after the Scaleform GFx 4.3 source: builds the event object for a player event and sends it
                    // to this object. The four plain events are sent at once to this object alone (a failed delivery
                    // marks the display object's script execution as aborted); the keyboard, mouse, game pad and device
                    // events go through the full dispatch. The result is false when a listener prevented the default.
                    bool EventDispatcher::Dispatch(const EventId& evtId, GFx::DisplayObject* dispObject)
                    {
                        ASVM& machine = static_cast<ASVM&>(GetVM());
                        Classes::fl_events::EventDispatcher& factory = static_cast<Classes::fl_events::EventDispatcher&>(GetClass());

                        SPtr<Event> created;
                        switch (evtId.Id)
                        {
                        case EventId::Event_Activate:
                        case EventId::Event_Deactivate:
                            {
                                SPtr<Event> efe = factory.CreateEventObject(
                                    (evtId.Id == EventId::Event_Activate) ? machine.GetBuiltin(AS3Builtin_activate) : machine.GetBuiltin(AS3Builtin_deactivate), false, false);
                                efe->Target = this;
                                if (!DispatchSingleEvent(efe, false) && dispObject)
                                    dispObject->SetExecutionAborted();
                                return !efe->IsDefaultPrevented();
                            }
                        case EventId::Event_EnterFrame:
                            {
                                SPtr<Event> efe = factory.CreateEventObject(machine.GetBuiltin(AS3Builtin_enterFrame));
                                efe->Target = this;
                                if (!DispatchSingleEvent(efe, false) && dispObject)
                                    dispObject->SetExecutionAborted();
                                return !efe->IsDefaultPrevented();
                            }
                        case EventId::Event_Render:
                            {
                                SPtr<Event> efe = factory.CreateEventObject(machine.GetBuiltin(AS3Builtin_render));
                                efe->Target = this;
                                if (!DispatchSingleEvent(efe, false) && dispObject)
                                    dispObject->SetExecutionAborted();
                                return !efe->IsDefaultPrevented();
                            }
                        case EventId::Event_Resize:
                            {
                                SPtr<Event> efe = factory.CreateEventObject(machine.GetBuiltin(AS3Builtin_resize));
                                efe->Target = this;
                                if (!DispatchSingleEvent(efe, false) && dispObject)
                                    dispObject->SetExecutionAborted();
                                return !efe->IsDefaultPrevented();
                            }
                        case EventId::Event_KeyDown:
                            {
                                created = factory.CreateKeyboardEventObject(evtId, machine.GetBuiltin(AS3Builtin_keyDown), this).GetPtr();
                                break;
                            }
                        case EventId::Event_KeyUp:
                            {
                                created = factory.CreateKeyboardEventObject(evtId, machine.GetBuiltin(AS3Builtin_keyUp), this).GetPtr();
                                break;
                            }
                        case EventId::Event_MouseOver:
                            {
                                SPtr<MouseEvent> me = factory.CreateMouseEventObject(evtId, machine.GetBuiltin(AS3Builtin_mouseOver), this);
                                created = me.GetPtr();
                                const MovieRoot::MouseState* mouse = machine.GetMovieRoot()->GetAS3MouseState(evtId.MouseIndex);
                                if (mouse && mouse->LastMouseOverObj)
                                    me->RelatedObj = static_cast<fl_display::InteractiveObject*>(ToAvmDisplayObj(mouse->LastMouseOverObj)->GetAS3Obj());
                                else
                                    me->RelatedObj = 0;
                                break;
                            }
                        case EventId::Event_MouseOut:
                            {
                                SPtr<MouseEvent> me = factory.CreateMouseEventObject(evtId, machine.GetBuiltin(AS3Builtin_mouseOut), this).GetPtr();
                                created = me.GetPtr();
                                const MovieRoot::MouseState* mouse = machine.GetMovieRoot()->GetAS3MouseState(evtId.MouseIndex);
                                if (mouse && mouse->LastMouseOverObj)
                                    me->RelatedObj = static_cast<fl_display::InteractiveObject*>(ToAvmDisplayObj(mouse->LastMouseOverObj)->GetAS3Obj());
                                else
                                    me->RelatedObj = 0;
                                // the object left is this one itself: no related object
                                if (me->RelatedObj == this)
                                    me->RelatedObj = 0;
                                break;
                            }
                        case EventId::Event_RollOver:
                            {
                                created = factory.CreateMouseEventObject(evtId, machine.GetBuiltin(AS3Builtin_rollOver), this).GetPtr();
                                // a roll-over event does not bubble
                                created->Bubbles = false;
                                break;
                            }
                        case EventId::Event_RollOut:
                            {
                                created = factory.CreateMouseEventObject(evtId, machine.GetBuiltin(AS3Builtin_rollOut), this).GetPtr();
                                // a roll-out event does not bubble
                                created->Bubbles = false;
                                break;
                            }
                        case EventId::Event_MouseMove:
                            {
                                created = factory.CreateMouseEventObject(evtId, machine.GetBuiltin(AS3Builtin_mouseMove), this).GetPtr();
                                break;
                            }
                        case EventId::Event_MouseDown:
                            {
                                created = factory.CreateMouseEventObject(evtId, machine.GetBuiltin(AS3Builtin_mouseDown), this).GetPtr();
                                break;
                            }
                        case EventId::Event_MouseUp:
                            {
                                created = factory.CreateMouseEventObject(evtId, machine.GetBuiltin(AS3Builtin_mouseUp), this).GetPtr();
                                break;
                            }
                        case EventId::Event_Click:
                            {
                                created = factory.CreateMouseEventObject(evtId, machine.GetBuiltin(AS3Builtin_click), this).GetPtr();
                                break;
                            }
                        case EventId::Event_DoubleClick:
                            {
                                created = factory.CreateMouseEventObject(evtId, machine.GetBuiltin(AS3Builtin_doubleClick), this).GetPtr();
                                break;
                            }
                        case EventId::Event_MouseWheel:
                            {
                                created = factory.CreateMouseEventObject(evtId, machine.GetBuiltin(AS3Builtin_mouseWheel), this).GetPtr();
                                break;
                            }
                        case EventId::Event_GamePadAnalogChange:
                            {
                                created = factory.CreateGamePadAnalogEventObject(evtId, machine.GetBuiltin(AS3Builtin_gamePadAnalogChange), this).GetPtr();
                                break;
                            }
                        case EventId::Event_AccelerometerUpdate:
                            {
                                created = factory.CreateAccelerometerEventObject(evtId, machine.GetBuiltin(AS3Builtin_update), this).GetPtr();
                                break;
                            }
                        case EventId::Event_GeolocationUpdate:
                            {
                                created = factory.CreateGeolocationEventObject(evtId, machine.GetBuiltin(AS3Builtin_update), this).GetPtr();
                                break;
                            }
                        case EventId::Event_Status:
                            {
                                created = factory.CreateStatusEventObject(evtId, machine.GetBuiltin(AS3Builtin_status), this).GetPtr();
                                break;
                            }
                        default:
                            return true;
                        }
                        DoDispatchEvent(created, dispObject);
                        return !created->IsDefaultPrevented();
                    }
                }
            }
        }
    }
}
}   // namespace f4m_142220130
