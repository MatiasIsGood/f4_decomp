// src/f4staging/f4blk_142250000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x142250100
namespace f4m_142250100 {
// src: PC_PDB_2019 0x142250100 (function name, local names)
// src: PDB 1.10.155 (class, struct, union, member, method, enumerator and parameter names, layouts, virtual slots, base
// classes, template arguments)
namespace Scaleform
{
    // src: PDB 1.10.155 (class)
    template <int Id>
    class NewOverrideBase
    {
    };

    // src: PDB 1.10.155 (member, assignment from an object, the conversion to a pointer)
    template <class Element>
    class Ptr
    {
    public:
        operator Element*() const { return pObject; }

        // takes over the reference the caller holds
        const Ptr& operator=(Element& object)
        {
            if (pObject)
            {
                pObject->Release();
            }
            pObject = &object;
            return *this;
        }

    private:
        Element* pObject;
    };

    // src: PDB 1.10.155 (slot 0, member)
    class RefCountNTSImplCore
    {
    public:
        virtual ~RefCountNTSImplCore();

    private:
        int RefCount;
    };

    // src: PDB 1.10.155 (base, Release)
    class RefCountNTSImpl : public RefCountNTSImplCore
    {
    public:
        void Release() const;
    };

    // src: PDB 1.10.155 (base; size)
    class RefCountWeakSupportImpl : public RefCountNTSImpl
    {
    private:
        uint8_t unknown010[0x8];
    };

    // src: PDB 1.10.155 (base)
    template <class Parent, int Id>
    class RefCountBaseStatImpl : public Parent
    {
    };

    // src: PDB 1.10.155 (base)
    template <class Owner, int Id>
    class RefCountBaseWeakSupport : public RefCountBaseStatImpl<RefCountWeakSupportImpl, Id>
    {
    };

    namespace GFx
    {
        class ASStringNode;
        class CharacterDef;
        class MovieDefImpl;
        class MovieImpl;
        class InteractiveObject;

        // src: PDB 1.10.155 (member, constructors, the invalid id)
        class ResourceId
        {
        public:
            enum IdTypeConstants
            {
                InvalidId = 0x40000
            };

            explicit ResourceId() { Id = InvalidId; }
            ResourceId(const ResourceId& src) { Id = src.Id; }

        private:
            unsigned long Id;
        };

        // src: PDB 1.10.155 (enumeration, the enumerator used here)
        class CharacterDef
        {
        public:
            enum CharacterDefType
            {
                Bitmap = 8
            };
        };

        // src: PDB 1.10.155 (slots 0 and 2, the type enumeration and its masks, GetResourceType)
        class Resource
        {
        public:
            enum ResourceType
            {
                RT_Image = 1,
                RT_TypeCode_Mask = 0xFF00,
                RT_TypeCode_Shift = 8
            };

            virtual ~Resource();
            virtual void unknown008();
            virtual unsigned int GetResourceTypeCode() const;

            ResourceType GetResourceType() const
            {
                return (ResourceType)((GetResourceTypeCode() & RT_TypeCode_Mask) >> RT_TypeCode_Shift);
            }
        };

        // src: PDB 1.10.155 (base)
        class ImageResource : public Resource
        {
        };

        // src: PDB 1.10.155 (members, constructor)
        struct CharacterCreateInfo
        {
            CharacterCreateInfo() : pCharDef(0), pBindDefImpl(0), pResource(0) {}

            CharacterDef* pCharDef;
            MovieDefImpl* pBindDefImpl;
            Resource* pResource;
        };

        // src: PDB 1.10.155 (slot 0)
        class AvmDisplayObjBase
        {
        public:
            virtual ~AvmDisplayObjBase();
        };

        // src: PDB 1.10.155 (bases, member, GetAvmObjImpl): the display object's ActionScript side sits
        // AvmObjOffset four-byte units into it
        class DisplayObjectBase : public RefCountBaseWeakSupport<DisplayObjectBase, 322>
        {
        public:
            AvmDisplayObjBase* GetAvmObjImpl()
            {
                return reinterpret_cast<AvmDisplayObjBase*>(reinterpret_cast<unsigned int*>(this) + AvmObjOffset);
            }

        private:
            uint8_t unknown018[0x55];
            unsigned char AvmObjOffset;
        };

        // src: PDB 1.10.155 (base)
        class DisplayObject : public DisplayObjectBase
        {
        };

        // src: PDB 1.10.155 (slots 0 and 4 with their names); the slots this function does not call are named by
        // their vtable offsets
        class ASSupport
        {
        public:
            virtual ~ASSupport();
            virtual void unknown008();
            virtual void unknown010();
            virtual void unknown018();
            virtual DisplayObjectBase* CreateCharacterInstance(MovieImpl* movieRoot, const CharacterCreateInfo& ccinfo,
                                                               InteractiveObject* pparent, ResourceId rid,
                                                               CharacterDef::CharacterDefType type) = 0;
        };

        // src: PDB 1.10.155 (members, GetMovieImpl, GetASSupport)
        class ASMovieRootBase
        {
        public:
            MovieImpl* GetMovieImpl() const { return pMovieImpl; }
            ASSupport* GetASSupport() const { return pASSupport; }

