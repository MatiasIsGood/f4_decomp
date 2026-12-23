// src/f4staging/f4blk_1420b0000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1420ba0e0
namespace f4m_1420ba0e0 {
// src: PC_PDB_2019 0x1420ba0e0 (function name, parameter names, the locals evt and params)
// src: PDB 1.10.155 (class, struct, enumeration, member, method and enumerator names, layouts and template arguments of the stand-in types)
namespace Scaleform
{
    // src: PDB 1.10.155 (class, the reference count of the host's non-thread-safe objects)
    class RefCountNTSImpl
    {
    public:
        virtual ~RefCountNTSImpl();

    protected:
        mutable int RefCount;
    };

    // src: PDB 1.10.155 (class and its first slots)
    class MemoryHeap
    {
    public:
        virtual ~MemoryHeap();
        virtual void CreateArena(size_t, void*) = 0;
        virtual void DestroyArena(size_t) = 0;
        virtual bool ArenaIsEmpty(size_t) = 0;
        virtual MemoryHeap* CreateHeap(const char*, const void*) = 0;
        virtual void SetLimitHandler(void*) = 0;
        virtual void SetLimit(size_t) = 0;
        virtual void AddRef() = 0;
        virtual void Release() = 0;
        virtual void* Alloc(size_t, const void*) = 0;
        virtual void* Alloc(size_t, size_t, const void*) = 0;
        virtual void* Realloc(void*, size_t) = 0;
        virtual void Free(void*) = 0;
    };

    extern MemoryHeap* DAT_146577eb0;   // Memory::pGlobalHeap (src: PDB 1.10.155)

    // src: PDB 1.10.155 (Free)
    class Memory
    {
    public:
        static void Free(void* memory) { DAT_146577eb0->Free(memory); }
    };

    // src: PDB 1.10.155 (class template and its delete operator)
    template <int Tag>
    class NewOverrideBase
    {
    public:
        static void operator delete(void* ptr) { Memory::Free(ptr); }
    };

    // src: PDB 1.10.155 (class template, members pObject and Owner, the member access)
    template <class T>
    class AutoPtr
    {
    public:
        T* operator->() const { return pObject; }

        T* pObject;
        bool Owner;
    };

    class String;

    namespace GFx
    {
        class ASStringManager;

        // src: PDB 1.10.155 (struct, members, AddRef)
        struct ASStringNode
        {
            void AddRef() { ++RefCount; }

            const char* pData;
            ASStringManager* pManager;
            ASStringNode* pLower;
            unsigned long RefCount;
            unsigned long HashFlags;
            unsigned int Size;
        };

        // src: PDB 1.10.155 (class, members EmptyStringNode and NullStringNode, GetNullStringNode)
        class ASStringManager
        {
        public:
            ASStringNode* GetNullStringNode() { return &NullStringNode; }

            unsigned char unknown000[0x40];
            ASStringNode EmptyStringNode;
            ASStringNode NullStringNode;
            unsigned char unknown090[0x10];
        };

        // src: PDB 1.10.155 (struct, member pNode)
        struct ASStringNodeHolder
        {
            ASStringNodeHolder(ASStringNode* node = 0) : pNode(node) {}

            ASStringNode* pNode;
        };

        // src: PDB 1.10.155 (class, base, GetNode, GetManager, IsNull)
        class ASConstString : protected ASStringNodeHolder
        {
        public:
            explicit ASConstString(ASStringNode* node) : ASStringNodeHolder(node) {}

            ASStringNode* GetNode() const { return pNode; }
            ASStringManager* GetManager() const { return pNode->pManager; }
            bool IsNull() const;
        };

        // src: PDB 1.10.155 (class, base)
        class ASString : public ASConstString
        {
        };

        // src: PC_PDB_2019 0x1420b4550 (function name; kept copy)
        // The null string is the manager's null node (the library defines it after the manager)
        inline bool ASConstString::IsNull() const
        {
            return pNode == GetManager()->GetNullStringNode();
        }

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
                return reinterpret_cast<const ASString&>(GetBuiltinNodeHolder(type));
            }

            ASStringNodeHolder Builtins[Count];
            ASStringManager* pStringManager;
            const char** pStaticStrings;
        };

