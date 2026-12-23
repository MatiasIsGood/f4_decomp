// src/f4staging/f4blk_142220000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142221250
namespace f4m_142221250 {
// src: PC_PDB_2019 0x142221250 (function name, class names)
// src: PDB 1.10.155 (member, parameter, local and helper names, layouts, base classes, template arguments, virtual slots)
namespace Scaleform
{
    // src: PDB 1.10.155 (Release)
    class RefCountImpl
    {
    public:
        void FUN_14210ec90();   // RefCountImpl::Release (src: PDB 1.10.155)
    };

    template <class T> class Ptr;

    namespace GFx
    {
        // src: PDB 1.10.155 (member, ToCStr)
        struct ASStringNode
        {
            const char* pData;
        };

        // src: PDB 1.10.155 (member)
        struct ASStringNodeHolder
        {
            ASStringNode* pNode;
        };

        // src: PDB 1.10.155 (base, ToCStr)
        class ASConstString : protected ASStringNodeHolder
        {
        public:
            const char* ToCStr() const { return pNode->pData; }
        };

        class ASString : public ASConstString
        {
        };

        class LogState;

        template <class Owner>
        class LogBase;

        // src: PDB 1.10.155 (base)
        class State : public RefCountImpl
        {
        public:
            uint8_t unknown000[0x18];
        };

        // src: PDB 1.10.155 (LogScriptError)
        template <>
        class LogBase<LogState>
        {
        public:
            void LogScriptError(const char* format, ...) const;

            uint8_t unknown000[0x10];
        };

        // src: PDB 1.10.155 (bases)
        class LogState : public State, public LogBase<LogState>
        {
        };
    }

    // src: PDB 1.10.155 (member, destructor, conversion)
    template <>
    class Ptr<GFx::LogState>
    {
    public:
        ~Ptr()
        {
            if (pObject)
            {
                pObject->FUN_14210ec90();
            }
        }

        operator GFx::LogState*() const { return pObject; }

        GFx::LogState* pObject;
    };

    namespace GFx
    {
        // src: PDB 1.10.155 (GetLogState)
        class StateBag
        {
        public:
            Ptr<LogState> GetLogState() const;

            uint8_t unknown000[0x10];
        };

        class Movie;

        template <class Owner, int HeapId>
        class RefCountBase;

        // src: PDB 1.10.155 (base)
        template <>
        class RefCountBase<Movie, 327> : public RefCountImpl
        {
        public:
            uint8_t unknown000[0x10];
        };

        // src: PDB 1.10.155 (bases)
        class Movie : public RefCountBase<Movie, 327>, public StateBag
        {
        };

        // src: PDB 1.10.155 (base)
        class MovieImpl : public Movie
        {
        };

        // src: PDB 1.10.155 (member, Flags, SetExecutionAborted)
        class DisplayObject
        {
        public:
            // 0x20: execution stopped by a script exception
            void SetExecutionAborted() { Flags |= 0x20; }

            uint8_t unknown000[0x88];
            unsigned short Flags;
        };

        namespace AS3
        {
            class Class;

            // src: PDB 1.10.155 (member, IsException)
            class VM
            {
            public:
                bool IsException() const { return HandleException; }

                uint8_t unknown000[0xa8];
                bool HandleException;
                uint8_t unknown0a9[0x227];
            };

            // src: PDB 1.10.155 (member, GetVM)
            class Traits
            {
            public:
                VM& GetVM() const { return *pVM; }
                Class& FUN_1420a3b70();   // Traits::GetConstructor (src: PDB 1.10.155)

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

            template <int Id> class RefCountBaseGC;

            // src: PDB 1.10.155 (slots, member, IsRefCntZero, Decrement, Release, ReleaseInternal)
            template <>
            class RefCountBaseGC<328>
            {
            public:
                virtual void unknown000();
                virtual ~RefCountBaseGC();
                virtual void unknown010();

                bool IsRefCntZero() const { return (RefCount & 0x3fffff) == 0; }
                unsigned int Decrement() const { return --RefCount; }

                void Release() const
                {
                    if (IsRefCntZero())
                    {
                        return;
                    }
                    Decrement();
                    ReleaseInternal();
                }

                uint8_t unknown008[0x18];
                mutable unsigned long RefCount;

            private:
                void ReleaseInternal() const;
            };

            class GASRefCountBase : public RefCountBaseGC<328>
            {
            };