        private:
            uint8_t unknown000[0x10];
            MovieImpl* pMovieImpl;
            Ptr<ASSupport> pASSupport;
        };

        namespace AS3
        {
            class Object;
            class WeakProxy;
            class VMAppDomain;
            class MovieRoot;

            // src: PDB 1.10.155 (member, constructors, the conversion to bool)
            class CheckResult
            {
            public:
                CheckResult(bool result) : Result(result) {}
                CheckResult(const CheckResult& other) : Result(other.Result) {}

                operator bool() const { return Result; }

            private:
                bool Result;
            };

            // src: PDB 1.10.155 (class, members, the kinds used here and the masks, constructor, destructor, Release
            // and the helpers it calls): an ActionScript value; its value union as the PDB declares it, of which
            // only the number is used here
            class Value
            {
            public:
                enum KindType
                {
                    kUndefined = 0,
                    kNumber = 4,
                    kClassTraits = 9
                };

                enum
                {
                    kindMask = 0x1F,
                    weakRefMask = 0x200
                };

                union Extra
                {
                    Extra() : pWeakProxy(0) {}

                    WeakProxy* pWeakProxy;
                };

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
                    VU(float number) : VNumber(number) {}

                    double VNumber;
                    VStruct VS;
                };

                Value(float number) : Flags(kNumber), value(number) {}
                ~Value() { Release(); }

                KindType GetKind() const { return static_cast<KindType>(Flags & kindMask); }
                bool IsRefCounted() const { return GetKind() > kClassTraits; }
                bool IsWeakRef() const { return (Flags & weakRefMask) != 0; }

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
                            ReleaseInternal();
                        }
                    }
                }

            private:
                void ReleaseWeakRef();
                void ReleaseInternal();

                unsigned long Flags;
                Extra Bonus;
                VU value;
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

            private:
                void ReleaseInternal() const;

