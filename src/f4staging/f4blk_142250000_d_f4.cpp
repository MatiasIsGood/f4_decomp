// src/f4staging/f4blk_142250000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14225d810
namespace f4m_14225d810 {
// src: PC_PDB_2019 0x14225d810 (function name, class names)
// src: PDB 1.10.155 (member, parameter, local and helper names, layouts, base classes, virtual slots, enum values)
namespace Scaleform
{
    // src: PDB 1.10.155 (member, operator->)
    template <class T>
    class Ptr
    {
    public:
        T* operator->() const { return pObject; }

        T* pObject;
    };

    namespace Render
    {
        // src: PDB 1.10.155 (members, constructors, copy assignment)
        template <class T>
        class Point
        {
        public:
            Point() {}
            Point(T px, T py) : x(px), y(py) {}
            Point(const Point<T>& other) : x(other.x), y(other.y) {}

            const Point<T>& operator=(const Point<T>& other)
            {
                x = other.x;
                y = other.y;
                return *this;
            }

            T x;
            T y;
        };

        // the header's unit conversions: twenty twips to the pixel
        template <class T>
        T PixelsToTwips(T value)
        {
            return T(value * T(20.));
        }

        template <class T>
        T TwipsToPixels(T value);

        template <>
        inline float TwipsToPixels(float value)
        {
            return value * 0.05f;
        }
    }

    namespace GFx
    {
        // src: PDB 1.10.155 (GlobalToLocal)
        class DisplayObjectBase
        {
        public:
            Render::Point<float> GlobalToLocal(const Render::Point<float>& pos) const;
        };

        // src: PDB 1.10.155 (base)
        class DisplayObject : public DisplayObjectBase
        {
        };

        namespace AS3
        {
            class Object;
            class VM;
            class WeakProxy;

            // src: PDB 1.10.155 (members, constructors, destructor, GetObject, release helpers, enum values)
            class Value
            {
            public:
                enum KindType
                {
                    kUndefined = 0,
                    kNumber = 4,
                    kClassTraits = 9
                };

                // src: PDB 1.10.155 (one member)
                union Extra
                {
                    Extra() : pWeakProxy(0) {}

                    WeakProxy* pWeakProxy;
                };

                // src: PDB 1.10.155 (used member plus a gap at the union's size)
                union V1U
                {
                    Object* VObj;
                    uint64_t unknown000[0x1];
                };

                // src: PDB 1.10.155 (_1; _2 unused, kept as an offset gap)
                struct VStruct
                {
                    V1U _1;
                    uint64_t unknown008[0x1];
                };

                // src: PDB 1.10.155 (used members plus a gap at the union's size)
                union VU
                {
                    VU() {}
                    VU(double number) { VNumber = number; }

                    double VNumber;
                    VStruct VS;
                    uint64_t unknown000[0x2];
                };

                Value() : Flags(kUndefined) {}
                explicit Value(double number) : Flags(kNumber), value(number) {}
                ~Value() { Release(); }

                Object* GetObject() const { return value.VS._1.VObj; }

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
                VU value;

            private:
                void ReleaseWeakRef();
            };

            // src: PDB 1.10.155 (member, operator->, operator=, SetPtr)
            template <class T>
            class SPtr
            {
            public:
                SPtr<T>& operator=(T* object) { return SetPtr(object); }
                T* operator->() const { return pObject; }

                SPtr<T>& SetPtr(T* object);

                T* pObject;
            };

            // src: PDB 1.10.155 (slots 0-12; slot 1 the destructor)
            class Class
            {
            public:
                virtual void ForEachChild_GC();
                virtual ~Class();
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
                virtual void Construct(Value& out, unsigned int count, const Value* args, bool external);
            };

            // src: PDB 1.10.155 (member at 0x390)
            class VM
            {
            };

            class ASVM : public VM
            {
            public:
                uint8_t unknown000[0x390];
                SPtr<Class> PointClass;
            };

            // src: PDB 1.10.155 (member at 0x80, GetVM)
            class Traits
            {
            public:
                VM& GetVM() const { return *pVM; }

                uint8_t unknown000[0x80];
                VM* pVM;
            };

            // src: PDB 1.10.155 (member at 0x28, GetTraits, GetVM)
            class Object
            {
            public:
                Traits& GetTraits() const { return *pTraits.pObject; }
                VM& GetVM() const { return GetTraits().GetVM(); }

                uint8_t unknown000[0x28];
                SPtr<Traits> pTraits;
                uint8_t unknown030[0x10];
            };

            namespace Instances
            {
                namespace fl_geom
                {
                    // src: PDB 1.10.155 (base, members)
                    class Point : public Object
                    {
                    public:
                        double GetX() const { return x; }
                        double GetY() const { return y; }

                        double x;
                        double y;
                    };
                }

