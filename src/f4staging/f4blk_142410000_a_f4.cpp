// src/f4staging/f4blk_142410000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x14241ad10
namespace f4m_14241ad10 {
// src: PC_PDB_2019 0x14241ad10 (function name, parameter names, local names path, val and result)
// src: PDB 1.10.155 (class, struct, union, enumeration, member, method and enumerator names, layouts and template arguments of the stand-in types; the gaps and the virtual slots before the ones called are named by offset)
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

    // src: PDB 1.10.155 (class, Free)
    class Memory
    {
    public:
        static void Free(void* block) { DAT_146577eb0->Free(block); }
    };

    // src: PDB 1.10.155 (structs AtomicOpsRawBase, AtomicOpsRaw_4ByteImpl, AtomicOpsRaw_DefImpl<AtomicOpsRaw_4ByteImpl>,
    // AtomicOpsRaw<4> and the class template AtomicOps with its ExchangeAdd_NoSync); the raw layers are the library's
    // atomic back ends, written with the intrinsic at the lowest level
    struct AtomicOpsRawBase
    {
    };

    struct AtomicOpsRaw_4ByteImpl : public AtomicOpsRawBase
    {
        static long ExchangeAdd_NoSync(volatile long* target, long delta) { return _InterlockedExchangeAdd(target, delta); }
    };

    template <class Impl>
    struct AtomicOpsRaw_DefImpl : public Impl
    {
    };

    template <int Width>
    struct AtomicOpsRaw;

    template <>
    struct AtomicOpsRaw<4> : public AtomicOpsRaw_DefImpl<AtomicOpsRaw_4ByteImpl>
    {
    };

    template <class Operand>
    class AtomicOps
    {
    public:
        typedef AtomicOpsRaw<sizeof(Operand)> Raw;

        union ValueAndRaw
        {
            Operand asValue;
            long asRaw;
        };

        static Operand ExchangeAdd_NoSync(volatile Operand* target, Operand delta)
        {
            ValueAndRaw amount;

            amount.asValue = delta;
            amount.asRaw = Raw::ExchangeAdd_NoSync(target, amount.asRaw);
            return amount.asValue;
        }
    };

    // src: PDB 1.10.155 (class, the nested DataDesc with its members Size, RefCount and Data and its Release, the heap
    // types, the data union, the default constructor, the destructor, GetData, the conversion to a C string): a counted
    // string whose data pointer carries the heap type in its low two bits
    class String
    {
    public:
        struct DataDesc
        {
            void Release()
            {
                if (AtomicOps<long>::ExchangeAdd_NoSync(&RefCount, -1) - 1 == 0)
                    Memory::Free(this);
            }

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

        typedef union
        {
            DataDesc* pData;
            unsigned __int64 HeapTypeBits;
        } DataDescUnion;

        String();
        ~String() { GetData()->Release(); }

        DataDesc* GetData() const
        {
            DataDescUnion word;

            word.pData = pData;
            word.HeapTypeBits = (word.HeapTypeBits & ~static_cast<unsigned __int64>(HT_Mask));
            return word.pData;
        }
        operator const char*() const { return GetData()->Data; }

    private:
        union
        {
            DataDesc* pData;
            unsigned __int64 HeapTypeBits;
        };
    };

    template <class Picked>
    class Pickable;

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

        // src: PDB 1.10.155 (class, base)
        class ASConstString : protected ASStringNodeHolder
        {
        public:
            explicit ASConstString(ASStringNode* node) : ASStringNodeHolder(node) {}
        };

        // src: PDB 1.10.155 (class, base, the constructors from a node and from another string, the destructor)
        class ASString : public ASConstString
        {
        public:
            explicit ASString(ASStringNode* node) : ASConstString(node) { pNode->AddRef(); }
            ASString(const ASString& other) : ASConstString(other.pNode) { pNode->AddRef(); }
            ~ASString() { pNode->Release(); }
        };

        // src: PDB 1.10.155 (class, CreateString from a C string, CreateStringNode)
        class ASStringManager
        {
        public:
            // an interned string of a C string
            ASString CreateString(const char* text) { return ASString(CreateStringNode(text)); }