                uint8_t unknown008[0x18];
                mutable unsigned long RefCount;
            };

            // src: PDB 1.10.155 (base)
            class GASRefCountBase : public RefCountBaseGC<328>
            {
            };

            // src: PDB 1.10.155 (member, constructor, destructor, the conversions and member access, Release)
            template <class T>
            class SPtr
            {
            public:
                SPtr() : pObject(0) {}
                ~SPtr() { Release(); }

                operator T*() const { return pObject; }
                T* operator->() const { return pObject; }

            private:
                // a pointer with its lowest bit set is not counted
                void Release()
                {
                    if (pObject)
                    {
                        if (reinterpret_cast<unsigned __int64>(pObject) & 1)
                        {
                            pObject = reinterpret_cast<T*>(reinterpret_cast<unsigned __int64>(pObject) - 1);
                        }
                        else
                        {
                            pObject->Release();
                        }
                    }
                }

                T* pObject;
            };

            // src: PDB 1.10.155 (ConstructBuiltinObject, constructBuiltinObject and their parameters; size)
            class VM
            {
            public:
                template <class Instance>
                CheckResult ConstructBuiltinObject(SPtr<Instance>& pobj, const char* gname, unsigned int argc = 0,
                                                   const Value* argv = 0)
                {
                    return constructBuiltinObject(reinterpret_cast<SPtr<Object>&>(pobj), gname, argc, argv);
                }

            private:
                CheckResult constructBuiltinObject(SPtr<Object>& pobj, const char* gname, unsigned int argc,
                                                   const Value* argv);

                uint8_t unknown000[0x2d0];
            };

            namespace Instances
            {
                namespace fl
                {
                    class Object;
                }
            }

            // src: PDB 1.10.155 (base, member, GetMovieRoot, GetResourceMovieDef)
            class ASVM : public VM
            {
            public:
                MovieRoot* GetMovieRoot() const { return pMovieRoot; }
                MovieDefImpl* GetResourceMovieDef(Instances::fl::Object* instance) const;

            private:
                MovieRoot* pMovieRoot;
            };

            // src: PDB 1.10.155 (base, member, GetVM, GetAppDomain)
            class Traits : public GASRefCountBase
            {
            public:
                VM& GetVM() const { return *pVM; }
                VMAppDomain& GetAppDomain() const;

            private:
                uint8_t unknown028[0x58];
                VM* pVM;
            };

            // src: PDB 1.10.155 (base, member, GetTraits, GetVM)
            class Object : public GASRefCountBase
            {
            public:
                Traits& GetTraits() const { return *pTraits; }
                VM& GetVM() const { return GetTraits().GetVM(); }

            private:
                SPtr<Traits> pTraits;
            };

            namespace Instances
            {
                namespace fl
                {
                    // src: PDB 1.10.155 (base; size)
                    class Object : public AS3::Object
                    {
                    private:
                        uint8_t unknown030[0x10];
                    };
                }

                namespace fl_events
                {
                    // src: PDB 1.10.155 (base; size)
                    class EventDispatcher : public fl::Object
                    {
                    private:
                        uint8_t unknown040[0x18];
                    };
                }

                namespace fl_display
                {
                    class BitmapData;

                    // src: PDB 1.10.155 (base, member, FindLibarySymbol)
                    class DisplayObject : public fl_events::EventDispatcher
                    {
                    public:
                        bool FindLibarySymbol(CharacterCreateInfo* pccinfo, MovieDefImpl* movieDef) const;

                    protected:
                        uint8_t unknown058[0x8];
                        Ptr<GFx::DisplayObject> pDispObj;
                    };
                }
            }

            // src: PDB 1.10.155 (base, FindLibrarySymbolInAllABCs)
            class MovieRoot : public ASMovieRootBase
            {
            public:
                bool FindLibrarySymbolInAllABCs(const Instances::fl_display::DisplayObject* pobj,
                                                CharacterCreateInfo* pccinfo);
            };

            // src: PDB 1.10.155 (bases, AssignAS3Obj, SetAppDomain)
            class AvmDisplayObj : public AvmDisplayObjBase, public NewOverrideBase<323>
            {
            public:
                void AssignAS3Obj(Instances::fl_display::DisplayObject* pobj);
                void SetAppDomain(VMAppDomain& appDomain);
            };

            // the ActionScript side of a display object, none for none
            inline AvmDisplayObj* ToAvmDisplayObj(GFx::DisplayObject* po)
            {
                if (!po)
                {
                    return 0;
                }
                return static_cast<AvmDisplayObj*>(po->GetAvmObjImpl());
            }

            namespace Instances
            {
                namespace fl_display
                {
                    // src: PDB 1.10.155 (base, CreateLibraryObject)
                    class BitmapData : public fl::Object
                    {
                    public:
                        bool CreateLibraryObject(ImageResource* pimgRes, MovieDefImpl* movieDef);
                    };

                    // src: PDB 1.10.155 (base, SetBitmapData, CreateStageObject)
                    class Bitmap : public DisplayObject
                    {
                    public:
                        void SetBitmapData(BitmapData* pbmpData);

                    protected:
                        virtual GFx::DisplayObject* CreateStageObject();
                    };

                    // The stage object of a Bitmap made by ActionScript's new: the library symbol linked to this
                    // class (in its own movie, else in any loaded one), created as a bitmap character; when that
                    // symbol is an image, a BitmapData of it is created and attached. Nothing without a movie.
                    GFx::DisplayObject* Bitmap::CreateStageObject()
                    {
                        if (!pDispObj)
                        {
                            ASVM& machine = static_cast<ASVM&>(GetVM());
                            MovieRoot* movieRoot = machine.GetMovieRoot();

                            MovieDefImpl* movieDef = machine.GetResourceMovieDef(this);

                            if (movieDef)
                            {
                                CharacterCreateInfo ccinfo;
                                ccinfo.pCharDef = 0;

                                if (!FindLibarySymbol(&ccinfo, movieDef))
                                {
                                    if (!movieRoot->FindLibrarySymbolInAllABCs(this, &ccinfo))
                                    {
                                        ccinfo.pCharDef = 0;
                                        ccinfo.pResource = 0;
                                    }
                                }

                                pDispObj = *static_cast<GFx::DisplayObject*>(movieRoot->GetASSupport()->CreateCharacterInstance(
                                    movieRoot->GetMovieImpl(), ccinfo, 0, ResourceId(), CharacterDef::Bitmap));
                                AvmDisplayObj* avmObject = ToAvmDisplayObj(pDispObj);
                                avmObject->AssignAS3Obj(this);
                                avmObject->SetAppDomain(GetTraits().GetAppDomain());

                                if (ccinfo.pResource && ccinfo.pResource->GetResourceType() == Resource::RT_Image)
                                {
                                    Value params[] = { Value(0.f), Value(0.f) };
                                    SPtr<BitmapData> bmpData;
                                    if (machine.ConstructBuiltinObject(bmpData, "flash.display.BitmapData", 2, params))
                                    {
                                        if (bmpData->CreateLibraryObject(static_cast<ImageResource*>(ccinfo.pResource),
                                                                         ccinfo.pBindDefImpl))
                                        {
                                            SetBitmapData(bmpData);
                                        }
                                    }
                                }
                            }
                        }
                        return pDispObj;
                    }
                }
            }
        }
    }
}
}   // namespace f4m_142250100

// @f4 0x142250bb0
namespace f4m_142250bb0 {
// src: PC_PDB_2019 0x142250bb0 (function name, parameter name)
// src: PDB 1.10.155 (class, struct, union, enumeration, member, method and enumerator names, layouts and template arguments of the stand-in types)
namespace Scaleform
{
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

    namespace GFx
    {
        class ASStringManager;

        // src: PDB 1.10.155 (struct, members, AddRef, Release, ReleaseNode)
        struct ASStringNode
        {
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

        // src: PDB 1.10.155 (class, base, GetNode)
        class ASConstString : protected ASStringNodeHolder
        {
        public:
            explicit ASConstString(ASStringNode* node) : ASStringNodeHolder(node) {}

            ASStringNode* GetNode() const { return pNode; }
        };

        // src: PDB 1.10.155 (class, base, the constructor from a node and from another string, the destructor)
        class ASString : public ASConstString
        {
        public:
            explicit ASString(ASStringNode* node) : ASConstString(node) { pNode->AddRef(); }
            ASString(const ASString& other) : ASConstString(other.pNode) { pNode->AddRef(); }
            ~ASString() { pNode->Release(); }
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
                return reinterpret_cast<const ASString&>(GetBuiltinNodeHolder(type));
            }

