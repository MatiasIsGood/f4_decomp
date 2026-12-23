// src/f4staging/f4blk_142210000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14221f4d0
namespace f4m_14221f4d0 {
// src: PC_PDB_2019 0x14221f4d0 (function name, class names)
// src: PDB 1.10.155 (member, parameter, local and helper names, layouts, base classes, template arguments)
namespace Scaleform
{
    namespace GFx
    {
        struct ASStringNode;

        // src: PDB 1.10.155 (member)
        struct ASStringNodeHolder
        {
            ASStringNode* pNode;
        };

        class ASConstString : protected ASStringNodeHolder
        {
        };

        // src: PDB 1.10.155 (base)
        class ASString : public ASConstString
        {
        };

        // src: PDB 1.10.155 (layout)
        class EventId
        {
        public:
            uint8_t unknown000[0x14];
        };

        // src: PDB 1.10.155 (base, members)
        class GeolocationEventId : public EventId
        {
        public:
            int IdGeo;
            double Latitude;
            double Longitude;
            double Altitude;
            double HAccuracy;
            double VAccuracy;
            double Speed;
            double Heading;
            double Timestamp;
        };

        namespace AS3
        {
            class VM;
            class WeakProxy;

            // src: PDB 1.10.155 (member, GetVM)
            class Traits
            {
            public:
                VM& GetVM() const { return *pVM; }

                uint8_t unknown000[0x80];
                VM* pVM;
            };

            template <class T> class SPtr;

            // src: PDB 1.10.155 (member, operator*)
            template <>
            class SPtr<Traits>
            {
            public:
                Traits& operator*() const { return *pObject; }

                Traits* pObject;
            };

            // src: PDB 1.10.155 (member, GetTraits, GetVM)
            class Object
            {
            public:
                Traits& GetTraits() const { return *pTraits; }
                VM& GetVM() const { return GetTraits().GetVM(); }

                uint8_t unknown000[0x28];
                SPtr<Traits> pTraits;
                uint8_t unknown030[0x10];
            };

            class Class : public Object
            {
            };

            // src: PDB 1.10.155 (members, KindType, constructor, destructor, release helpers)
            class Value
            {
            public:
                enum KindType
                {
                    kClassTraits = 9
                };

                union Extra
                {
                    Extra() : pWeakProxy(0) {}

                    WeakProxy* pWeakProxy;
                };

                explicit Value(const ASString& v);
                ~Value() { Release(); }

                KindType GetKind() const { return KindType(Flags & 0x1f); }
                bool IsWeakRef() const { return (Flags & 0x200) != 0; }
                bool IsRefCounted() const { return GetKind() > kClassTraits; }

                void Release()
                {
                    if (IsRefCounted())
                    {
                        if (IsWeakRef())
                        {
                            ReleaseWeakRef();
                        }
                        else
                        {
                            FUN_1420c6890();
                        }
                    }
                }

                void FUN_1420c6890();   // Value::ReleaseInternal (src: PDB 1.10.155)

                unsigned long Flags;
                Extra Bonus;
                uint8_t unknown010[0x10];

            private:
                void ReleaseWeakRef();
            };

            // src: PDB 1.10.155 (layout)
            class VM
            {
            public:
                uint8_t unknown000[0x2d0];
            };

            // src: PDB 1.10.155 (member, conversion)
            template <>
            class SPtr<Class>
            {
            public:
                operator Class*() const { return pObject; }

                Class* pObject;
            };

            // src: PDB 1.10.155 (base, member, ConstructInstance, _constructInstance)
            class ASVM : public VM
            {
            public:
                template <class T>
                bool ConstructInstance(SPtr<T>& pobj, Object* classObj, unsigned int argc, const Value* argv)
                {
                    return _constructInstance(reinterpret_cast<SPtr<Object>&>(pobj), classObj, argc, argv);
                }

                uint8_t unknown2d0[0xb8];
                SPtr<Class> GeolocationEventClass;
                uint8_t unknown390[0x38];

            private:
                bool _constructInstance(SPtr<Object>& pobj, Object* classObj, unsigned int argc, const Value* argv);
            };

            namespace Instances
            {
                namespace fl
                {
                    class Object : public AS3::Object
                    {
                    };
                }
            }

            // src: PDB 1.10.155 (member, operator=, SetPtr)
            template <>
            class SPtr<Instances::fl::Object>
            {
            public:
                SPtr& operator=(Instances::fl::Object* p) { return SetPtr(p); }
                SPtr& SetPtr(Instances::fl::Object* p);

                Instances::fl::Object* pObject;
            };