            ASStringNode* CreateStringNode(const char*);
        };

        // src: PDB 1.10.155 (class template, members Builtins, pStringManager and pStaticStrings, CreateString from a
        // C string)
        template <class Builtin, unsigned int Count>
        class ASStringBuiltinManagerT
        {
        public:
            ASString CreateString(const char* text) const { return pStringManager->CreateString(text); }

        private:
            ASStringNodeHolder Builtins[Count];
            ASStringManager* pStringManager;
            const char** pStaticStrings;
        };

        class Movie;
        class InteractiveObject;
        class Sprite;
        class AvmDisplayObjBase;

        // src: PDB 1.10.155 (class, the character-type enumeration and its first five enumerators)
        class CharacterDef
        {
        public:
            enum CharacterDefType
            {
                Unknown = 0,
                Shape = 1,
                MovieData = 2,
                Sprite = 3,
                TextField = 4
            };
        };

        // src: PDB 1.10.155 (class, members pParent, Flags and AvmObjOffset, the virtual slots up to GetType, GetParent,
        // IsSprite, CharToSprite, GetAvmObjImpl); the sprite flag is 0x400 (a literal, the PDB lacks the enumerator);
        // the members between are gaps
        class DisplayObjectBase
        {
        public:
            virtual ~DisplayObjectBase();
            virtual void unknownVirtual008();
            virtual void unknownVirtual010();
            virtual void unknownVirtual018();
            virtual void unknownVirtual020();
            virtual void unknownVirtual028();
            virtual void unknownVirtual030();
            virtual void unknownVirtual038();
            virtual void unknownVirtual040();
            virtual void unknownVirtual048();
            virtual void unknownVirtual050();
            virtual void unknownVirtual058();
            virtual void unknownVirtual060();
            virtual void unknownVirtual068();
            virtual void unknownVirtual070();
            virtual void unknownVirtual078();
            virtual void unknownVirtual080();
            virtual void unknownVirtual088();
            virtual void unknownVirtual090();
            virtual void unknownVirtual098();
            virtual void unknownVirtual0a0();
            virtual void unknownVirtual0a8();
            virtual void unknownVirtual0b0();
            virtual void unknownVirtual0b8();
            virtual void unknownVirtual0c0();
            virtual void unknownVirtual0c8();
            virtual void unknownVirtual0d0();
            virtual void unknownVirtual0d8();
            virtual void unknownVirtual0e0();
            virtual void unknownVirtual0e8();
            virtual void unknownVirtual0f0();
            virtual void unknownVirtual0f8();
            virtual void unknownVirtual100();
            virtual void unknownVirtual108();
            virtual void unknownVirtual110();
            virtual void unknownVirtual118();
            virtual void unknownVirtual120();
            virtual void unknownVirtual128();
            virtual void unknownVirtual130();
            virtual void unknownVirtual138();
            virtual void unknownVirtual140();
            virtual void unknownVirtual148();
            virtual void unknownVirtual150();
            virtual void unknownVirtual158();
            virtual void unknownVirtual160();
            virtual void unknownVirtual168();
            virtual void unknownVirtual170();
            virtual void unknownVirtual178();
            virtual void unknownVirtual180();
            virtual void unknownVirtual188();
            virtual void unknownVirtual190();
            virtual void unknownVirtual198();
            virtual void unknownVirtual1a0();
            virtual void unknownVirtual1a8();
            virtual void unknownVirtual1b0();
            virtual void unknownVirtual1b8();
            virtual void unknownVirtual1c0();
            virtual void unknownVirtual1c8();
            virtual void unknownVirtual1d0();
            virtual void unknownVirtual1d8();
            virtual void unknownVirtual1e0();
            virtual void unknownVirtual1e8();
            virtual void unknownVirtual1f0();
            virtual void unknownVirtual1f8();
            virtual void unknownVirtual200();
            virtual void unknownVirtual208();
            virtual void unknownVirtual210();
            virtual void unknownVirtual218();
            virtual void unknownVirtual220();
            virtual void unknownVirtual228();
            virtual void unknownVirtual230();
            virtual void unknownVirtual238();
            virtual void unknownVirtual240();
            virtual void unknownVirtual248();
            virtual void unknownVirtual250();
            virtual void unknownVirtual258();
            virtual void unknownVirtual260();
            virtual void unknownVirtual268();
            virtual void unknownVirtual270();
            virtual void unknownVirtual278();
            virtual void unknownVirtual280();
            virtual CharacterDef::CharacterDefType GetType() const;