            ASStringNodeHolder Builtins[Count];
            ASStringManager* pStringManager;
            const char** pStaticStrings;
        };

        // src: PDB 1.10.155 (class, member pObject offset byte AvmObjOffset, GetAvmObjImpl): the Avm part of a display
        // object lies that many 4-byte units from its start; the members before it are one gap
        class AvmDisplayObjBase
        {
        public:
            virtual ~AvmDisplayObjBase();
        };

        class DisplayObject
        {
        public:
            AvmDisplayObjBase* GetAvmObjImpl()
            {
                return reinterpret_cast<AvmDisplayObjBase*>(reinterpret_cast<unsigned int*>(this) + AvmObjOffset);
            }

        private:
            unsigned char unknown000[0x6d];
            unsigned char AvmObjOffset;
        };

        namespace AS3
        {
            class Object;
            class Traits;
            class VM;
            class MovieRoot;

            template <int Id>
            class RefCountCollector;

            // src: PDB 1.10.155 (class template, base, member RefCount, the first three virtual slots, Increment,
            // Decrement, SetState, IsRefCntZero, AddRef, Release, ReleaseInternal, the States enumerators); the reference
            // count is the low 22 bits, the state bits are 28 to 30 and the to-be-finalized flag is 0x400000 (literals,
            // the PDB lacks the enumerators); the collector links before it are one gap
            template <int Id>
            class RefCountBaseGC : public NewOverrideBase<Id>
            {
            public:
                enum States
                {
                    State_InUse = 0,
                    State_InCycle = 1,
                    State_Garbage = 2,
                    State_Root = 3,
                    State_Removed = 4,
                    State_TempInUse = 5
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

                void Release() const
                {
                    if (IsRefCntZero())
                        return;

                    Decrement();
                    ReleaseInternal();
                }

            private:
                bool IsRefCntZero() const { return (RefCount & 0x3fffffu) == 0; }
                void Increment() const { ++RefCount; }
                void Decrement() const { --RefCount; }
                void SetState(States state) const { RefCount = (RefCount & ~(7u << 28)) | ((static_cast<unsigned long>(state) & 7u) << 28); }
                void ReleaseInternal() const;

                unsigned char unknown008[0x18];
                mutable unsigned long RefCount;
            };

            // src: PDB 1.10.155 (class, base)
            class GASRefCountBase : public RefCountBaseGC<328>
            {
            };

            // src: PDB 1.10.155 (class template, member pObject, the constructor from a pointer, the destructor, SetPtr,
            // the assignment from a pointer, GetPtr, operator->, the conversion to a pointer, AddRef, Release); a pointer
            // with its low bit set holds no reference
            template <class T>
            class SPtr
            {
            public:
                SPtr(T* v = 0) : pObject(v) { AddRef(); }
                ~SPtr() { Release(); }

                SPtr& SetPtr(T* object);

                SPtr& operator=(T* object) { return SetPtr(object); }

                T* GetPtr() const { return pObject; }
                T* operator->() const { return pObject; }
                operator T*() const { return pObject; }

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
                            pObject = reinterpret_cast<T*>(reinterpret_cast<unsigned __int64>(pObject) - 1);
                        else
                            pObject->Release();
                    }
                }

            public:
                T* pObject;
            };

            // src: PDB 1.10.155 (enumeration, enumerator AS3Builtin_init; 65 entries in all)
            enum BuiltinType
            {
                AS3Builtin_init = 0x2b
            };

            // src: PDB 1.10.155 (class, base)
            class StringManager : public ASStringBuiltinManagerT<BuiltinType, 65>
            {
            };

            // src: PDB 1.10.155 (class, member BuiltinsMgr, GetBuiltinsMgr); the members before it are one gap
            class MovieRoot
            {
            public:
                const StringManager& GetBuiltinsMgr() const { return BuiltinsMgr; }

            private:
                unsigned char unknown000[0x160];
                StringManager BuiltinsMgr;
            };

            // src: PDB 1.10.155 (class, member pVM, GetVM); the members before it are one gap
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
                const ASString& GetBuiltin(BuiltinType type) const { return GetMovieRoot()->GetBuiltinsMgr().GetBuiltin(type); }

            private:
                MovieRoot* pMovieRoot;
            };

            // src: PDB 1.10.155 (class, base, member pVM, GetVM)
            class Traits : public GASRefCountBase
            {
            public:
                VM& GetVM() const { return *pVM; }

                unsigned char unknown028[0x58];
                VM* pVM;
            };

            // src: PDB 1.10.155 (class, base, member pTraits, GetVM)
            class Object : public GASRefCountBase
            {
            public:
                VM& GetVM() const { return pTraits.GetPtr()->GetVM(); }

                SPtr<Traits> pTraits;
            };

            namespace Instances
            {
                namespace fl
                {
                    // src: PDB 1.10.155 (class, base)
                    class Object : public AS3::Object
                    {
                    public:
                        unsigned char unknown030[0x10];
                    };
                }

                namespace fl_display
                {
                    class DisplayObject;
                }