        class EventId;

        // src: PDB 1.10.155 (classes, bases, the member pASRoot)
        class ASMovieRootBase
        {
        public:
            virtual ~ASMovieRootBase();
        };

        class DisplayObjectBase : public RefCountNTSImpl
        {
        public:
            unsigned char unknown010[0x10];
            ASMovieRootBase* pASRoot;
        };

        class DisplayObject : public DisplayObjectBase
        {
        };

        // src: PDB 1.10.155 (class, the focus-moved enumeration)
        enum FocusMovedType
        {
            GFx_FocusMovedByMouse = 1,
            GFx_FocusMovedByKeyboard = 2,
            GFx_FocusMovedByAS = 3
        };

        // src: PDB 1.10.155 (class, base, the focus-event enumeration)
        class InteractiveObject : public DisplayObject
        {
        public:
            enum FocusEventType
            {
                KillFocus = 0,
                SetFocus = 1
            };
        };

        // src: PDB 1.10.155 (class, the link-event enumeration)
        class TextField : public InteractiveObject
        {
        public:
            enum LinkEvent
            {
                Link_press = 0,
                Link_release = 1,
                Link_rollover = 2,
                Link_rollout = 3
            };
        };

        namespace Text
        {
            class StyleManager;
        }

        class AvmSpriteBase;
        class AvmButtonBase;
        class AvmTextFieldBase;
        class AvmDisplayObjContainerBase;
        class AvmInteractiveObjBase;

        // src: PDB 1.10.155 (class, the first twelve slots)
        class AvmDisplayObjBase
        {
        public:
            virtual ~AvmDisplayObjBase();
            virtual AvmInteractiveObjBase* ToAvmInteractiveObjBase() = 0;
            virtual AvmSpriteBase* ToAvmSpriteBase() = 0;
            virtual AvmButtonBase* ToAvmButttonBase() = 0;
            virtual AvmTextFieldBase* ToAvmTextFieldBase() = 0;
            virtual AvmDisplayObjContainerBase* ToAvmDispContainerBase() = 0;
            virtual const char* GetAbsolutePath(String*) const = 0;
            virtual bool HasEventHandler(const EventId&) const = 0;
            virtual bool OnEvent(const EventId&) = 0;
            virtual void OnEventLoad() = 0;
            virtual void OnEventUnload() = 0;
            virtual bool OnUnloading(bool) = 0;
        };

        // src: PDB 1.10.155 (class, base, the next ten slots)
        class AvmInteractiveObjBase : public AvmDisplayObjBase
        {
        public:
            virtual bool ActsAsButton() const = 0;
            virtual unsigned int GetCursorType() const = 0;
            virtual void CloneInternalData(const InteractiveObject*) = 0;
            virtual void CopyPhysicalProperties(const InteractiveObject*) = 0;
            virtual void OnFocus(InteractiveObject::FocusEventType, InteractiveObject*, unsigned int, FocusMovedType) = 0;
            virtual void OnGettingKeyboardFocus(unsigned int, FocusMovedType) = 0;
            virtual bool OnKeyEvent(const EventId&, int*) = 0;
            virtual bool OnLosingKeyboardFocus(InteractiveObject*, unsigned int, FocusMovedType) = 0;
            virtual bool IsFocusEnabled(FocusMovedType) const = 0;
            virtual bool IsTabable() const = 0;
        };

        // src: PDB 1.10.155 (class, base, the next eleven slots)
        class AvmTextFieldBase : public AvmInteractiveObjBase
        {
        public:
            virtual const Text::StyleManager* GetStyleSheet() const = 0;
            virtual bool HasStyleSheet() const = 0;
            virtual void NotifyChanged() = 0;
            virtual void OnLinkEventEx(TextField::LinkEvent, unsigned int, unsigned int);
            virtual bool OnMouseEvent(const EventId&) = 0;
            virtual bool OnCharEvent(wchar_t, unsigned int) = 0;
            virtual void OnScroll() = 0;
            virtual bool OnEditorInsertingText(unsigned __int64, unsigned __int64, const wchar_t*, unsigned int) = 0;
            virtual bool OnEditorRemovingText(unsigned __int64, unsigned __int64, unsigned int) = 0;
            virtual bool UpdateTextFromVariable() = 0;
            virtual void UpdateVariable() = 0;
        };