            InteractiveObject* GetParent() const { return pParent; }

            bool IsSprite() const { return (Flags & 0x400) != 0; }

            Sprite* CharToSprite();

            AvmDisplayObjBase* GetAvmObjImpl();

        private:
            unsigned char unknown008[0x30];
            InteractiveObject* pParent;
            unsigned char unknown040[0x2a];
            unsigned short Flags;
            unsigned char BlendMode;
            unsigned char AvmObjOffset;
        };

        // the AS-side object sits AvmObjOffset four-byte words into the display object (the library's own
        // force-inline marker)
        __forceinline AvmDisplayObjBase* DisplayObjectBase::GetAvmObjImpl()
        {
            return reinterpret_cast<AvmDisplayObjBase*>(reinterpret_cast<unsigned int*>(this) + AvmObjOffset);
        }

        // src: PDB 1.10.155 (class, base, GetAbsolutePath)
        class DisplayObject : public DisplayObjectBase
        {
        public:
            const char* GetAbsolutePath(String*) const;
        };

        // src: PDB 1.10.155 (class, base)
        class InteractiveObject : public DisplayObject
        {
        };

        // src: PDB 1.10.155 (class, base)
        class DisplayObjContainer : public InteractiveObject
        {
        };

        // src: PDB 1.10.155 (class, base)
        class Sprite : public DisplayObjContainer
        {
        };

        // a sprite's own view of a display object, or none (the library's own force-inline marker)
        __forceinline Sprite* DisplayObjectBase::CharToSprite()
        {
            return IsSprite() ? static_cast<Sprite*>(this) : 0;
        }

        // src: PDB 1.10.155 (class, base, SetCandidateListFont, IsIMEEnabled)
        class TextField : public InteractiveObject
        {
        public:
            void SetCandidateListFont(Sprite*);
            bool IsIMEEnabled() const;
        };

        // src: PDB 1.10.155 (class, the virtual slots up to IsMovieActive, DoFinalize, EnableIME)
        class IMEManagerBase
        {
        public:
            virtual ~IMEManagerBase();
            virtual void unknownVirtual008();
            virtual void unknownVirtual010();
            virtual void unknownVirtual018();
            virtual void unknownVirtual020();
            virtual void unknownVirtual028();
            virtual void unknownVirtual030();
            virtual void unknownVirtual038();
            virtual void unknownVirtual040();
            virtual void unknownVirtual048();
            virtual void unknownVirtual050();
            virtual void unknownVirtual058();
            virtual void unknownVirtual060();
            virtual void unknownVirtual068();
            virtual void unknownVirtual070();
            virtual void unknownVirtual078();
            virtual void unknownVirtual080();
            virtual void unknownVirtual088();
            virtual void unknownVirtual090();
            virtual void unknownVirtual098();
            virtual void unknownVirtual0a0();
            virtual void unknownVirtual0a8();
            virtual void unknownVirtual0b0();
            virtual void unknownVirtual0b8();
            virtual void unknownVirtual0c0();
            virtual void unknownVirtual0c8();
            virtual void unknownVirtual0d0();
            virtual void unknownVirtual0d8();
            virtual void unknownVirtual0e0();
            virtual void unknownVirtual0e8();
            virtual bool IsMovieActive(Movie*) const;

            void DoFinalize();
            void EnableIME(bool);
        };