                namespace fl_events
                {
                    // src: PDB 1.10.155 (class, base, members Type, CurrentTarget and Target)
                    class Event : public fl::Object
                    {
                    public:
                        ASString Type;
                        SPtr<fl::Object> CurrentTarget;
                        SPtr<fl::Object> Target;
                    };

                    // src: PDB 1.10.155 (class, base, members VMRef and pImpl, HasEventHandler, CreateEventObject,
                    // DispatchSingleEvent)
                    class EventDispatcher : public fl::Object
                    {
                    public:
                        bool HasEventHandler(const ASString& eventName, bool capture) const;
                        SPtr<Event> CreateEventObject(const ASString& eventName, bool bubbles = false, bool cancelable = false);

                    protected:
                        bool DispatchSingleEvent(Event* event, bool capture);

                    private:
                        unsigned char unknown040[0x18];
                    };
                }

                namespace fl_display
                {
                    // src: PDB 1.10.155 (class, base, members Content and a gap, ExecuteInitEvent)
                    class LoaderInfo : public fl_events::EventDispatcher
                    {
                    public:
                        void ExecuteInitEvent(GFx::DisplayObject* obj);

                    private:
                        unsigned char unknown058[0x8];
                        SPtr<DisplayObject> Content;
                    };
                }
            }

            // src: PDB 1.10.155 (class, base, members pAS3CollectiblePtr and pAS3RawPtr, the virtual slots up to
            // CreateASInstance, GetAS3Obj); a pointer with its low bit set is read without it
            class AvmDisplayObj : public AvmDisplayObjBase
            {
            public:
                virtual ~AvmDisplayObj();
                virtual void* ToAvmInteractiveObjBase();
                virtual void* ToAvmSpriteBase();
                virtual void* ToAvmButttonBase();
                virtual void* ToAvmTextFieldBase();
                virtual void* ToAvmDispContainerBase();
                virtual const char* GetAbsolutePath(void*) const;
                virtual bool HasEventHandler(const void*) const;
                virtual bool OnEvent(const void*);
                virtual void OnEventLoad();
                virtual void OnEventUnload();
                virtual bool OnUnloading(bool);
                virtual void Bind(GFx::DisplayObject*);
                virtual void OnRemoved(bool);
                virtual unsigned int CreateASInstance(bool execute);

                Instances::fl_display::DisplayObject* GetAS3Obj() const
                {
                    union
                    {
                        unsigned __int64 v;
                        Instances::fl_display::DisplayObject* p;
                    } u;
                    u.p = pAS3RawPtr ? pAS3RawPtr : pAS3CollectiblePtr.GetPtr();
                    if (u.v & 1)
                        u.v -= 1;
                    return u.p;
                }

                SPtr<Instances::fl_display::DisplayObject> pAS3CollectiblePtr;
                Instances::fl_display::DisplayObject* pAS3RawPtr;
            };

            // an Avm part of a display object, or nothing for no display object
            inline AvmDisplayObj* ToAvmDisplayObj(GFx::DisplayObject* po)
            {
                if (!po)
                    return 0;
                return static_cast<AvmDisplayObj*>(po->GetAvmObjImpl());
            }

            namespace Instances
            {
                namespace fl_display
                {
                    // written after the Scaleform GFx 4.3 source: the "init" event name is the VM's built-in string; a
                    // loaded display object gets its ActionScript instance made and becomes the content; the event is
                    // sent only when somebody listens
                    void LoaderInfo::ExecuteInitEvent(GFx::DisplayObject* obj)
                    {
                        ASVM& asvm = static_cast<ASVM&>(GetVM());
                        ASString evtName(asvm.GetBuiltin(AS3Builtin_init));
                        if (obj)
                        {
                            ToAvmDisplayObj(obj)->CreateASInstance(true);
                            Content = ToAvmDisplayObj(obj)->GetAS3Obj();
                        }
                        if (HasEventHandler(evtName, false))
                        {
                            SPtr<fl_events::Event> efe = CreateEventObject(evtName);
                            efe->Target = this;
                            DispatchSingleEvent(efe, false);
                        }
                    }
                }
            }
        }
    }
}
}   // namespace f4m_142250bb0

// @f4 0x142250d00
namespace f4m_142250d00 {
namespace Scaleform {
namespace GFx {

// A shared string in the engine's string table.
class ASStringNode
{
public:
	void AddRef() { ++RefCount; }
	void Release()
	{
		if (--RefCount == 0)
			ReleaseNode();
	}
	void ReleaseNode();

private:
	char pad00[0x18];

public:
	int32_t RefCount;  // 0x18
};

namespace AS3 {

template <unsigned N>
class RefCountBaseGC;

void FUN_1420c6790(const RefCountBaseGC<328>* self);

// The reference counter every garbage-collected engine object starts with.
template <unsigned N>
class RefCountBaseGC
{
public:
	RefCountBaseGC() : RefCount(1) {}

	void Release()
	{
		if (!(((uintptr_t)this) & 1) && (RefCount & 0x3FFFFF) != 0) {
			--RefCount;
			FUN_1420c6790(this);
		}
	}

private:
	char pad00[0x20];

public:
	uint32_t RefCount;  // 0x20

private:
	char pad24[4];
};

// A counted reference to a garbage-collected object.
template <class T>
class SPtr
{
public:
	SPtr() : pObject(0) {}