                namespace fl_display
                {
                    // src: PDB 1.10.155 (base size, member at 0x60, globalToLocal)
                    class DisplayObject : public Object
                    {
                    public:
                        void globalToLocal(SPtr<fl_geom::Point>& result, fl_geom::Point* point);

                        uint8_t unknown040[0x20];
                        Ptr<GFx::DisplayObject> pDispObj;
                    };

                    // the point is taken from stage pixels to twips, mapped into this object's space, and returned as
                    // a new geometry point in pixels
                    void DisplayObject::globalToLocal(SPtr<fl_geom::Point>& result, fl_geom::Point* point)
                    {
                        Render::Point<float> ptIn((float)Render::PixelsToTwips(point->GetX()),
                                                  (float)Render::PixelsToTwips(point->GetY()));
                        Render::Point<float> local;
                        local = pDispObj->GlobalToLocal(ptIn);
                        Value params[] = {Value((double)Render::TwipsToPixels(local.x)),
                                          Value((double)Render::TwipsToPixels(local.y))};
                        Value r;
                        static_cast<ASVM&>(GetVM()).PointClass->Construct(r, 2, params, true);
                        result = static_cast<fl_geom::Point*>(r.GetObject());
                    }
                }
            }
        }
    }
}
}   // namespace f4m_14225d810

// @f4 0x14225daf0
namespace f4m_14225daf0 {
// src: PC_PDB_2019 0x14225daf0 (function name, class names)
// src: PDB 1.10.155 (members, parameter, local and helper names, layouts, base classes, virtual slots, enum values)
namespace Scaleform
{
    // src: PDB 1.10.155 (member, operator->)
    template <class T>
    class Ptr
    {
    public:
        T* operator->() const { return pObject; }

        T* pObject;
    };

    namespace GFx
    {
        // src: PDB 1.10.155 (enum values)
        enum PlayState
        {
            State_Playing = 0,
            State_Stopped = 1
        };

        // src: PDB 1.10.155 (members)
        struct ASStringNode
        {
            void Release()
            {
                if (--RefCount == 0)
                {
                    ReleaseNode();
                }
            }
            void ReleaseNode();

            uint8_t unknown000[0x18];
            unsigned long RefCount;
        };

        // src: PDB 1.10.155 (member, destructor)
        class ASString
        {
        public:
            ~ASString() { pNode->Release(); }

            ASStringNode* pNode;
        };

        // src: PDB 1.10.155 (SceneInfo)
        class MovieDataDef
        {
        public:
            struct SceneInfo;
        };

        class Sprite;

        // src: PDB 1.10.155 (virtual slots 107, 110 and 114, CharToSprite_Unsafe)
        class DisplayObject
        {
        public:
            virtual ~DisplayObject();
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
            virtual void unknown2c0();
            virtual void unknown2c8();
            virtual void unknown2d0();
            virtual void unknown2d8();
            virtual void unknown2e0();
            virtual void unknown2e8();
            virtual void unknown2f0();
            virtual void unknown2f8();
            virtual void unknown300();
            virtual void unknown308();
            virtual void unknown310();
            virtual void unknown318();
            virtual void unknown320();
            virtual void unknown328();
            virtual void unknown330();
            virtual void unknown338();
            virtual void unknown340();
            virtual void unknown348();
            virtual void unknown350();
            virtual unsigned int GetCurrentFrame() const;
            virtual void unknown360();
            virtual void unknown368();
            virtual void GotoFrame(unsigned int frame);
            virtual void unknown378();
            virtual void unknown380();
            virtual void unknown388();
            virtual void SetPlayState(PlayState state);

            Sprite* CharToSprite_Unsafe();
        };

        class Sprite : public DisplayObject
        {
        };

        inline Sprite* DisplayObject::CharToSprite_Unsafe()
        {
            return static_cast<Sprite*>(this);
        }

        namespace AS3
        {
            class MovieRoot;

            // src: PDB 1.10.155 (member, operator bool)
            class CheckResult
            {
            public:
                operator bool() const { return Result; }

                bool Result;
            };

            // src: PDB 1.10.155 (member, kString, GetKind, IsString, Convert2UInt32)
            class Value
            {
            public:
                enum KindType
                {
                    kString = 10
                };

                // the low five bits of Flags hold the kind
                KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }
                static bool IsString(const KindType tag) { return tag == kString; }
                bool IsString() const { return IsString(GetKind()); }
                CheckResult Convert2UInt32(unsigned long& result) const;

                unsigned long Flags;
                uint8_t unknown004[0x1c];
            };

            // src: PDB 1.10.155 (ErrorID value, Error with its members and constructor, ThrowArgumentError)
            class VM
            {
            public:
                enum ErrorID
                {
                    eFrameLabelNotFoundInScene = 0x83d
                };

