// src/f4staging/f4blk_1420b0000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1420bc060
namespace f4m_1420bc060 {
// src: PC_PDB_2019 0x1420bc060 (function name, parameter names, the locals ptextFmt, evtEx and params)
// src: PDB 1.10.155 (class, struct, union, enumeration, member, method and enumerator names, layouts and template arguments of the stand-in types)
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

    // src: PDB 1.10.155 (class, the reference count with its virtual destructor)
    class RefCountImplCore
    {
    public:
        virtual ~RefCountImplCore();

    protected:
        volatile int RefCount;
    };

    // src: PDB 1.10.155 (class, base, AddRef, Release)
    class RefCountImpl : public RefCountImplCore
    {
    public:
        void AddRef();
        void Release();
    };

    // src: PDB 1.10.155 (class template, base)
    template <class ParentT, int StatTag>
    class RefCountBaseStatImpl : public ParentT
    {
    };

    // src: PDB 1.10.155 (class template, base)
    template <class Subject, int StatTag>
    class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, StatTag>
    {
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

    // src: PDB 1.10.155 (class template, members pObject and Owner, GetPtr)
    template <class Owned>
    class AutoPtr
    {
    public:
        Owned* GetPtr() const { return pObject; }

        Owned* pObject;
        bool Owner;
    };

    // src: PDB 1.10.155 (class template, member pObject, the member access)
    template <class Held>
    class Ptr
    {
    protected:
        Held* pObject;

    public:
        __forceinline Held* operator->() const { return pObject; }
    };

    template <class Picked>
    class Pickable;

    // src: PDB 1.10.155 (class, struct DataDesc, the member union, GetData, the conversion to a C string, GetLength,
    // the heap type enumeration)
    class String
    {
    public:
        struct DataDesc
        {
            unsigned __int64 Size;
            volatile long RefCount;
            char Data[1];
        };

        enum HeapType
        {
            HT_Global = 0,
            HT_Local = 1,
            HT_Dynamic = 2,
            HT_Mask = 3
        };

        operator const char*() const { return GetData()->Data; }
        unsigned __int64 GetLength() const;

    private:
        typedef union
        {
            DataDesc* pData;
            unsigned __int64 HeapTypeBits;
        } DataDescUnion;

        // the descriptor with the heap type bits cleared
        DataDesc* GetData() const
        {
            DataDescUnion plain;
            plain.pData = pData;
            plain.HeapTypeBits = (plain.HeapTypeBits & ~static_cast<unsigned __int64>(HT_Mask));
            return plain.pData;
        }

        union
        {
            DataDesc* pData;
            unsigned __int64 HeapTypeBits;
        };
    };

    // src: PDB 1.10.155 (class, base)
    class StringDH : public String
    {
    private:
        unsigned __int64 unknown008;
    };

    namespace Render
    {
        namespace Text
        {
            class ParagraphFormat;

            // src: PDB 1.10.155 (class, members Url and PresentMask, GetUrl, IsUrlSet); the bit of the URL in the present
            // mask is 0x100 (a literal, the PDB lacks the enumerator)
            class TextFormat
            {
            public:
                const String& GetUrl() const { return Url; }
                bool IsUrlSet() const { return (PresentMask & 0x100) != 0 && Url.GetLength() != 0; }

            private:
                unsigned char unknown000[0x20];
                StringDH Url;
                unsigned char unknown030[0x1a];
                unsigned short PresentMask;
                unsigned char unknown04c[4];
            };

            // src: PDB 1.10.155 (class, member RTFlags, GetTextAndParagraphFormat)
            class StyledText
            {
            public:
                bool GetTextAndParagraphFormat(const TextFormat** format, const ParagraphFormat** paragraph, unsigned __int64 index);

            private:
                unsigned char unknown000[0x40];
                unsigned char RTFlags;
                unsigned char unknown041[7];
            };

            // src: PDB 1.10.155 (class, nested class DocumentText, member pDocument, GetTextAndParagraphFormat)
            class DocView
            {
            public:
                class DocumentText : public StyledText
                {
                    unsigned char unknown048[8];
                };

                bool GetTextAndParagraphFormat(const TextFormat** format, const ParagraphFormat** paragraph, unsigned __int64 index)
                {
                    return pDocument->GetTextAndParagraphFormat(format, paragraph, index);
                }

            private:
                unsigned char unknown000[0x10];
                Ptr<DocumentText> pDocument;
            };
        }
    }

    namespace GFx
    {
        class ASStringManager;
        class ASString;
        class MovieImpl;

        // src: PDB 1.10.155 (struct, members, GetManager, AddRef, Release, ReleaseNode)
        struct ASStringNode
        {
            ASStringManager* GetManager() const { return pManager; }

            void AddRef() { ++RefCount; }
            void Release()
            {
                if (--RefCount == 0)
                {
                    ReleaseNode();
                }
            }
            void ReleaseNode();