	~SPtr()
	{
		if (pObject)
			pObject->Release();
	}

	operator T*() const { return pObject; }
	T* operator->() const { return pObject; }

	SPtr& SetPtr(T* p);

	T* pObject;  // 0x00
};

// A string handed out by the string table; holds its node for as long as it lives.
class ASString
{
public:
	ASString(ASStringNode* node) : pNode(node) { pNode->AddRef(); }

	~ASString() { pNode->Release(); }

	ASStringNode* pNode;  // 0x00
};

class GlobalContext;
class StringManager;

class VM
{
public:
private:
	char pad00[0x80];

public:
	GlobalContext* pGlobalCtxt;  // 0x80
};

class GlobalContext
{
public:
private:
	char pad00[0x2d0];

public:
	StringManager* pStringManager;  // 0x2d0
};

// Owns the shared strings; the entry for the event name is kept here.
class StringManager
{
public:
private:
	char pad00[0x2b0];

public:
	ASStringNode* pOpenEventName;  // 0x2b0
};

namespace Instances {

class VMAppDomain;

namespace fl {

class Object : public RefCountBaseGC<328>
{
};

}  // namespace fl

namespace fl_display {

class DisplayObject;
class Loader;

}  // namespace fl_display

namespace fl_events {

class Event;

class EventDispatcher : public Instances::fl::Object
{
public:
	SPtr<Event> FUN_14221f1a0(const ASString& evtName, bool a, bool b);

protected:
	bool DispatchSingleEvent(Event* pEvent, bool b);
};

bool FUN_142222300(const EventDispatcher* self, const ASString& evtName, bool b);
void FUN_1420c6790(const RefCountBaseGC<328>* self);

class Event : public Instances::fl::Object
{
public:
private:
	char pad00[0x28];

public:
	SPtr<Object> pTarget;  // 0x50
};

}  // namespace fl_events

namespace fl_display {

class LoaderInfo : public fl_events::EventDispatcher
{
public:
	void ExecuteOpenEvent();

private:
	VM* pVM;  // 0x28

	char pad30[0x28];

	uint32_t BytesLoaded;                                  // 0x58
	uint32_t BytesTotal;                                   // 0x5c
	SPtr<fl_display::DisplayObject> Content;               // 0x60
	SPtr<fl_display::Loader> pLoader;                      // 0x68
	SPtr<VMAppDomain> AppDomain;                           // 0x70
};

// Reports the open event of the loaded content to its listeners.
void LoaderInfo::ExecuteOpenEvent()  // src: PC_PDB_2019 0x142250d00
{
	ASString evtName(pVM->pGlobalCtxt->pStringManager->pOpenEventName);
	if (FUN_142222300(this, evtName, false)) {
		SPtr<fl_events::Event> efe = FUN_14221f1a0(evtName, false, false);
		efe->pTarget.SetPtr(this);
		DispatchSingleEvent(efe, false);
	}
}

}  // namespace fl_display

}  // namespace Instances

}  // namespace AS3

}  // namespace GFx
}  // namespace Scaleform
}   // namespace f4m_142250d00

// @f4 0x142250dc0
namespace f4m_142250dc0 {
// src: PC_PDB_2019 0x142250dc0
// LoaderInfo::ExecuteProgressEvent: record the progress and send a "progress" event to the listeners.

namespace Scaleform {
namespace GFx {

class ASStringNode
{
public:
    void ReleaseNode();

    void AddRef() { ++RefCount; }
    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }

    const char* pData;
    void* pManager;
    ASStringNode* pNextAlloc;
    int RefCount;
};

class ASString
{
public:
    explicit ASString(ASStringNode* node) : pNode(node) { pNode->AddRef(); }
    ~ASString() { pNode->Release(); }

    ASStringNode* pNode;
};

namespace AS3 {

enum BuiltinType
{
    AS3Builtin_progress = 84
};

class StringManager
{
public:
    ASString GetBuiltin(BuiltinType t) const { return ASString(Builtins[t]); }

    ASStringNode* Builtins[AS3Builtin_progress + 1];
};

class VM
{
public:
    StringManager& GetStringManager() const { return *pStringManager; }

    void* pVTable;
    char unk08[0x2d0 - 0x08];
    StringManager* pStringManager;
};

class Traits
{
public:
    VM& GetVM() const { return *pVM; }

    char unk00[0x80];
    VM* pVM;
};

template <int Stat>
class RefCountBaseGC
{
public:
    virtual ~RefCountBaseGC();

    void Release() const
    {
        if ((RefCount & 0x3fffff) != 0)
        {
            --RefCount;
            ReleaseInternal();
        }
    }

private:
    void ReleaseInternal() const;

public:
    void* pRCC;
    void* pNext;
    void* pPrev;
    mutable unsigned int RefCount;
};

namespace Instances {
namespace fl {

class Object : public RefCountBaseGC<328>
{
public:
    VM& GetVM() const { return pTraits->GetVM(); }

    Traits* pTraits;
};

}
}

template <class T>
class SPtr
{
public:
    ~SPtr()
    {
        if (pObject)
        {
            if ((reinterpret_cast<size_t>(pObject) & 1) == 0)
                pObject->Release();
        }
    }