        // src: PDB 1.10.155 (class, member pimeManager, the virtual slots up to its last, among them HandleFocus,
        // GetIMEManager); the members before pimeManager are one gap
        class ASIMEManager
        {
        public:
            virtual ~ASIMEManager();
            virtual void unknownVirtual008();
            virtual void unknownVirtual010();
            virtual void unknownVirtual018();
            virtual void unknownVirtual020();
            virtual void unknownVirtual028();
            virtual void unknownVirtual030();
            virtual void unknownVirtual038();
            virtual void unknownVirtual040();
            virtual void unknownVirtual048();
            virtual void unknownVirtual050();
            virtual void unknownVirtual058();
            virtual void unknownVirtual060();
            virtual void unknownVirtual068();
            virtual void unknownVirtual070();
            virtual void unknownVirtual078();
            virtual InteractiveObject* HandleFocus(Movie*, InteractiveObject*, InteractiveObject*, InteractiveObject*);
            virtual void unknownVirtual088();
            virtual void unknownVirtual090();
            virtual void unknownVirtual098();
            virtual void unknownVirtual0a0();
            virtual void unknownVirtual0a8();
            virtual void unknownVirtual0b0();
            virtual void unknownVirtual0b8();

            IMEManagerBase* GetIMEManager() { return pimeManager; }

        private:
            unsigned char unknown008[0x90];

        public:
            IMEManagerBase* pimeManager;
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

            // src: PDB 1.10.155 (class template, member RefCount, the state enumerators, the first three virtual slots,
            // Release, IsRefCntZero, Decrement, ReleaseInternal); the reference count is the low 22 bits (a literal, the
            // PDB lacks the enumerator); the collector links before it are one gap; the strong pointer is a friend, as in
            // the library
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
                bool IsRefCntZero() const { return (RefCount & 0x3fffffu) == 0; }
                unsigned Decrement() const { return (--RefCount) & 0x3fffffu; }
                void ReleaseInternal() const;

                void Release() const;

                unsigned char unknown008[0x18];
                mutable unsigned long RefCount;
            };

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

            // src: PDB 1.10.155 (class template, member pObject, the destructor, GetPtr, operator*, Release); a pointer
            // with its low bit set holds no reference
            template <class Pointee>
            class SPtr
            {
            public:
                ~SPtr() { Release(); }

                Pointee* GetPtr() const { return pObject; }
                Pointee& operator*() const { return *pObject; }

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

                mutable Pointee* pObject;
            };

            // src: PDB 1.10.155 (class, member Result, the constructor, the copy constructor, the destructor, the
            // conversion to bool)
            class CheckResult
            {
            public:
                CheckResult(bool outcome) : Result(outcome) {}
                CheckResult(const CheckResult& source) : Result(source.Result) {}
                ~CheckResult() {}

                operator bool() const { return Result; }

            private:
                bool Result;
            };

            class Traits;
            class WeakProxy;
            class Multiname;
            class Value;

            // src: PDB 1.10.155 (class, base, the virtual slots SetProperty and GetProperty); its members are one gap
            class Object : public GASRefCountBase
            {
            public:
                virtual CheckResult SetProperty(const Multiname&, const Value&);
                virtual CheckResult GetProperty(const Multiname&, Value&);

            private:
                unsigned char unknown028[0x18];
            };

            namespace Instances
            {
                namespace fl
                {
                    class Namespace;
                }
            }

            // src: PDB 1.10.155 (class, members Flags, Bonus and value, the kind enumerators, the union Extra with its
            // constructor, the unions V1U, V2U and VU, the struct VStruct, the default constructor, the constructor from a
            // string, the destructor, GetKind, IsWeakRef, IsRefCounted, ReleaseInternal, ReleaseWeakRef, Release)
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
                    kString = 10
                };

                // the library's own force-inline marker
                __forceinline Value() : Flags(kUndefined) {}

                Value(const ASString&);

                ~Value()
                {
                    Release();
                }