            namespace Instances
            {
                namespace fl_events
                {
                    // src: PDB 1.10.155 (base, members)
                    class Event : public fl::Object
                    {
                    public:
                        ASString Type;
                        SPtr<fl::Object> CurrentTarget;
                        SPtr<fl::Object> Target;
                        unsigned int Phase;
                        bool Bubbles : 1;
                        bool Cancelable : 1;
                    };

                    // src: PDB 1.10.155 (base, members)
                    class GeolocationEvent : public Event
                    {
                    public:
                        double latitude;
                        double longitude;
                        double altitude;
                        double hAccuracy;
                        double vAccuracy;
                        double speed;
                        double heading;
                        double timestamp;
                    };
                }
            }

            // src: PDB 1.10.155 (member, constructor, operator->)
            template <>
            class SPtr<Instances::fl_events::GeolocationEvent>
            {
            public:
                SPtr() : pObject(0) {}

                Instances::fl_events::GeolocationEvent* operator->() const { return pObject; }

                Instances::fl_events::GeolocationEvent* pObject;
            };

            namespace Classes
            {
                namespace fl_events
                {
                    // src: PDB 1.10.155 (base, CreateGeolocationEventObject)
                    class EventDispatcher : public Class
                    {
                    public:
                        SPtr<Instances::fl_events::GeolocationEvent> CreateGeolocationEventObject(
                            const EventId& evtId, const ASString& type, Instances::fl::Object* target);
                    };

                    // a geolocation event of the given type aimed at the target, with the reading copied from the id
                    SPtr<Instances::fl_events::GeolocationEvent> EventDispatcher::CreateGeolocationEventObject(
                        const EventId& evtId, const ASString& type, Instances::fl::Object* target)
                    {
                        SPtr<Instances::fl_events::GeolocationEvent> result;
                        const GeolocationEventId& reading = static_cast<const GeolocationEventId&>(evtId);
                        Value v(type);
                        ASVM& vm = static_cast<ASVM&>(GetVM());
                        vm.ConstructInstance(result, vm.GeolocationEventClass, 1, &v);
                        result->Target = target;
                        result->Bubbles = true;
                        result->Cancelable = false;
                        result->latitude = reading.Latitude;
                        result->longitude = reading.Longitude;
                        result->altitude = reading.Altitude;
                        result->hAccuracy = reading.HAccuracy;
                        result->vAccuracy = reading.VAccuracy;
                        result->speed = reading.Speed;
                        result->heading = reading.Heading;
                        result->timestamp = reading.Timestamp;
                        return result;
                    }
                }
            }
        }
    }
}
}   // namespace f4m_14221f4d0

// @f4 0x14221fad0
namespace f4m_14221fad0 {
// src: PC_PDB_2019 0x14221fad0 (function name, class names)
// src: PDB 1.10.155 (member, parameter, local and helper names, layouts, base classes, template arguments, enum values)
namespace Scaleform
{
    // src: PDB 1.10.155 (member, IsShiftPressed, IsCtrlPressed, IsAltPressed)
    class KeyModifiers
    {
    public:
        // one bit each: shift, control, alt
        bool IsShiftPressed() const { return (States & 0x1) != 0; }
        bool IsCtrlPressed() const { return (States & 0x2) != 0; }
        bool IsAltPressed() const { return (States & 0x4) != 0; }

        unsigned char States;
    };

    namespace Render
    {
        // src: PDB 1.10.155 (members, copy constructor)
        template <class T>
        class Point
        {
        public:
            Point(const Point& p) : x(p.x), y(p.y) {}

            T x;
            T y;
        };
    }

    namespace GFx
    {
        // src: PDB 1.10.155 (members, IdCode values)
        class EventId
        {
        public:
            enum IdCode
            {
                Event_RollOver = 0x2000,
                Event_RollOut = 0x4000,
                Event_MouseOver = 0x100000a,
                Event_MouseOut = 0x100000b
            };

            unsigned long Id;
            uint8_t unknown004[0x8];
            unsigned char ButtonId;
            uint8_t unknown00d[0x3];
            unsigned char RollOverCnt;
            char MouseIndex;
            KeyModifiers KeysState;
            char MouseWheelDelta;
        };

        // src: PDB 1.10.155 (members, GetLastPosition, GetButtonsState, GetPrevButtonsState)
        class MouseState
        {
        public:
            Render::Point<float> GetLastPosition() const { return LastPosition; }
            unsigned int GetButtonsState() const { return CurButtonsState; }
            unsigned int GetPrevButtonsState() const { return PrevButtonsState; }

            uint8_t unknown000[0x30];
            unsigned int CurButtonsState;
            unsigned int PrevButtonsState;
            Render::Point<float> LastPosition;
            uint8_t unknown040[0x10];
        };

        // src: PDB 1.10.155 (member, GetMouseState)
        class MovieImpl
        {
        public:
            const MouseState* GetMouseState(unsigned int mouseIndex) const
            {
                // only one mouse is supported
                if (mouseIndex >= 1)
                {
                    return 0;
                }
                return &mMouseState[mouseIndex];
            }