    SPtr& SetPtr(T* p);
    SPtr& operator=(T* p) { return SetPtr(p); }
    T* operator->() const { return pObject; }
    T* GetPtr() const { return pObject; }

    T* pObject;
};

namespace Instances {
namespace fl_events {

class Event : public fl::Object
{
public:
    char unk30[0x50 - 0x30];
    SPtr<fl::Object> Target;
};

class ProgressEvent : public Event
{
public:
    char unk58[0x60 - 0x58];
    unsigned __int64 BytesLoaded;
    unsigned __int64 BytesTotal;
};

class EventDispatcher : public fl::Object
{
public:
    bool HasEventHandler(const ASString& type, bool useCapture) const;
    SPtr<ProgressEvent> CreateProgressEventObject(const ASString& type);

protected:
    bool DispatchSingleEvent(Event* evt, bool inCapture);

public:
    char unk30[0x58 - 0x30];
};

}

namespace fl_display {

class LoaderInfo : public fl_events::EventDispatcher
{
public:
    void ExecuteProgressEvent(unsigned __int64 bytesLoaded, unsigned __int64 totalBytes);

    unsigned long BytesLoaded;
    unsigned long BytesTotal;
};

void LoaderInfo::ExecuteProgressEvent(unsigned __int64 bytesLoaded, unsigned __int64 totalBytes)
{
    ASString evtName(GetVM().GetStringManager().GetBuiltin(AS3Builtin_progress));
    if (HasEventHandler(evtName, false))
    {
        SPtr<fl_events::ProgressEvent> evt = CreateProgressEventObject(evtName);
        evt->Target = this;
        BytesLoaded = static_cast<unsigned long>(bytesLoaded);
        BytesTotal = static_cast<unsigned long>(totalBytes);
        evt->BytesLoaded = bytesLoaded;
        evt->BytesTotal = totalBytes;
        DispatchSingleEvent(evt.GetPtr(), false);
    }
}

}
}
}
}
}
}   // namespace f4m_142250dc0

// @f4 0x142250ea0
namespace f4m_142250ea0 {
// src: PC_PDB_2019 0x142250ea0 (function name, class names)
// src: PDB 1.10.155 (member, parameter, local and helper names, layouts, base classes, virtual slots, enum values)
namespace Scaleform
{
    struct AllocInfo;

    // src: PDB 1.10.155 (class and its first slots)
    class MemoryHeap
    {
    public:
        virtual ~MemoryHeap();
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
        virtual void Free(void* memory) = 0;
    };

    extern MemoryHeap* DAT_146577eb0;   // Memory::pGlobalHeap (src: PDB 1.10.155)

    // src: PDB 1.10.155 (members, HeapType, GetData)
    class String
    {
    public:
        enum HeapType
        {
            HT_Mask = 3
        };

        struct DataDesc
        {
            void Release()
            {
                if (_InterlockedDecrement(&RefCount) == 0)
                {
                    DAT_146577eb0->Free(this);
                }
            }

            unsigned __int64 Size;
            long RefCount;
            char Data[1];
        };

        String(const char* text);
        ~String() { GetData()->Release(); }

        DataDesc* GetData() const { return reinterpret_cast<DataDesc*>(HeapTypeBits & ~(unsigned __int64)HT_Mask); }

        unsigned __int64 HeapTypeBits;
    };

    namespace GFx
    {
        class MovieDefImpl;

        // src: PDB 1.10.155 (members, slots, ResourceType)
        class Resource
        {
        public:
            enum ResourceType
            {
                RT_CharacterDef_Bit = 0x80,
                RT_TypeCode_Mask = 0xff00,
                RT_TypeCode_Shift = 8
            };

            virtual ~Resource();
            virtual void unknown008();
            virtual unsigned int GetResourceTypeCode() const;

            void Release();
            ResourceType GetResourceType() const
            {
                return ResourceType((GetResourceTypeCode() & RT_TypeCode_Mask) >> RT_TypeCode_Shift);
            }

            long RefCount;
            void* pLib;
        };

        // src: PDB 1.10.155 (base)
        class CharacterDef : public Resource
        {
        };

        // src: PDB 1.10.155 (members, GetOwnerDefImpl; the two-member union as its used member plus a gap)
        class ResourceBinding
        {
        public:
            MovieDefImpl* GetOwnerDefImpl() const { return pOwnerDefImpl; }

            uint8_t unknown000[0x48];
            union
            {
                MovieDefImpl* pOwnerDefImpl;
                uint8_t unknown048[0x8];
            };
        };

        // src: PDB 1.10.155 (members)
        struct CharacterCreateInfo
        {
            CharacterDef* pCharDef;
            MovieDefImpl* pBindDefImpl;
            Resource* pResource;
        };

        // src: PDB 1.10.155 (members, Release, ReleaseNode)
        struct ASStringNode
        {
            void ReleaseNode();
            void Release()
            {
                if (--RefCount == 0)
                {
                    ReleaseNode();
                }
            }

            const char* pData;
            uint8_t unknown008[0x10];
            unsigned long RefCount;
            unsigned long HashFlags;
            unsigned int Size;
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

        // src: PDB 1.10.155 (base, destructor)
        class ASString : public ASConstString
        {
        public:
            ~ASString() { pNode->Release(); }
        };
    }