                class Error
                {
                public:
                    Error(ErrorID id, VM& vm);

                    ErrorID ID;
                    ASString Message;
                };

                void FUN_1420d83e0(const Error& error);   // VM::ThrowArgumentError (src: PDB 1.10.155)
            };

            // src: PDB 1.10.155 (base, member, GetMovieRoot)
            class ASVM : public VM
            {
            public:
                MovieRoot* GetMovieRoot() const { return pMovieRoot; }

                uint8_t unknown000[0x2d0];
                MovieRoot* pMovieRoot;
            };

            // src: PDB 1.10.155 (ActionLevel values, member, flag helpers, action queue calls)
            class MovieRoot
            {
            public:
                enum ActionLevel
                {
                    AL_Highest = 0,
                    AL_High = 1,
                    AL_Frame = 3
                };

                // bit 0 of Flags: inside a goto frame
                bool IsInsideGotoFrameFlagSet() const { return (Flags & 1) != 0; }
                void SetInsideGotoFrameFlag(bool entering = true)
                {
                    if (entering)
                    {
                        Flags |= 1;
                    }
                    else
                    {
                        Flags &= ~1;
                    }
                }
                void ClearInsideGotoFrameFlag() { SetInsideGotoFrameFlag(false); }

                void RemoveActionQueueEntriesFor(ActionLevel lvl, DisplayObject* obj);
                void QueueFrameActions();
                void ExecuteActionQueue(ActionLevel lvl);

                uint8_t unknown000[0x470];
                unsigned char Flags;
            };

            // src: PDB 1.10.155 (member, GetVM)
            class Traits
            {
            public:
                VM& GetVM() const { return *pVM; }

                uint8_t unknown000[0x80];
                VM* pVM;
            };

            // src: PDB 1.10.155 (member, GetTraits, GetVM)
            class Object
            {
            public:
                Traits& GetTraits() const { return *pTraits; }
                VM& GetVM() const { return GetTraits().GetVM(); }

                uint8_t unknown000[0x28];
                Traits* pTraits;
                uint8_t unknown030[0x30];
            };

            namespace Instances
            {
                namespace fl_display
                {
                    // src: PDB 1.10.155 (base, member)
                    class DisplayObject : public Object
                    {
                    public:
                        Ptr<GFx::DisplayObject> pDispObj;
                        uint8_t unknown068[0x18];
                    };

                    // src: PDB 1.10.155 (base, gotoAndStop, GetSceneInfo, GetLabeledFrame)
                    class MovieClip : public DisplayObject
                    {
                    public:
                        void gotoAndStop(const Value& result, const Value& frame, const Value& scene);

                    protected:
                        const MovieDataDef::SceneInfo* GetSceneInfo(unsigned int frame) const;
                        bool GetLabeledFrame(Sprite* sprite, const Value& frame, const Value& scene, unsigned int* found);
                    };

                    void MovieClip::gotoAndStop(const Value& result, const Value& frame, const Value& scene)
                    {
                        Sprite* sprite = pDispObj->CharToSprite_Unsafe();

                        unsigned int targetFrame;
                        if (frame.IsString())
                        {
                            if (!GetLabeledFrame(sprite, frame, scene, &targetFrame))
                            {
                                GetSceneInfo(sprite->GetCurrentFrame());
                                GetVM().FUN_1420d83e0(VM::Error(VM::eFrameLabelNotFoundInScene, GetVM()));
                                return;
                            }
                        }
                        else
                        {
                            unsigned long r;
                            if (!frame.Convert2UInt32(r))
                            {
                                return;
                            }
                            targetFrame = r - 1;
                        }

                        ASVM& machine = static_cast<ASVM&>(GetVM());
                        if (targetFrame != sprite->GetCurrentFrame())
                        {
                            // drop the frame actions already queued for this clip
                            machine.GetMovieRoot()->RemoveActionQueueEntriesFor(MovieRoot::AL_Frame, pDispObj.pObject);
                            sprite->GotoFrame(targetFrame);
                        }
                        sprite->SetPlayState(State_Stopped);

                        machine.GetMovieRoot()->QueueFrameActions();

                        // a nested goto leaves the queued actions to the outer one
                        if (!machine.GetMovieRoot()->IsInsideGotoFrameFlagSet())
                        {
                            machine.GetMovieRoot()->SetInsideGotoFrameFlag();
                            machine.GetMovieRoot()->ExecuteActionQueue(MovieRoot::AL_Highest);
                            machine.GetMovieRoot()->ExecuteActionQueue(MovieRoot::AL_High);
                            machine.GetMovieRoot()->ExecuteActionQueue(MovieRoot::AL_Frame);
                            machine.GetMovieRoot()->ClearInsideGotoFrameFlag();
                        }
                    }
                }
            }
        }
    }
}
}   // namespace f4m_14225daf0