        // src: PDB 1.10.155 (class, vfptr)
        class AvmDisplayObjContainerBase
        {
        public:
            virtual ~AvmDisplayObjContainerBase();
        };

        namespace AS3
        {
            template <int Id>
            class RefCountCollector;

            // src: PDB 1.10.155 (class template, base, member RefCount, the first slots, AddRef, Release, ReleaseInternal);
            // the reference count is the low 22 bits, the state bits are 28 to 30 and the to-be-finalized flag is
            // 0x400000 (literals, the PDB lacks the enumerators); the collector links before it are one gap
            template <int Id>
            class RefCountBaseGC : public NewOverrideBase<Id>
            {
            public:
                enum States
                {
                    State_InUse,
                    State_InCycle,
                    State_Garbage,
                    State_Root,
                    State_Removed,
                    State_TempInUse
                };

                virtual void ForEachChild_GC(RefCountCollector<Id>*, void (*)(RefCountCollector<Id>*, const RefCountBaseGC<Id>**)) const = 0;
                virtual ~RefCountBaseGC();
                virtual void Finalize_GC();

                void AddRef() const
                {
                    Increment();
                    SetState(State_InUse);
                    RefCount &= ~0x400000u;
                }

                void Release() const;

            private:
                bool IsRefCntZero() const { return (RefCount & 0x3fffffu) == 0; }
                void Increment() const { ++RefCount; }
                unsigned Decrement() const { return --RefCount & 0x3fffffu; }
                void ReleaseInternal() const;
                void SetState(States newState) const { RefCount = (RefCount & ~(7u << 28)) | ((newState & 7u) << 28); }

                unsigned char unknown008[0x18];
                mutable unsigned long RefCount;
            };

            // src: PDB 1.10.155 (Release); defined after its class, as the library's header does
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

            // src: PDB 1.10.155 (class template, member pObject, the assignment from a pointer, the conversion to a
            // pointer, the constructor and destructor); a pointer with its low bit set holds no reference
            template <class T>
            class SPtr
            {
            public:
                SPtr() : pObject(0) {}
                ~SPtr() { Release(); }

                SPtr& operator=(T* newObject)
                {
                    return SetPtr(newObject);
                }

                T* operator->() const { return pObject; }
                operator T*() const { return pObject; }

                SPtr& SetPtr(T* newPtr)
                {
                    if (newPtr != pObject)
                    {
                        if (newPtr)
                            newPtr->AddRef();
                        Release();
                        pObject = newPtr;
                    }
                    return *this;
                }

            private:
                void Release()
                {
                    if (pObject)
                    {
                        if (reinterpret_cast<unsigned __int64>(pObject) & 1)
                            pObject = reinterpret_cast<T*>(reinterpret_cast<unsigned __int64>(pObject) - 1);
                        else
                            pObject->Release();
                    }
                }

            public:
                T* pObject;
            };

            class Value;

            // src: PDB 1.10.155 (class, base, Construct, the other slots of the property access left unnamed by offset; the
            // members after the reference count are one gap)
            class Object : public GASRefCountBase
            {
            public:
                virtual void unknown018();
                virtual void unknown020();
                virtual void unknown028();
                virtual void unknown030();
                virtual void unknown038();
                virtual void unknown040();
                virtual void unknown048();
                virtual void unknown050();
                virtual void unknown058();
                virtual void Construct(Value&, unsigned int, const Value*, bool) = 0;
                virtual void unknown068();
                virtual void unknown070();
                virtual void unknown078();
                virtual void unknown080();
                virtual void unknown088();
                virtual void unknown090();
                virtual void unknown098();

                unsigned char unknown028_[0x18];
            };

            // src: PDB 1.10.155 (class, base)
            class Class : public Object
            {
            };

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
                    // src: PDB 1.10.155 (class, base, members Type, CurrentTarget, Target and Phase)
                    class Event : public fl::Object
                    {
                    public:
                        ASString Type;
                        SPtr<fl::Object> CurrentTarget;
                        SPtr<fl::Object> Target;
                        unsigned int Phase;
                    };