    template <class> class Ptr;

    // src: PDB 1.10.155 (member, destructor, GetPtr, operator->)
    template <>
    class Ptr<GFx::Resource>
    {
    public:
        Ptr() : pObject(0) {}
        ~Ptr()
        {
            if (pObject)
            {
                pObject->Release();
            }
        }

        GFx::Resource* operator->() const { return pObject; }
        GFx::Resource* GetPtr() const { return pObject; }

        GFx::Resource* pObject;
    };

    namespace GFx
    {
        // src: PDB 1.10.155 (members)
        struct ResourceBindData
        {
            Ptr<Resource> pResource;
            ResourceBinding* pBinding;

            ResourceBindData() : pBinding(0) {}
        };

        // src: PDB 1.10.155 (FindExportedResource)
        class MovieImpl
        {
        public:
            bool FindExportedResource(MovieDefImpl* owner, ResourceBindData* result, const String& exportName);
        };

        // src: PDB 1.10.155 (member)
        class ASMovieRootBase
        {
        public:
            uint8_t unknown000[0x10];
            MovieImpl* pMovieImpl;
        };

        namespace AS3
        {
            // src: PDB 1.10.155 (member, GetPtr)
            template <class T>
            class SPtr
            {
            public:
                T* GetPtr() const { return pObject; }

                T* pObject;
            };

            // src: PDB 1.10.155 (size)
            class VM
            {
            public:
                uint8_t unknown000[0x2d0];
            };

            // src: PDB 1.10.155 (base)
            class MovieRoot : public ASMovieRootBase
            {
            };

            // src: PDB 1.10.155 (base, member, GetMovieImpl)
            class ASVM : public VM
            {
            public:
                MovieImpl* GetMovieImpl() const { return pMovieRoot->pMovieImpl; }

                MovieRoot* pMovieRoot;
            };

            // src: PDB 1.10.155 (slots 1 and 5, QNameFormat, members, GetVM, GetParent, IsAbcObject, IsUserDefined)
            class Traits
            {
            public:
                enum QNameFormat
                {
                    qnfWithColons = 0,
                    qnfWithDot = 1
                };

                virtual void unknown000();
                virtual ~Traits();
                virtual void unknown010();
                virtual void unknown018();
                virtual void unknown020();
                virtual ASString GetQualifiedName(QNameFormat style) const = 0;

                VM& GetVM() const { return *pVM; }
                const Traits* GetParent() const { return pParent.GetPtr(); }
                // flag bit 4 marks traits that come from ABC byte code
                bool IsAbcObject() const { return (Flags & 0x10) != 0; }
                bool IsUserDefined() const { return IsAbcObject(); }

                uint8_t unknown008[0x68];
                __int64 Flags;
                uint8_t unknown078[0x8];
                VM* pVM;
                uint8_t unknown088[0x8];
                SPtr<const Traits> pParent;
            };

            // src: PDB 1.10.155 (member, GetTraits, GetVM)
            class Object
            {
            public:
                const Traits& GetTraits() const { return *pTraits.GetPtr(); }
                VM& GetVM() const { return GetTraits().GetVM(); }

                uint8_t unknown000[0x28];
                SPtr<Traits> pTraits;
            };

            namespace Instances
            {
                namespace fl_events
                {
                    // src: PDB 1.10.155 (base)
                    class EventDispatcher : public Object
                    {
                    };
                }

                namespace fl_display
                {
                    // src: PDB 1.10.155 (base, FindLibarySymbol)
                    class DisplayObject : public fl_events::EventDispatcher
                    {
                    public:
                        bool FindLibarySymbol(CharacterCreateInfo* pccinfo, MovieDefImpl* pdefImpl) const;
                    };

                    bool DisplayObject::FindLibarySymbol(CharacterCreateInfo* pccinfo, MovieDefImpl* pdefImpl) const
                    {
                        ASVM& vm = static_cast<ASVM&>(GetVM());
                        pccinfo->pCharDef = 0;
                        pccinfo->pResource = 0;
                        pccinfo->pBindDefImpl = pdefImpl;

                        // walk up the class chain until some class is bound to an exported symbol
                        const Traits* traits = &GetTraits();
                        while (traits && traits->IsUserDefined() && !pccinfo->pCharDef && !pccinfo->pResource)
                        {
                            ASString className = traits->GetQualifiedName(Traits::qnfWithDot);
                            ResourceBindData resBindData;
                            if (vm.GetMovieImpl()->FindExportedResource(pdefImpl, &resBindData, className.ToCStr()))
                            {
                                if (resBindData.pResource->GetResourceType() & Resource::RT_CharacterDef_Bit)
                                {
                                    pccinfo->pCharDef = static_cast<CharacterDef*>(resBindData.pResource.GetPtr());
                                }
                                else
                                {
                                    pccinfo->pResource = resBindData.pResource.GetPtr();
                                }
                                pccinfo->pBindDefImpl = resBindData.pBinding->GetOwnerDefImpl();
                            }
                            else
                            {
                                traits = traits->GetParent();
                            }
                        }
                        return pccinfo->pCharDef != 0 || pccinfo->pResource != 0;
                    }
                }
            }
        }
    }
}
}   // namespace f4m_142250ea0