            const char* pData;
            ASStringManager* pManager;
            ASStringNode* pLower;
            unsigned long RefCount;
            unsigned long HashFlags;
            unsigned int Size;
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
            ASStringManager* GetManager() const { return pNode->GetManager(); }
            bool IsNull() const;
        };

        // src: PDB 1.10.155 (class, base, the constructors from a node and from another string, the destructor, the
        // assignment, AssignNode)
        class ASString : public ASConstString
        {
        public:
            explicit ASString(ASStringNode* node) : ASConstString(node) { pNode->AddRef(); }
            ASString(const ASString& source) : ASConstString(source.pNode) { pNode->AddRef(); }
            ~ASString() { pNode->Release(); }

            void operator=(const ASString& source)
            {
                AssignNode(source.pNode);
            }

            __forceinline void AssignNode(ASStringNode* node)
            {
                node->AddRef();
                pNode->Release();
                pNode = node;
            }
        };

        // src: PDB 1.10.155 (class, members EmptyStringNode and NullStringNode, GetNullStringNode, CreateStringNode,
        // CreateString)
        class ASStringManager
        {
        public:
            ASStringNode* CreateStringNode(const char* text);
            ASString CreateString(const char* text)
            {
                return ASString(CreateStringNode(text));
            }

            ASStringNode* GetNullStringNode() { return &NullStringNode; }

            unsigned char unknown000[0x40];
            ASStringNode EmptyStringNode;
            ASStringNode NullStringNode;
            unsigned char unknown090[0x10];
        };

        // src: PC_PDB_2019 0x1420b4550 (function name; kept copy)
        // The null string is the manager's null node (the library defines it after the manager)
        inline bool ASConstString::IsNull() const
        {
            return pNode == GetManager()->GetNullStringNode();
        }

        // src: PDB 1.10.155 (class template, members Builtins, pStringManager and pStaticStrings, CreateString)
        template <class Builtin, unsigned int Count>
        class ASStringBuiltinManagerT
        {
        public:
            ASString CreateString(const char* text) const { return pStringManager->CreateString(text); }

            ASStringNodeHolder Builtins[Count];
            ASStringManager* pStringManager;
            const char** pStaticStrings;
        };

        class EventId;

        // src: PDB 1.10.155 (class, base, member pMovieImpl, the first five slots, CheckAvm); the members after it are
        // one gap
        class ASMovieRootBase : public RefCountBase<ASMovieRootBase, 327>
        {
        public:
            virtual ~ASMovieRootBase();
            virtual void SetMovie(MovieImpl*);
            virtual void AdvanceFrame(bool) = 0;
            virtual void ChangeMouseCursorType(unsigned int, unsigned int) = 0;
            virtual bool CheckAvm() = 0;

        protected:
            MovieImpl* pMovieImpl;
            unsigned char unknown018[0x10];
        };

        // src: PDB 1.10.155 (class, base, member pASRoot)
        class DisplayObjectBase : public RefCountNTSImpl
        {
        public:
            unsigned char unknown010[0x10];
            ASMovieRootBase* pASRoot;
        };

        // src: PDB 1.10.155 (class, base, GetASMovieRoot)
        class DisplayObject : public DisplayObjectBase
        {
        public:
            ASMovieRootBase* GetASMovieRoot() const { return pASRoot; }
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

        // src: PDB 1.10.155 (class, base, members pDocument and Flags, the link-event enumeration,
        // GetTextAndParagraphFormat); the members around them are gaps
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

            bool GetTextAndParagraphFormat(const Render::Text::TextFormat** format, const Render::Text::ParagraphFormat** paragraph, unsigned __int64 index)
            {
                return pDocument->GetTextAndParagraphFormat(format, paragraph, index);
            }

        private:
            unsigned char unknown028[0xb8];
            Ptr<Render::Text::DocView> pDocument;
            unsigned char unknown0e8[0x14];
            unsigned long Flags;
            unsigned char unknown100[0x48];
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

            class ASRefCountCollector;
            class STPtr;
            class Value;

            // src: PDB 1.10.155 (class template, base, member RefCount, the first slots, AddRef, Release, ReleaseInternal,
            // the States enumerators); the reference count is the low 22 bits, the state bits are 28 to 30 and the
            // to-be-finalized flag is 0x400000 (literals, the PDB lacks the enumerators); the collector links before it
            // are one gap; the access and friend lines are the library's
            template <int Id>
            class RefCountBaseGC : public NewOverrideBase<Id>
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

            private:
                enum States
                {
                    State_InUse,
                    State_InCycle,
                    State_Garbage,
                    State_Root,
                    State_Removed,
                    State_TempInUse
                };

                unsigned char unknown008[0x18];
                mutable unsigned long RefCount;