                    // src: PDB 1.10.155 (class, base, member Text, SetText)
                    class TextEvent : public Event
                    {
                    public:
                        void SetText(const wchar_t* ptext);

                        ASString Text;
                    };

                    // src: PDB 1.10.155 (class, members, WillTrigger, Dispatch)
                    class EventDispatcher : public fl::Object
                    {
                    public:
                        bool WillTrigger(const ASString& type, bool useCapture) const;
                        bool Dispatch(Event* evtObj, GFx::DisplayObject* dispObject);

                        unsigned char unknown040[0x18];
                    };
                }

                namespace fl_gfx
                {
                    // src: PDB 1.10.155 (class, base, members controllerIdx and buttonIdx)
                    class TextEventEx : public fl_events::TextEvent
                    {
                    public:
                        unsigned long controllerIdx;
                        unsigned long buttonIdx;
                    };
                }

                namespace fl_display
                {
                    // src: PDB 1.10.155 (classes, bases)
                    class DisplayObject : public fl_events::EventDispatcher
                    {
                    public:
                        unsigned char unknown058[0x18];
                    };
                }
            }

            // src: PDB 1.10.155 (class, base, members RefCount and pObject, Release): the proxy a weak value holds
            class WeakProxy : public NewOverrideBase<328>
            {
            public:
                void Release() const
                {
                    if (--RefCount == 0)
                        delete this;
                }

                mutable int RefCount;
                GASRefCountBase* pObject;
            };

            // src: PDB 1.10.155 (class, members Flags, Bonus and value, the constructors, the destructor, the kind
            // enumerators, GetKind, the release helpers)
            class Value
            {
            public:
                enum KindType
                {
                    kUndefined = 0,
                    kBoolean = 1,
                    kInt = 2,
                    kUInt = 3,
                    kNumber = 4,
                    kThunk = 5,
                    kMethodInd = 6,
                    kVTableInd = 7,
                    kInstanceTraits = 8,
                    kClassTraits = 9,
                    kString = 10,
                    kNamespace = 11,
                    kObject = 12,
                    kClass = 13,
                    kFunction = 14,
                    kThunkFunction = 15,
                    kThunkClosure = 16,
                    kVTableIndClosure = 17
                };

                Value() : Flags(0) {}
                Value(bool flag) : Flags(kBoolean), value(flag) {}
                Value(const ASString& v);

                ~Value() { Release(); }

                // the kind lives in the low five flag bits (a literal, the PDB lacks the mask enumerator)
                KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }

                static bool IsString(const KindType valueKind) { return valueKind == kString; }
                bool IsString() const { return IsString(GetKind()); }
                static bool IsObject(const KindType valueKind) { return valueKind > kNamespace && valueKind < kThunkClosure; }
                bool IsObject() const { return IsObject(GetKind()); }
                static bool IsUndefined(const KindType valueKind) { return valueKind == kUndefined; }
                bool IsUndefined() const { return IsUndefined(GetKind()); }
                bool IsNull() const { return (IsObject() || IsString()) && value.VS._1.VObj == 0; }
                bool IsNullOrUndefined() const { return IsUndefined() || IsNull(); }
                Object* GetObjectA() const { return value.VS._1.VObj; }

            private:
                // src: PDB 1.10.155 (union Extra, member pWeakProxy)
                union Extra
                {
                    Extra() : pWeakProxy(0) {}

                    WeakProxy* pWeakProxy;
                };

                // src: PDB 1.10.155 (unions V1U and V2U, struct VStruct, union VU with its constructors)
                union V1U
                {
                    ASStringNode* VStr;
                    Object* VObj;
                };

                union V2U
                {
                    Object* VObj;
                };

                struct VStruct
                {
                    V1U _1;
                    V2U _2;
                };

                union VU
                {
                    VU() {}
                    VU(bool flag) { VBool = flag; }
                    VU(ASStringNode* node) { VS._1.VStr = node; }

                    operator ASStringNode*() const { return VS._1.VStr; }

                    bool VBool;
                    double VNumber;
                    VStruct VS;
                };

            public:
                // the weak-reference bit is 0x200 (a literal, the PDB lacks the enumerator)
                static bool IsRefCounted(const KindType valueKind) { return valueKind > kClassTraits; }
                bool IsRefCounted() const { return IsRefCounted(GetKind()); }
                bool IsWeakRef() const { return (Flags & 0x200) != 0; }

            private:
                void SetKind(KindType newKind) { Flags = (Flags & ~0x1f) | static_cast<unsigned long>(newKind); }
                void SetWeakRef(bool isWeak) { Flags = (Flags & ~0x200) | (-static_cast<long>(isWeak) & 0x200); }

                void AddRefString() const { value.VS._1.VStr->AddRef(); }

                void ReleaseWeakRef();

                void ReleaseInternal();

                void Release()
                {
                    if (IsRefCounted())
                    {
                        if (IsWeakRef())
                            ReleaseWeakRef();
                        else
                            ReleaseInternal();
                    }
                }

                unsigned long Flags;
                Extra Bonus;
                VU value;
            };

            // src: PC_PDB_2019 0x142065bd0 (function name, parameter name)
            // @f4-second-body 0x142065bd0
            // A string value: a null string gives a null object, else the node's reference is taken
            // written after the Scaleform GFx 4.3 source
            Value::Value(const ASString& v)
                : Flags(kString)
                , value(v.GetNode())
            {
                if (v.IsNull())
                {
                    value = static_cast<ASStringNode*>(0);
                    SetKind(kObject);
                }
                else
                    AddRefString();
            }

            // src: PC_PDB_2019 0x1420c6b30 (function name)
            // @f4-second-body 0x1420c6b30
            // The weak proxy the value holds let go; the value becomes undefined
            void Value::ReleaseWeakRef()
            {
                Bonus.pWeakProxy->Release();

                Bonus.pWeakProxy = 0;
                value.VS._1.VObj = 0;
                value.VS._2.VObj = 0;

                SetWeakRef(false);
                SetKind(kUndefined);
            }

            // src: PDB 1.10.155 (class, members HandleException and ExceptionObj, IsException, IgnoreException; the members
            // between are gaps)
            class VM
            {
            public:
                bool IsException() const { return HandleException; }
                void IgnoreException() { HandleException = false; }

                unsigned char unknown000[0xa8];
                bool HandleException;
                unsigned char unknown0a9[0x227];
            };

            // src: PDB 1.10.155 (class, base, members TextEventClass, TextEventExClass and ExtensionsEnabled,
            // ConstructInstance, _constructInstance)
            class ASVM : public VM
            {
            public:
                template <class T>
                bool ConstructInstance(SPtr<T>& pobj, Object* classObj, unsigned int argc, const Value* argv)
                {
                    return _constructInstance(reinterpret_cast<SPtr<Object>&>(pobj), classObj, argc, argv);
                }

            private:
                bool _constructInstance(SPtr<Object>& pobj, Object* classObj, unsigned int argc, const Value* argv);

            public:
                unsigned char unknown2d0[0x78];
                SPtr<Class> TextEventClass;
                SPtr<Class> TextEventExClass;
                unsigned char unknown358[0x68];
                bool ExtensionsEnabled;
                unsigned char unknown3c1[7];
            };

            // src: PC_PDB_2019 0x1420dbef0 (function name, parameter names, the local v)
            // @f4-second-body 0x1420dbef0
            bool ASVM::_constructInstance(SPtr<Object>& pobj, Object* classObj, unsigned int argc, const Value* argv)
            {
                Value v;
                classObj->Construct(v, argc, argv, true);

                if (!IsException() && !v.IsNullOrUndefined())
                {
                    pobj = v.GetObjectA();
                    return true;
                }

                pobj = 0;

                if (IsException())
                    IgnoreException();

                return false;
            }

            // src: PDB 1.10.155 (enumeration and the enumerator the lookup uses)
            enum BuiltinType
            {
                AS3Builtin_textInput = 62
            };

            // src: PDB 1.10.155 (class, base)
            class StringManager : public ASStringBuiltinManagerT<BuiltinType, 65>
            {
            };

            // src: PDB 1.10.155 (class, base, members pAVM and BuiltinsMgr, GetBuiltinsMgr; the members between are gaps)
            class MovieRoot : public ASMovieRootBase
            {
            public:
                const StringManager& GetBuiltinsMgr() const { return BuiltinsMgr; }

                unsigned char unknown008[0x40];
                AutoPtr<ASVM> pAVM;
                unsigned char unknown058[0x108];
                StringManager BuiltinsMgr;
            };

            // src: PDB 1.10.155 (class, bases, members pAS3CollectiblePtr, pAS3RawPtr, pDispObj, pClassName, AppDomain and
            // Flags, GetAS3Root, GetAS3Obj)
            class AvmDisplayObj : public AvmDisplayObjBase, public NewOverrideBase<323>
            {
            public:
                MovieRoot* GetAS3Root() const;

                // the script object of the display object; a pointer with its low bit set is read without it
                Instances::fl_display::DisplayObject* GetAS3Obj() const;

                SPtr<Instances::fl_display::DisplayObject> pAS3CollectiblePtr;
                Instances::fl_display::DisplayObject* pAS3RawPtr;
                GFx::DisplayObject* pDispObj;
                const char* pClassName;
                void* AppDomain;
                unsigned char Flags;
            };

            // src: PC_PDB_2019 0x1420a0940 (function name)
            // @f4-second-body 0x1420a0940
            MovieRoot* AvmDisplayObj::GetAS3Root() const
            {
                return static_cast<MovieRoot*>(pDispObj->pASRoot);
            }

            // src: PDB 1.10.155 (GetAS3Obj); the library declares it force-inlined and defines it after the class,
            // written as the plain keyword
            __forceinline Instances::fl_display::DisplayObject* AvmDisplayObj::GetAS3Obj() const
            {
                union
                {
                    unsigned __int64 bits;
                    Instances::fl_display::DisplayObject* ptr;
                } holder;

                holder.ptr = pAS3RawPtr ? pAS3RawPtr : pAS3CollectiblePtr.pObject;

                if (holder.bits & 1)
                    holder.bits -= 1;

                return holder.ptr;
            }

            // src: PDB 1.10.155 (class, base)
            class AvmInteractiveObj : public AvmDisplayObj
            {
            public:
                unsigned char unknown038[0x10];
            };

            // src: PDB 1.10.155 (class, bases)
            class AvmTextField : public AvmInteractiveObj, public AvmTextFieldBase
            {
            public:
                virtual bool OnEditorInsertingText(unsigned __int64 pos, unsigned __int64 len, const wchar_t* wstr, unsigned int controllerIdx);
            };

            // src: PC_PDB_2019 0x1420ba0e0 (function name, parameter names, the locals evt and params)
            // written after the Scaleform GFx 4.3 source
            bool AvmTextField::OnEditorInsertingText(unsigned __int64 pos, unsigned __int64 len, const wchar_t* wstr, unsigned int controllerIdx)
            {
                bool dispatched = true;
                MovieRoot* movieRoot = GetAS3Root();
                Instances::fl_display::DisplayObject* scriptObj = GetAS3Obj();

                if (scriptObj)
                {
                    const ASString& eventName = movieRoot->GetBuiltinsMgr().GetBuiltin(AS3Builtin_textInput);

                    if (scriptObj->WillTrigger(eventName, false) || scriptObj->WillTrigger(eventName, true))
                    {
                        SPtr<Instances::fl_events::TextEvent> evt;
                        Value params[3] = { Value(eventName), Value(true), Value(true) };

                        ASVM* avm = GetAS3Root()->pAVM.pObject;
                        avm->ConstructInstance(evt, avm->ExtensionsEnabled ? avm->TextEventExClass : avm->TextEventClass, 3, params);

                        evt->Target = scriptObj;
                        evt->SetText(wstr);

                        if (avm->ExtensionsEnabled)
                            static_cast<Instances::fl_gfx::TextEventEx*>(evt.pObject)->controllerIdx = controllerIdx;

                        dispatched = scriptObj->Dispatch(evt, pDispObj);
                    }
                }

                return dispatched;
            }
        }
    }
}
}   // namespace f4m_1420ba0e0