                // the kind lives in the low five flag bits (a literal, the PDB lacks the mask enumerator)
                // the library declares GetKind force-inlined
                __forceinline KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }

                // the weak-reference bit is 0x200 (a literal, the PDB lacks the enumerator)
                bool IsWeakRef() const { return (Flags & 0x200) != 0; }

                static bool IsRefCounted(const KindType kind) { return kind > kClassTraits; }
                bool IsRefCounted() const { return IsRefCounted(GetKind()); }

            private:
                void ReleaseInternal();
                void ReleaseWeakRef();

                // the library's own force-inline marker
                __forceinline void Release()
                {
                    if (IsRefCounted())
                    {
                        if (IsWeakRef())
                            ReleaseWeakRef();
                        else
                            ReleaseInternal();
                    }
                }

                union Extra
                {
                    Extra() : pWeakProxy(0) {}

                    WeakProxy* pWeakProxy;
                };

                union V1U
                {
                    bool VBool;
                    long VInt;
                    unsigned long VUInt;
                    ASStringNode* VStr;
                    Object* VObj;
                    Instances::fl::Namespace* VNs;
                };

                union V2U
                {
                    Object* VObj;
                    const Traits* pTraits;
                };

                struct VStruct
                {
                    V1U _1;
                    V2U _2;
                };

                union VU
                {
                    double VNumber;
                    VStruct VS;
                };

                unsigned long Flags;
                Extra Bonus;
                VU value;
            };

            namespace Abc
            {
                // src: PDB 1.10.155 (enumeration, its first enumerator)
                enum MultinameKind
                {
                    MN_QName = 0
                };
            }

            // src: PDB 1.10.155 (class, members Kind, Obj and Name, the constructor from a namespace and a name)
            class Multiname
            {
            public:
                Multiname(Instances::fl::Namespace&, const Value&);

            private:
                Abc::MultinameKind Kind;
                SPtr<GASRefCountBase> Obj;
                Value Name;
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
                    // src: PDB 1.10.155 (class, base); its members are left out
                    class EventDispatcher : public fl::Object
                    {
                    };
                }

                namespace fl_display
                {
                    // src: PDB 1.10.155 (class, base); its members are left out
                    class DisplayObject : public fl_events::EventDispatcher
                    {
                    };
                }
            }

            // src: PDB 1.10.155 (enumeration, enumerator AS3Builtin_empty_; 65 entries in all)
            enum BuiltinType
            {
                AS3Builtin_empty_ = 0
            };

            // src: PDB 1.10.155 (class, base)
            class StringManager : public ASStringBuiltinManagerT<BuiltinType, 65>
            {
            };

            // src: PDB 1.10.155 (class, member PublicNamespace, GetPublicNamespace); the members around it are gaps
            class VM
            {
            public:
                Instances::fl::Namespace& GetPublicNamespace() const { return *PublicNamespace; }

            private:
                unsigned char unknown000[0x1a8];
                SPtr<Instances::fl::Namespace> PublicNamespace;
                unsigned char unknown1b0[0x120];
            };

            // src: PDB 1.10.155 (class, base)
            class ASVM : public VM
            {
            };

            // src: PDB 1.10.155 (class, member BuiltinsMgr, GetStringManager); the members before it are one gap
            class MovieRoot
            {
            public:
                // the library's own force-inline marker
                __forceinline StringManager* GetStringManager() { return &BuiltinsMgr; }

            private:
                unsigned char unknown000[0x160];
                StringManager BuiltinsMgr;
            };

            // src: PDB 1.10.155 (class, base, members pAS3CollectiblePtr and pAS3RawPtr, GetAS3Root, GetAS3Obj, GetAVM)
            class AvmDisplayObj : public AvmDisplayObjBase
            {
            public:
                MovieRoot* GetAS3Root() const;
                inline Instances::fl_display::DisplayObject* GetAS3Obj() const;
                ASVM* GetAVM();

            private:
                SPtr<Instances::fl_display::DisplayObject> pAS3CollectiblePtr;
                Instances::fl_display::DisplayObject* pAS3RawPtr;
            };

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

            // src: PDB 1.10.155 (class, base)
            class AvmInteractiveObj : public AvmDisplayObj
            {
            };

            // src: PDB 1.10.155 (class, base)
            class AvmDisplayObjContainer : public AvmInteractiveObj
            {
            };

            // src: PDB 1.10.155 (class, base)
            class AvmSprite : public AvmDisplayObjContainer
            {
            };

            // the AS-side sprite of a display object (the library's own force-inline marker)
            __forceinline AvmSprite* ToAvmSprite(InteractiveObject* display)
            {
                return static_cast<AvmSprite*>(static_cast<AvmDisplayObj*>(display->GetAvmObjImpl()));
            }

            // src: PDB 1.10.155 (class, base, the virtual slots HandleFocus and IsCandidateList, GetCandidateListSprite)
            class IMEManager : public ASIMEManager
            {
            public:
                virtual InteractiveObject* HandleFocus(Movie* pmovie, InteractiveObject* poldFocusedItem, InteractiveObject* pnewFocusingItem, InteractiveObject* ptopMostItem);
                virtual bool IsCandidateList(const char*);

                Sprite* GetCandidateListSprite();
            };

            // written after the Scaleform GFx 4.3 source: the focus moving between display objects while the IME is in
            // use; a click on the candidate list, the status window or the language bar keeps the old focus, a text
            // field gets the candidate list font, and the IME is finalized and switched to the new focus
            InteractiveObject* IMEManager::HandleFocus(Movie* pmovie, InteractiveObject* poldFocusedItem, InteractiveObject* pnewFocusingItem, InteractiveObject* ptopMostItem)
            {
                IMEManagerBase* imeBase = GetIMEManager();

                if (!imeBase)
                    return pnewFocusingItem;

                if (imeBase->IsMovieActive(pmovie))
                {
                    // the item under the mouse: a part of the IME's own movie keeps the focus where it was
                    if (ptopMostItem)
                    {
                        String path;
                        ptopMostItem->GetAbsolutePath(&path);
                        if (IsCandidateList(path))
                        {
                            return poldFocusedItem;
                        }

                        InteractiveObject* item = ptopMostItem;
                        Value val;
                        while (item != 0)
                        {
                            Sprite* asSprite = item->CharToSprite();
                            if (asSprite)
                            {
                                AvmSprite* avm = ToAvmSprite(asSprite);
                                Instances::fl_display::DisplayObject* scriptObj = avm->GetAS3Obj();
                                Value result;

                                if (scriptObj)
                                {
                                    if (scriptObj->GetProperty(Multiname(avm->GetAVM()->GetPublicNamespace(),
                                            avm->GetAS3Root()->GetStringManager()->CreateString("IsCandidateList")), result)
                                        || scriptObj->GetProperty(Multiname(avm->GetAVM()->GetPublicNamespace(),
                                            avm->GetAS3Root()->GetStringManager()->CreateString("IsStatusWindow")), result)
                                        || scriptObj->GetProperty(Multiname(avm->GetAVM()->GetPublicNamespace(),
                                            avm->GetAS3Root()->GetStringManager()->CreateString("isLanguageBar")), result))
                                    {
                                        return poldFocusedItem;
                                    }
                                }
                            }

                            item = item->GetParent();
                        }
                    }
                    if (pnewFocusingItem && pnewFocusingItem->GetType() == CharacterDef::TextField)
                    {
                        Sprite* listSprite = GetCandidateListSprite();
                        if (listSprite)
                            ((TextField*)pnewFocusingItem)->SetCandidateListFont(listSprite);
                    }

                    if (poldFocusedItem && poldFocusedItem->GetType() == CharacterDef::TextField)
                    {
                        if (!pnewFocusingItem)
                        {
                            // something else was clicked
                            imeBase->DoFinalize();
                        }
                        else
                        {
                            if (pnewFocusingItem->GetType() == CharacterDef::TextField)
                            {
                                // another text field was clicked
                            }
                            imeBase->DoFinalize();
                        }
                    }

                    bool imeOn = false;
                    bool toText = false;

                    if (pnewFocusingItem)
                    {
                        toText = pnewFocusingItem->GetType() == CharacterDef::TextField;
                        imeOn = toText ? static_cast<TextField*>(pnewFocusingItem)->IsIMEEnabled() : false;
                    }
                    imeBase->EnableIME(pnewFocusingItem && imeOn && toText);
                }
                return pnewFocusingItem;
            }
        }
    }
}
}   // namespace f4m_14241ad10