            uint8_t unknown000[0x21d0];
            MouseState mMouseState[1];
        };

        // src: PDB 1.10.155 (member, GetMovieImpl)
        class ASMovieRootBase
        {
        public:
            MovieImpl* GetMovieImpl() const { return pMovieImpl; }

            uint8_t unknown000[0x10];
            MovieImpl* pMovieImpl;
            uint8_t unknown018[0x10];
        };

        // src: PDB 1.10.155 (members, ReleaseNode, Release)
        struct ASStringNode
        {
            uint8_t unknown000[0x18];
            unsigned long RefCount;
        };

        // src: PDB 1.10.155 (member)
        struct ASStringNodeHolder
        {
            ASStringNode* pNode;
        };

        class ASConstString : protected ASStringNodeHolder
        {
        };

        class ASString : public ASConstString
        {
        };

        namespace AS3
        {
            class VM;
            class WeakProxy;

            // src: PDB 1.10.155 (member, GetVM)
            class Traits
            {
            public:
                VM& GetVM() const { return *pVM; }

                uint8_t unknown000[0x80];
                VM* pVM;
            };

            template <class T> class SPtr;

            // src: PDB 1.10.155 (member, operator*)
            template <>
            class SPtr<Traits>
            {
            public:
                Traits& operator*() const { return *pObject; }

                Traits* pObject;
            };

            // src: PDB 1.10.155 (member, GetTraits, GetVM)
            class Object
            {
            public:
                Traits& GetTraits() const { return *pTraits; }
                VM& GetVM() const { return GetTraits().GetVM(); }

                uint8_t unknown000[0x28];
                SPtr<Traits> pTraits;
                uint8_t unknown030[0x10];
            };

            class Class : public Object
            {
            };

            // src: PDB 1.10.155 (member, conversion)
            template <>
            class SPtr<Class>
            {
            public:
                operator Class*() const { return pObject; }

                Class* pObject;
            };

            // src: PDB 1.10.155 (members, KindType, constructor, release helpers)
            class Value
            {
            public:
                enum KindType
                {
                    kClassTraits = 9
                };

                union Extra
                {
                    WeakProxy* pWeakProxy;
                    uint8_t unknown000[0x8];
                };

                explicit Value(const ASString& v);
                ~Value() { Release(); }

                KindType GetKind() const { return KindType(Flags & 0x1f); }
                bool IsWeakRef() const { return (Flags & 0x200) != 0; }
                bool IsRefCounted() const { return GetKind() > kClassTraits; }

                void Release()
                {
                    if (IsRefCounted())
                    {
                        if (IsWeakRef())
                        {
                            ReleaseWeakRef();
                        }
                        else
                        {
                            FUN_1420c6890();
                        }
                    }
                }

                void FUN_1420c6890();   // Value::ReleaseInternal (src: PDB 1.10.155)

                unsigned long Flags;
                Extra Bonus;
                uint8_t unknown010[0x10];

            private:
                void ReleaseWeakRef();
            };

            class VM
            {
                uint8_t unknown000[0x2d0];
            };

            class MovieRoot : public ASMovieRootBase
            {
            };

            // src: PDB 1.10.155 (base, members, GetMovieRoot, GetMovieImpl, ConstructInstance, _constructInstance)
            class ASVM : public VM
            {
            public:
                MovieRoot* GetMovieRoot() const { return pMovieRoot; }
                MovieImpl* GetMovieImpl() const { return GetMovieRoot()->GetMovieImpl(); }

                template <class T>
                bool ConstructInstance(SPtr<T>& pobj, Object* classObj, unsigned int argc, const Value* argv)
                {
                    return _constructInstance(reinterpret_cast<SPtr<Object>&>(pobj), classObj, argc, argv);
                }

                MovieRoot* pMovieRoot;
                uint8_t unknown2d8[0x38];
                SPtr<Class> MouseEventClass;
                SPtr<Class> MouseEventExClass;
                uint8_t unknown320[0xa0];
                bool ExtensionsEnabled;

            private:
                bool _constructInstance(SPtr<Object>& pobj, Object* classObj, unsigned int argc, const Value* argv);
            };

            namespace Instances
            {
                namespace fl
                {
                    class Object : public AS3::Object
                    {
                    };
                }
            }

            // src: PDB 1.10.155 (member, operator=, SetPtr)
            template <>
            class SPtr<Instances::fl::Object>
            {
            public:
                SPtr& operator=(Instances::fl::Object* object) { return SetPtr(object); }

                SPtr& SetPtr(Instances::fl::Object* object);

                Instances::fl::Object* pObject;
            };