                void Increment() const { ++RefCount; }
                unsigned Decrement() const { return --RefCount & 0x3fffffu; }

                virtual void ForEachChild_GC(RefCountCollector<Id>*, void (*)(RefCountCollector<Id>*, const RefCountBaseGC<Id>**)) const = 0;

                bool IsRefCntZero() const { return (RefCount & 0x3fffffu) == 0; }
                void SetState(States newState) const { RefCount = (RefCount & ~(7u << 28)) | ((newState & 7u) << 28); }
                void ReleaseInternal() const;

            protected:
                virtual ~RefCountBaseGC();
                virtual void Finalize_GC();

            private:
                void AddRef() const
                {
                    Increment();
                    SetState(State_InUse);
                    RefCount &= ~0x400000u;
                }

                void Release() const;
            };

            // src: PC_PDB_2019 0x1420c5aa0 (function name; kept copy); defined after its class, as the library's header does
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
            // pointer, GetPtr, the constructor and destructor); a pointer with its low bit set holds no reference
            template <class Pointee>
            class SPtr
            {
            public:
                SPtr() : pObject(0) {}
                ~SPtr() { Release(); }

                SPtr& operator=(Pointee* newObject)
                {
                    return SetPtr(newObject);
                }

                Pointee* operator->() const { return pObject; }
                operator Pointee*() const { return pObject; }
                Pointee* GetPtr() const { return pObject; }

                SPtr& SetPtr(Pointee* newPtr)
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
                            pObject = reinterpret_cast<Pointee*>(reinterpret_cast<unsigned __int64>(pObject) - 1);
                        else
                            pObject->Release();
                    }
                }

            public:
                Pointee* pObject;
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
                        void SetText(const ASString& text) { Text = text; }

                        ASString Text;
                    };

                    // src: PDB 1.10.155 (class, members, WillTrigger, Dispatch)
                    class EventDispatcher : public fl::Object
                    {
                    public:
                        bool WillTrigger(const ASString& eventType, bool capturing) const;
                        bool Dispatch(Event* sent, GFx::DisplayObject* owner);