            // src: PDB 1.10.155 (base, member, GetTraits, GetVM, GetClass)
            class Object : public GASRefCountBase
            {
            public:
                Traits& GetTraits() const { return *pTraits; }
                VM& GetVM() const { return GetTraits().GetVM(); }
                Class& GetClass() const { return GetTraits().FUN_1420a3b70(); }

                SPtr<Traits> pTraits;
                uint8_t unknown030[0x10];
            };

            class Class : public Object
            {
            };

            // src: PDB 1.10.155 (member, GetMovieImpl, GetLogState)
            class MovieRoot
            {
            public:
                MovieImpl* GetMovieImpl() const { return pMovieImpl; }
                LogState* GetLogState() const { return GetMovieImpl()->GetLogState(); }

                uint8_t unknown000[0x10];
                MovieImpl* pMovieImpl;
            };

            // src: PDB 1.10.155 (base, member, GetLogState)
            class ASVM : public VM
            {
            public:
                LogState* GetLogState() const { return pMovieRoot->GetLogState(); }

                MovieRoot* pMovieRoot;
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
                    // src: PDB 1.10.155 (base, members, IsDefaultPrevented)
                    class Event : public fl::Object
                    {
                    public:
                        bool IsDefaultPrevented() const { return DefaultPrevented; }

                        ASString Type;
                        SPtr<fl::Object> CurrentTarget;
                        SPtr<fl::Object> Target;
                        unsigned int Phase;
                        bool Bubbles : 1;
                        bool Cancelable : 1;
                        bool DefaultPrevented : 1;
                        bool PropagationStopped : 1;
                        bool ImmPropagationStopped : 1;
                        bool WasDispatched : 1;
                    };
                }
            }

            // src: PDB 1.10.155 (member, destructor, operator->, conversion)
            template <>
            class SPtr<Instances::fl_events::Event>
            {
            public:
                // a pointer with its lowest bit set is not counted
                ~SPtr()
                {
                    if (pObject)
                    {
                        if (reinterpret_cast<unsigned __int64>(pObject) & 1)
                        {
                            pObject = reinterpret_cast<Instances::fl_events::Event*>(
                                reinterpret_cast<unsigned __int64>(pObject) - 1);
                        }
                        else
                        {
                            pObject->Release();
                        }
                    }
                }

                Instances::fl_events::Event* operator->() const { return pObject; }
                operator Instances::fl_events::Event*() const { return pObject; }

                Instances::fl_events::Event* pObject;
            };

            namespace Classes
            {
                namespace fl_events
                {
                    // src: PDB 1.10.155 (base, CreateEventObject)
                    class EventDispatcher : public Class
                    {
                    public:
                        SPtr<Instances::fl_events::Event> CreateEventObject(const ASString& type, bool bubbles,
                                                                           bool cancelable);
                    };
                }
            }

            namespace Instances
            {
                namespace fl_events
                {
                    // src: PDB 1.10.155 (base, members, DispatchSingleEvent, DispatchToTarget)
                    class EventDispatcher : public fl::Object
                    {
                    public:
                        bool DispatchToTarget(const ASString& type, fl::Object* target, bool useCapture,
                                              DisplayObject* dispObject);

                        VM& VMRef;
                        void* pImpl;

                    protected:
                        bool DispatchSingleEvent(Event* evtObj, bool useCapture);
                    };

                    bool EventDispatcher::DispatchToTarget(const ASString& type, fl::Object* target, bool useCapture,
                                                           DisplayObject* dispObject)
                    {
                        // nobody listens yet
                        if (!pImpl)
                        {
                            return true;
                        }

                        // a pending exception blocks dispatching; say so in the log
                        if (GetVM().IsException())
                        {
                            ASVM& machine = static_cast<ASVM&>(GetVM());
                            if (machine.GetLogState())
                            {
                                machine.GetLogState()->LogScriptError("Can't dispatch '%s' - exception is not cleared",
                                                                 type.ToCStr());
                            }
                            return true;
                        }

                        Classes::fl_events::EventDispatcher& dispatcherClass =
                            static_cast<Classes::fl_events::EventDispatcher&>(GetClass());
                        SPtr<Event> evtObj = dispatcherClass.CreateEventObject(type, false, false);
                        evtObj->Target = target;
                        evtObj->CurrentTarget = target;
                        if (!DispatchSingleEvent(evtObj, useCapture) && dispObject)
                        {
                            dispObject->SetExecutionAborted();
                        }
                        return !evtObj->IsDefaultPrevented();
                    }
                }
            }
        }
    }
}
}   // namespace f4m_142221250