            namespace Instances
            {
                namespace fl_events
                {
                    // src: PDB 1.10.155 (base, members)
                    class Event : public fl::Object
                    {
                    public:
                        ASString Type;
                        SPtr<fl::Object> CurrentTarget;
                        SPtr<fl::Object> Target;
                        unsigned int Phase;
                        bool Bubbles : 1;
                        bool Cancelable : 1;
                    };

                    // src: PDB 1.10.155 (base, members, SetStageCoords)
                    class MouseEvent : public Event
                    {
                    public:
                        void SetStageCoords(const Render::Point<float>& p);

                        int Delta;
                        uint8_t unknown064[0x1c];
                        unsigned int ButtonsMask;
                        bool AltKey;
                        bool CtrlKey;
                        bool ShiftKey;
                    };
                }

                namespace fl_gfx
                {
                    // src: PDB 1.10.155 (base, members, SetMouseIdx, SetButtonIdx, SetNestingIdx)
                    class MouseEventEx : public fl_events::MouseEvent
                    {
                    public:
                        void SetMouseIdx(unsigned int index) { mouseIdx = index; }
                        void SetButtonIdx(unsigned int index) { buttonIdx = index; }
                        void SetNestingIdx(unsigned int index) { nestingIdx = index; }

                        unsigned long mouseIdx;
                        unsigned long buttonIdx;
                        unsigned long nestingIdx;
                    };
                }
            }

            // src: PDB 1.10.155 (member, constructor, operator->, GetPtr)
            template <>
            class SPtr<Instances::fl_events::MouseEvent>
            {
            public:
                SPtr(Instances::fl_events::MouseEvent* object = 0) : pObject(object) {}

                Instances::fl_events::MouseEvent* operator->() const { return pObject; }
                Instances::fl_events::MouseEvent* GetPtr() const { return pObject; }

                Instances::fl_events::MouseEvent* pObject;
            };

            namespace Classes
            {
                namespace fl_events
                {
                    // src: PDB 1.10.155 (base, CreateMouseEventObject)
                    class EventDispatcher : public Class
                    {
                    public:
                        SPtr<Instances::fl_events::MouseEvent> CreateMouseEventObject(const EventId& evtId, const ASString& type,
                                                                                      Instances::fl::Object* target);
                    };

                    SPtr<Instances::fl_events::MouseEvent> EventDispatcher::CreateMouseEventObject(const EventId& evtId,
                                                                                                   const ASString& type,
                                                                                                   Instances::fl::Object* target)
                    {
                        SPtr<Instances::fl_events::MouseEvent> mouseEvent;
                        Value v(type);
                        ASVM& vm = static_cast<ASVM&>(GetVM());
                        vm.ConstructInstance(mouseEvent, vm.ExtensionsEnabled ? vm.MouseEventExClass : vm.MouseEventClass, 1, &v);

                        mouseEvent->Target = target;
                        // roll-over and roll-out do not bubble
                        if (evtId.Id == EventId::Event_RollOver || evtId.Id == EventId::Event_RollOut)
                        {
                            mouseEvent->Bubbles = false;
                        }
                        else
                        {
                            mouseEvent->Bubbles = true;
                        }
                        mouseEvent->Cancelable = false;
                        mouseEvent->AltKey = evtId.KeysState.IsAltPressed();
                        mouseEvent->CtrlKey = evtId.KeysState.IsCtrlPressed();
                        mouseEvent->ShiftKey = evtId.KeysState.IsShiftPressed();
                        mouseEvent->Delta = evtId.MouseWheelDelta;

                        if (vm.ExtensionsEnabled)
                        {
                            Instances::fl_gfx::MouseEventEx* extended = static_cast<Instances::fl_gfx::MouseEventEx*>(mouseEvent.GetPtr());
                            extended->SetMouseIdx(evtId.MouseIndex);
                            extended->SetNestingIdx(evtId.RollOverCnt);
                            extended->SetButtonIdx(evtId.ButtonId);
                        }

                        const MouseState* state = static_cast<ASVM&>(GetVM()).GetMovieImpl()->GetMouseState(evtId.MouseIndex);
                        mouseEvent->SetStageCoords(state->GetLastPosition());

                        // entering or leaving an object reports the buttons as they were before this event
                        if (evtId.Id == EventId::Event_RollOver || evtId.Id == EventId::Event_RollOut ||
                            evtId.Id == EventId::Event_MouseOver || evtId.Id == EventId::Event_MouseOut)
                        {
                            mouseEvent->ButtonsMask = state->GetPrevButtonsState();
                        }
                        else
                        {
                            mouseEvent->ButtonsMask = state->GetButtonsState();
                        }

                        return mouseEvent;
                    }
                }
            }
        }
    }
}
}   // namespace f4m_14221fad0