                        unsigned char unknown040[0x18];
                    };
                }

                namespace fl_gfx
                {
                    // src: PDB 1.10.155 (class, base, members controllerIdx and buttonIdx, SetControllerIdx, SetButtonIdx)
                    class TextEventEx : public fl_events::TextEvent
                    {
                    public:
                        void SetControllerIdx(unsigned int index) { controllerIdx = index; }
                        void SetButtonIdx(unsigned int index) { buttonIdx = index; }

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
                template <class Made>
                bool ConstructInstance(SPtr<Made>& result, Object* maker, unsigned int count, const Value* args)
                {
                    return _constructInstance(reinterpret_cast<SPtr<Object>&>(result), maker, count, args);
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

            // src: PDB 1.10.155 (enumeration)
            enum BuiltinType
            {
            };

            // src: PDB 1.10.155 (class, base)
            class StringManager : public ASStringBuiltinManagerT<BuiltinType, 65>
            {
            };

            // src: PDB 1.10.155 (class, base, members pAVM and BuiltinsMgr, GetStringManager, GetAVM; the members between
            // are gaps)
            class MovieRoot : public ASMovieRootBase
            {
            public:
                __forceinline StringManager* GetStringManager() { return &BuiltinsMgr; }
                ASVM* GetAVM() const { return pAVM.GetPtr(); }

            private:
                unsigned char unknown028[0x20];
                AutoPtr<ASVM> pAVM;
                unsigned char unknown058[0x108];
                StringManager BuiltinsMgr;
            };

            // src: PDB 1.10.155 (class, bases, members pAS3CollectiblePtr, pAS3RawPtr, pDispObj, pClassName, AppDomain and
            // Flags, GetDispObj, GetAS3Root, GetAVM, GetAS3Obj)
            class AvmDisplayObj : public AvmDisplayObjBase, public NewOverrideBase<323>
            {
            public:
                GFx::DisplayObject* GetDispObj() const { return pDispObj; }
                MovieRoot* GetAS3Root() const;
                ASVM* GetAVM();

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
                return static_cast<MovieRoot*>(pDispObj->GetASMovieRoot());
            }

            // src: PC_PDB_2019 0x1420a1790 (function name)
            // @f4-second-body 0x1420a1790
            // The movie root checks its virtual machine first; the machine is then read from the root again
            ASVM* AvmDisplayObj::GetAVM()
            {
                GetAS3Root()->CheckAvm();
                return GetAS3Root()->GetAVM();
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

            // src: PDB 1.10.155 (class, bases, GetTextField)
            class AvmTextField : public AvmInteractiveObj, public AvmTextFieldBase
            {
            public:
                __forceinline TextField* GetTextField() const { return static_cast<TextField*>(pDispObj); }

                virtual void OnLinkEventEx(TextField::LinkEvent event, unsigned int pos, unsigned int controllerIndex);
            };

            // src: PC_PDB_2019 0x1420bc060 (function name, parameter names, the locals ptextFmt, evtEx and params)
            // written after the Scaleform GFx 4.3 source
            void AvmTextField::OnLinkEventEx(TextField::LinkEvent event, unsigned int pos, unsigned int controllerIndex)
            {
                if (GetAVM()->ExtensionsEnabled)
                {
                    TextField* textField = GetTextField();
                    const Render::Text::TextFormat* ptextFmt;
                    if (textField->GetTextAndParagraphFormat(&ptextFmt, 0, pos))
                    {
                        if (ptextFmt->IsUrlSet())
                        {
                            const char* address = ptextFmt->GetUrl();

                            // only the roll-over and roll-out of a link fire an event
                            const char* eventText = 0;
                            switch (event)
                            {
                            case TextField::Link_rollover:
                                eventText = "linkMouseOver";
                                break;
                            case TextField::Link_rollout:
                                eventText = "linkMouseOut";
                                break;
                            default:
                                return;
                            }

                            const ASString& linkName = GetAS3Root()->GetStringManager()->CreateString(eventText);
                            Instances::fl_display::DisplayObject* scriptObj = GetAS3Obj();
                            if (scriptObj != 0)
                            {
                                if (scriptObj->WillTrigger(linkName, false) || scriptObj->WillTrigger(linkName, true))
                                {
                                    SPtr<Instances::fl_gfx::TextEventEx> evtEx;
                                    Value params[] = { Value(linkName), Value(true), Value(true) };
                                    ASVM* avm = GetAS3Root()->GetAVM();
                                    avm->ConstructInstance(evtEx, avm->TextEventExClass, 3, params);
                                    evtEx->Target = scriptObj;
                                    evtEx->SetText(GetAS3Root()->GetStringManager()->CreateString(address));
                                    evtEx->SetControllerIdx(controllerIndex);

                                    scriptObj->Dispatch(evtEx, GetDispObj());
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}
}   // namespace f4m_1420bc060

// @f4 0x1420bc440
namespace f4m_1420bc440 {
// src: PC_PDB_2019 0x1420bc440 (function name, parameter name, the locals p, ptextFmt, evt and params)
// src: PDB 1.10.155 (class, struct, union, enumeration, member, method and enumerator names, layouts and template arguments of the stand-in types)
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

    // src: PDB 1.10.155 (class, the reference count with its virtual destructor)
    class RefCountImplCore
    {
    public:
        virtual ~RefCountImplCore();

    protected:
        volatile int RefCount;
    };

    // src: PDB 1.10.155 (class, base, AddRef, Release)
    class RefCountImpl : public RefCountImplCore
    {
    public:
        void AddRef();
        void Release();
    };

    // src: PDB 1.10.155 (class template, base)
    template <class ParentT, int StatTag>
    class RefCountBaseStatImpl : public ParentT
    {
    };

    // src: PDB 1.10.155 (class template, base)
    template <class Subject, int StatTag>
    class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, StatTag>
    {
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

    // src: PDB 1.10.155 (class template, members pObject and Owner, GetPtr)
    template <class Owned>
    class AutoPtr
    {
    public:
        Owned* GetPtr() const { return pObject; }

        Owned* pObject;
        bool Owner;
    };

    // src: PDB 1.10.155 (class template, member pObject, the constructor from a reference, the destructor, the member
    // access and the conversion to a pointer)
    template <class Held>
    class Ptr
    {
    protected:
        Held* pObject;

    public:
        __forceinline Ptr(Held& object) : pObject(&object) {}
        __forceinline ~Ptr()
        {
            if (pObject)
                pObject->Release();
        }

        __forceinline Held* operator->() const { return pObject; }
        __forceinline operator Held*() const { return pObject; }
    };

    class Range;

    template <class Picked>
    class Pickable;

    namespace Alg
    {
        // src: PC_PDB_2019 0x1420b3fd0 (function name; kept copy)
        // The largest index is the "no index" mark (the library's header function)
        inline bool IsMax(unsigned __int64 value) { return value == ~static_cast<unsigned __int64>(0); }
    }

    // src: PDB 1.10.155 (class, struct DataDesc, the member union, GetData, the conversion to a C string, CompareNoCase,
    // the heap type enumeration)
    class String
    {
    public:
        struct DataDesc
        {
            unsigned __int64 Size;
            volatile long RefCount;
            char Data[1];
        };

        enum HeapType
        {
            HT_Global = 0,
            HT_Local = 1,
            HT_Dynamic = 2,
            HT_Mask = 3
        };

        operator const char*() const { return GetData()->Data; }

        static int CompareNoCase(const char* left, const char* right, __int64 count);

    private:
        typedef union
        {
            DataDesc* pData;
            unsigned __int64 HeapTypeBits;
        } DataDescUnion;

        // the descriptor with the heap type bits cleared
        DataDesc* GetData() const
        {
            DataDescUnion plain;
            plain.pData = pData;
            plain.HeapTypeBits = (plain.HeapTypeBits & ~static_cast<unsigned __int64>(HT_Mask));
            return plain.pData;
        }

        union
        {
            DataDesc* pData;
            unsigned __int64 HeapTypeBits;
        };
    };

    // src: PDB 1.10.155 (class, base)
    class StringDH : public String
    {
    private:
        unsigned __int64 unknown008;
    };

    namespace Render
    {
        // src: PDB 1.10.155 (class template, members x and y, the empty constructor)
        template <class Coord>
        class Point
        {
        public:
            Point() {}

            Coord x;
            Coord y;
        };

        typedef Point<float> PointF;

        namespace Text
        {
            class ParagraphFormat;

            // src: PDB 1.10.155 (class, members Url and PresentMask, GetUrl, IsUrlSet)
            class TextFormat
            {
            public:
                const String& GetUrl() const { return Url; }
                bool IsUrlSet() const;

            private:
                unsigned char unknown000[0x20];
                StringDH Url;
                unsigned char unknown030[0x1a];
                unsigned short PresentMask;
                unsigned char unknown04c[4];
            };

            // src: PDB 1.10.155 (class, member RTFlags, MayHaveUrl, GetTextAndParagraphFormat); the may-have-URL flag is
            // 0x1 (a literal, the PDB lacks the enumerator)
            class StyledText
            {
            public:
                bool GetTextAndParagraphFormat(const TextFormat** format, const ParagraphFormat** paragraph, unsigned __int64 index);
                bool MayHaveUrl() const { return (RTFlags & 0x1) != 0; }

            private:
                unsigned char unknown000[0x40];
                unsigned char RTFlags;
                unsigned char unknown041[7];
            };

            // src: PDB 1.10.155 (class, nested class DocumentText, member pDocument, MayHaveUrl,
            // GetTextAndParagraphFormat, GetCharIndexAtPoint)
            class DocView
            {
            public:
                class DocumentText : public StyledText
                {
                    unsigned char unknown048[8];
                };

                bool MayHaveUrl() const { return pDocument->MayHaveUrl(); }
                bool GetTextAndParagraphFormat(const TextFormat** format, const ParagraphFormat** paragraph, unsigned __int64 index)
                {
                    return pDocument->GetTextAndParagraphFormat(format, paragraph, index);
                }
                unsigned __int64 GetCharIndexAtPoint(float atX, float atY);

            private:
                unsigned char unknown000[0x10];
                Ptr<DocumentText> pDocument;
            };
        }
    }

    // src: PDB 1.10.155 (class, member States)
    class KeyModifiers
    {
    public:
        unsigned char States;
    };

    namespace GFx
    {
        class ASStringManager;
        class ASString;
        class MovieImpl;

        // src: PDB 1.10.155 (struct, members, GetManager, AddRef, Release, ReleaseNode)
        struct ASStringNode
        {
            ASStringManager* GetManager() const { return pManager; }

            void AddRef() { ++RefCount; }
            void Release()
            {
                if (--RefCount == 0)
                {
                    ReleaseNode();
                }
            }
            void ReleaseNode();

            const char* pData;
            ASStringManager* pManager;
            ASStringNode* pLower;
            unsigned long RefCount;
            unsigned long HashFlags;
            unsigned int Size;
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
            ASStringManager* GetManager() const { return pNode->GetManager(); }
            bool IsNull() const;
        };

        // src: PDB 1.10.155 (class, base, the constructors from a node and from another string, the destructor, the
        // assignment, AssignNode)
        class ASString : public ASConstString
        {
        public:
            explicit ASString(ASStringNode* node) : ASConstString(node) { pNode->AddRef(); }
            ASString(const ASString& source) : ASConstString(source.pNode) { pNode->AddRef(); }
            ~ASString() { pNode->Release(); }

            void operator=(const ASString& source)
            {
                AssignNode(source.pNode);
            }

            __forceinline void AssignNode(ASStringNode* node)
            {
                node->AddRef();
                pNode->Release();
                pNode = node;
            }
        };

        // src: PDB 1.10.155 (class, members EmptyStringNode and NullStringNode, GetNullStringNode, CreateStringNode,
        // CreateString)
        class ASStringManager
        {
        public:
            ASStringNode* CreateStringNode(const char* text);
            ASString CreateString(const char* text)
            {
                return ASString(CreateStringNode(text));
            }

            ASStringNode* GetNullStringNode() { return &NullStringNode; }

            unsigned char unknown000[0x40];
            ASStringNode EmptyStringNode;
            ASStringNode NullStringNode;
            unsigned char unknown090[0x10];
        };

        // src: PC_PDB_2019 0x1420b4550 (function name; kept copy)
        // The null string is the manager's null node (the library defines it after the manager)
        inline bool ASConstString::IsNull() const
        {
            return pNode == GetManager()->GetNullStringNode();
        }

        // src: PDB 1.10.155 (class template, members Builtins, pStringManager and pStaticStrings, CreateString)
        template <class Builtin, unsigned int Count>
        class ASStringBuiltinManagerT
        {
        public:
            ASString CreateString(const char* text) const { return pStringManager->CreateString(text); }

            ASStringNodeHolder Builtins[Count];
            ASStringManager* pStringManager;
            const char** pStaticStrings;
        };

        // src: PDB 1.10.155 (class, members, the event enumerator the function tests); the unions are the PDB's
        class EventId
        {
        public:
            enum IdCode
            {
                Event_Click = 0x100000c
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

        // src: PDB 1.10.155 (class, base, member SType, the state enumerator the function uses)
        class State : public RefCountBase<State, 2>
        {
        public:
            enum StateType
            {
                State_UrlNavigator = 0x24
            };

        protected:
            StateType SType;
        };

        // src: PDB 1.10.155 (class, base, NavigateToUrl)
        class UrlNavigator : public State
        {
        public:
            virtual void NavigateToUrl(const String&) = 0;
        };

        // src: PDB 1.10.155 (class, empty base)
        class FileTypeConstants
        {
        };

        // src: PDB 1.10.155 (class, base, the first four slots, GetUrlNavigator)
        class StateBag : public FileTypeConstants
        {
        protected:
            virtual StateBag* GetStateBagImpl() const;

        public:
            virtual ~StateBag();
            virtual void SetState(State::StateType, State*);
            virtual State* GetStateAddRef(State::StateType) const;

            inline Ptr<UrlNavigator> GetUrlNavigator() const { return *static_cast<UrlNavigator*>(GetStateAddRef(State::State_UrlNavigator)); }
        };

        // src: PDB 1.10.155 (class, bases)
        class Movie : public RefCountBase<Movie, 327>, public StateBag
        {
        };

        // src: PDB 1.10.155 (class, base)
        class MovieImpl : public Movie
        {
        };

        // src: PDB 1.10.155 (class, base, member pMovieImpl, GetMovieImpl); the members after it are one gap
        class ASMovieRootBase : public RefCountBase<ASMovieRootBase, 327>
        {
        public:
            virtual ~ASMovieRootBase();

            __forceinline MovieImpl* GetMovieImpl() const { return pMovieImpl; }

        protected:
            MovieImpl* pMovieImpl;
            unsigned char unknown018[0x10];
        };

        // src: PDB 1.10.155 (class, base, member pASRoot)
        class DisplayObjectBase : public RefCountNTSImpl
        {
        public:
            unsigned char unknown010[0x10];
            ASMovieRootBase* pASRoot;
        };

        // src: PDB 1.10.155 (class, base, GetASMovieRoot)
        class DisplayObject : public DisplayObjectBase
        {
        public:
            ASMovieRootBase* GetASMovieRoot() const { return pASRoot; }
        };

        // src: PDB 1.10.155 (class, the focus-moved enumeration)
        enum FocusMovedType
        {
            GFx_FocusMovedByMouse = 1,
            GFx_FocusMovedByKeyboard = 2,
            GFx_FocusMovedByAS = 3
        };

        // src: PDB 1.10.155 (class, base, the focus-event enumeration, GetMovieImpl)
        class InteractiveObject : public DisplayObject
        {
        public:
            enum FocusEventType
            {
                KillFocus = 0,
                SetFocus = 1
            };

            MovieImpl* GetMovieImpl() const { return pASRoot->GetMovieImpl(); }
        };

        // src: PDB 1.10.155 (class, base, members pDocument and Flags, the link-event enumeration, GetBeginIndex,
        // GetEndIndex, IsHtml, MayHaveUrl, IsUrlUnderMouseCursor, GetCharIndexAtPoint, GetTextAndParagraphFormat); the
        // HTML flag is 0x2 (a literal, the PDB lacks the enumerator); the members around them are gaps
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

            unsigned __int64 GetBeginIndex() const;
            unsigned __int64 GetEndIndex() const;
            bool IsHtml() const { return (Flags & 0x2) != 0; }
            bool MayHaveUrl() const { return pDocument->MayHaveUrl(); }
            bool IsUrlUnderMouseCursor(unsigned int mouse, Render::PointF* point = 0, Range* span = 0);
            unsigned __int64 GetCharIndexAtPoint(float atX, float atY) { return pDocument->GetCharIndexAtPoint(atX, atY); }
            bool GetTextAndParagraphFormat(const Render::Text::TextFormat** format, const Render::Text::ParagraphFormat** paragraph, unsigned __int64 index)
            {
                return pDocument->GetTextAndParagraphFormat(format, paragraph, index);
            }

        private:
            unsigned char unknown028[0xb8];
            Ptr<Render::Text::DocView> pDocument;
            unsigned char unknown0e8[0x14];
            unsigned long Flags;
            unsigned char unknown100[0x48];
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

            class ASRefCountCollector;
            class STPtr;
            class Value;

            // src: PDB 1.10.155 (class template, base, member RefCount, the first slots, AddRef, Release, ReleaseInternal,
            // the States enumerators); the reference count is the low 22 bits, the state bits are 28 to 30 and the
            // to-be-finalized flag is 0x400000 (literals, the PDB lacks the enumerators); the collector links before it
            // are one gap; the access and friend lines are the library's
            template <int Id>
            class RefCountBaseGC : public NewOverrideBase<Id>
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

            private:
                enum States
                {
                    State_InUse,
                    State_InCycle,
                    State_Garbage,
                    State_Root,
                    State_Removed,
                    State_TempInUse
                };

                unsigned char unknown008[0x18];
                mutable unsigned long RefCount;

                void Increment() const { ++RefCount; }
                unsigned Decrement() const { return --RefCount & 0x3fffffu; }

                virtual void ForEachChild_GC(RefCountCollector<Id>*, void (*)(RefCountCollector<Id>*, const RefCountBaseGC<Id>**)) const = 0;

                bool IsRefCntZero() const { return (RefCount & 0x3fffffu) == 0; }
                void SetState(States newState) const { RefCount = (RefCount & ~(7u << 28)) | ((newState & 7u) << 28); }
                void ReleaseInternal() const;

            protected:
                virtual ~RefCountBaseGC();
                virtual void Finalize_GC();

            private:
                void AddRef() const
                {
                    Increment();
                    SetState(State_InUse);
                    RefCount &= ~0x400000u;
                }

                void Release() const;
            };

            // src: PC_PDB_2019 0x1420c5aa0 (function name; kept copy); defined after its class, as the library's header does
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
            // pointer, GetPtr, the constructor and destructor); a pointer with its low bit set holds no reference
            template <class Pointee>
            class SPtr
            {
            public:
                SPtr() : pObject(0) {}
                ~SPtr() { Release(); }

                SPtr& operator=(Pointee* newObject)
                {
                    return SetPtr(newObject);
                }

                Pointee* operator->() const { return pObject; }
                operator Pointee*() const { return pObject; }
                Pointee* GetPtr() const { return pObject; }

                SPtr& SetPtr(Pointee* newPtr)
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
                            pObject = reinterpret_cast<Pointee*>(reinterpret_cast<unsigned __int64>(pObject) - 1);
                        else
                            pObject->Release();
                    }
                }

            public:
                Pointee* pObject;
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
                        void SetText(const ASString& text) { Text = text; }

                        ASString Text;
                    };

                    // src: PDB 1.10.155 (class, members, WillTrigger, Dispatch)
                    class EventDispatcher : public fl::Object
                    {
                    public:
                        bool WillTrigger(const ASString& eventType, bool capturing) const;
                        bool Dispatch(Event* sent, GFx::DisplayObject* owner);

                        unsigned char unknown040[0x18];
                    };
                }

                namespace fl_gfx
                {
                    // src: PDB 1.10.155 (class, base, members controllerIdx and buttonIdx, SetControllerIdx, SetButtonIdx)
                    class TextEventEx : public fl_events::TextEvent
                    {
                    public:
                        void SetControllerIdx(unsigned int index) { controllerIdx = index; }
                        void SetButtonIdx(unsigned int index) { buttonIdx = index; }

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
                template <class Made>
                bool ConstructInstance(SPtr<Made>& result, Object* maker, unsigned int count, const Value* args)
                {
                    return _constructInstance(reinterpret_cast<SPtr<Object>&>(result), maker, count, args);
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

            // src: PDB 1.10.155 (enumeration)
            enum BuiltinType
            {
                AS3Builtin_textInput = 62
            };

            // src: PDB 1.10.155 (class, base)
            class StringManager : public ASStringBuiltinManagerT<BuiltinType, 65>
            {
            };

            // src: PDB 1.10.155 (class, base, members pAVM and BuiltinsMgr, GetStringManager, GetAVM; the members between
            // are gaps)
            class MovieRoot : public ASMovieRootBase
            {
            public:
                __forceinline StringManager* GetStringManager() { return &BuiltinsMgr; }
                ASVM* GetAVM() const { return pAVM.GetPtr(); }

            private:
                unsigned char unknown028[0x20];
                AutoPtr<ASVM> pAVM;
                unsigned char unknown058[0x108];
                StringManager BuiltinsMgr;
            };

            // src: PDB 1.10.155 (class, bases, members pAS3CollectiblePtr, pAS3RawPtr, pDispObj, pClassName, AppDomain and
            // Flags, GetDispObj, GetAS3Root, GetAS3Obj)
            class AvmDisplayObj : public AvmDisplayObjBase, public NewOverrideBase<323>
            {
            public:
                GFx::DisplayObject* GetDispObj() const { return pDispObj; }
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
                return static_cast<MovieRoot*>(pDispObj->GetASMovieRoot());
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

            // src: PDB 1.10.155 (class, base, GetIntObj, GetMovieImpl)
            class AvmInteractiveObj : public AvmDisplayObj
            {
            public:
                InteractiveObject* GetIntObj() const { return static_cast<InteractiveObject*>(pDispObj); }
                MovieImpl* GetMovieImpl() const { return GetIntObj()->GetMovieImpl(); }

                unsigned char unknown038[0x10];
            };

            // The library's AvmInteractiveObj::OnEvent is out of line and has no name in the shared map.
            // src: PC_PDB_2019 FUN_1420ba650 (no map name; PDB 1.10.155: AvmInteractiveObj::OnEvent(const EventId&))
            bool FUN_1420ba650(AvmInteractiveObj* self, const EventId& eventId);

            // src: PDB 1.10.155 (class, bases, GetTextField)
            class AvmTextField : public AvmInteractiveObj, public AvmTextFieldBase
            {
            public:
                __forceinline TextField* GetTextField() const { return static_cast<TextField*>(pDispObj); }

                virtual bool OnMouseEvent(const EventId& event);
            };

            // src: PC_PDB_2019 0x1420bc440 (function name, parameter name, the locals p, ptextFmt, evt and params)
            // written after the Scaleform GFx 4.3 source
            bool AvmTextField::OnMouseEvent(const EventId& event)
            {
                FUN_1420ba650(this, event);

                if (event.Id == EventId::Event_Click)
                {
                    TextField* textField = GetTextField();

                    // a selection in progress fires nothing
                    if (textField->GetBeginIndex() != textField->GetEndIndex())
                        return false;

                    if (textField->IsHtml() && textField->MayHaveUrl())
                    {
                        Render::PointF p;
                        if (textField->IsUrlUnderMouseCursor(event.MouseIndex, &p))
                        {
                            unsigned __int64 charIndex = textField->GetCharIndexAtPoint(p.x, p.y);
                            if (!Alg::IsMax(charIndex))
                            {
                                const Render::Text::TextFormat* ptextFmt;
                                if (textField->GetTextAndParagraphFormat(&ptextFmt, 0, charIndex))
                                {
                                    if (ptextFmt->IsUrlSet())
                                    {
                                        const char* address = ptextFmt->GetUrl();

                                        // an "event:" link dispatches a link event with the rest of the address; any
                                        // other link goes to the movie's URL navigator
                                        MovieImpl* movie = GetMovieImpl();
                                        if (movie && String::CompareNoCase(address, "event:", sizeof("event:") - 1) == 0)
                                        {
                                            address += sizeof("event:") - 1;

                                            const ASString& linkName = GetAS3Root()->GetStringManager()->CreateString("link");
                                            Instances::fl_display::DisplayObject* scriptObj = GetAS3Obj();
                                            if (scriptObj != 0)
                                            {
                                                if (scriptObj->WillTrigger(linkName, false) || scriptObj->WillTrigger(linkName, true))
                                                {
                                                    SPtr<Instances::fl_events::TextEvent> evt;
                                                    Value params[] = { Value(linkName), Value(true), Value(true) };
                                                    ASVM* avm = GetAS3Root()->GetAVM();
                                                    avm->ConstructInstance(evt, avm->ExtensionsEnabled ? avm->TextEventExClass : avm->TextEventClass, 3, params);
                                                    evt->Target = scriptObj;
                                                    evt->SetText(GetAS3Root()->GetStringManager()->CreateString(address));

                                                    if (avm->ExtensionsEnabled)
                                                    {
                                                        Instances::fl_gfx::TextEventEx* extended = static_cast<Instances::fl_gfx::TextEventEx*>(evt.GetPtr());
                                                        extended->SetControllerIdx(event.ControllerIndex);
                                                        extended->SetButtonIdx(event.ButtonId);
                                                    }

                                                    scriptObj->Dispatch(evt, GetDispObj());
                                                }
                                            }
                                        }
                                        else
                                        {
                                            UrlNavigator* navigator = movie->GetUrlNavigator();
                                            if (!navigator)
                                                return true;

                                            navigator->NavigateToUrl(ptextFmt->GetUrl());
                                        }
                                    }
                                }
                            }
                        }
                    }

                    return true;
                }
                return false;
            }
        }
    }
}
}   // namespace f4m_1420bc440
