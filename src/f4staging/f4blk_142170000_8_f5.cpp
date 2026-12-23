// src/f4staging/f4blk_142170000_8_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <string.h>

// @f4 0x142178ba0
namespace f4m_142178ba0 {
// src: PC_PDB_2019 0x142178ba0 (function name, parameter names, local names str, orig, repl, head and tail)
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

    // src: PDB 1.10.155 (class, the nested DataDesc with its members Size, RefCount and Data and its Release and GetSize,
    // the heap types, the data union, the constructor from text and a length, the destructor, GetData, GetSize, ToCStr):
    // a counted string whose data pointer carries the heap type in its low two bits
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

            // the top bit of the size marks a length equal to the size
            static unsigned __int64 GetLengthFlagBit() { return static_cast<unsigned __int64>(1) << 63; }
            unsigned __int64 GetSize() const { return Size & ~GetLengthFlagBit(); }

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

        String(const char* text, unsigned __int64 count);
        ~String() { GetData()->Release(); }

        DataDesc* GetData() const
        {
            DataDescUnion word;

            word.pData = pData;
            word.HeapTypeBits = (word.HeapTypeBits & ~static_cast<unsigned __int64>(HT_Mask));
            return word.pData;
        }
        const char* ToCStr() const { return GetData()->Data; }
        unsigned __int64 GetSize() const { return GetData()->GetSize(); }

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

        // src: PDB 1.10.155 (class, base, ToCStr, GetSize, GetLength)
        class ASConstString : protected ASStringNodeHolder
        {
        public:
            explicit ASConstString(ASStringNode* node) : ASStringNodeHolder(node) {}

            const char* ToCStr() const { return pNode->pData; }
            unsigned int GetSize() const { return pNode->Size; }
            unsigned int GetLength() const;
        };

        // src: PDB 1.10.155 (class, base, the constructors from a node and from another string, the destructor, the
        // assignment, AssignNode, operator+)
        class ASString : public ASConstString
        {
        public:
            explicit ASString(ASStringNode* node) : ASConstString(node) { pNode->AddRef(); }
            ASString(const ASString& other) : ASConstString(other.pNode) { pNode->AddRef(); }
            ~ASString() { pNode->Release(); }

            void operator=(const ASString& other) { AssignNode(other.pNode); }

            ASString operator+(const ASString&) const;

            // the new node held, the old one let go (the library's own force-inline marker)
            __forceinline void AssignNode(ASStringNode* node)
            {
                node->AddRef();
                pNode->Release();
                pNode = node;
            }
        };

        // src: PDB 1.10.155 (class, member EmptyStringNode, GetEmptyStringNode, CreateString, CreateStringNode); the
        // members before it are one gap
        class ASStringManager
        {
        public:
            // an interned string of a String's text
            ASString CreateString(const String& text) { return ASString(CreateStringNode(text.ToCStr(), text.GetSize())); }

            ASStringNode* CreateStringNode(const char*, unsigned __int64);

            ASStringNode* GetEmptyStringNode() { return &EmptyStringNode; }

        private:
            unsigned char unknown000[0x40];
            ASStringNode EmptyStringNode;
        };

        // src: PDB 1.10.155 (class template, members Builtins, pStringManager and pStaticStrings, CreateString,
        // CreateEmptyString)
        template <class Builtin, unsigned int Count>
        class ASStringBuiltinManagerT
        {
        public:
            ASString CreateString(const String& text) const { return pStringManager->CreateString(text); }
            ASString CreateEmptyString() const { return ASString(pStringManager->GetEmptyStringNode()); }

        private:
            ASStringNodeHolder Builtins[Count];
            ASStringManager* pStringManager;
            const char** pStaticStrings;
        };

        namespace AS3
        {
            struct ThunkInfo;
            class VMAppDomain;

            template <int Id>
            class RefCountCollector;

            class ASRefCountCollector;
            class STPtr;
            class Value;

            // src: PDB 1.10.155 (class template, member RefCount, the state enumerators, the first three virtual slots,
            // AddRef, Release, IsRefCntZero, Increment, Decrement, SetState, ReleaseInternal); the reference count is the
            // low 22 bits, the state bits are 28 to 30 and the to-be-finalized flag is 0x400000 (literals, the PDB lacks
            // the enumerators); the collector links before it are one gap; the strong pointer is a friend, as in the
            // library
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

                bool IsRefCntZero() const { return (RefCount & 0x3fffffu) == 0; }
                void Increment() const { ++RefCount; }
                unsigned Decrement() const { return (--RefCount) & 0x3fffffu; }
                void SetState(States state) const { RefCount = (RefCount & ~(7u << 28)) | ((static_cast<unsigned long>(state) & 7u) << 28); }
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

            // src: PDB 1.10.155 (class template, member pObject, the constructor from a pointer, the destructor, SetPtr,
            // the assignment from a pointer, operator->, operator*, the conversion to a pointer, AddRef, Release); a
            // pointer with its low bit set holds no reference
            template <class Pointee>
            class SPtr
            {
                friend class Value;

            public:
                SPtr(Pointee* object = 0) : pObject(object) { AddRef(); }
                ~SPtr() { Release(); }

                SPtr& operator=(Pointee* object) { return SetPtr(object); }

                SPtr& SetPtr(Pointee* object)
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

            // src: PDB 1.10.155 (class, member Result, the constructor, the copy constructor, the destructor, operator!)
            class CheckResult
            {
            public:
                CheckResult(bool outcome) : Result(outcome) {}
                CheckResult(const CheckResult& source) : Result(source.Result) {}
                ~CheckResult() {}

                bool operator!() const { return !Result; }

            private:
                bool Result;
            };

            class Traits;
            class WeakProxy;

            // src: PDB 1.10.155 (class, base); the members after the reference count are one gap
            class Object : public GASRefCountBase
            {
            private:
                unsigned char unknown028[0x18];
            };

            // src: PDB 1.10.155 (class, base)
            class Instance : public Object
            {
            };

            namespace Instances
            {
                namespace fl
                {
                    class Namespace;
                }
            }

            // src: PDB 1.10.155 (class, members Flags, Bonus and value, the kind enumerators, the union Extra with its
            // constructor, the unions V1U, V2U and VU, the struct VStruct, GetKind, IsString, IsUndefined, IsNull, IsNullOrUndefined, IsObject,
            // GetObjectA, Convert2String, Assign, operator=)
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

                // the kind lives in the low five flag bits (a literal, the PDB lacks the mask enumerator)
                // the library declares GetKind force-inlined
                __forceinline KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }

                Object* GetObjectA() const { return value.VS._1.VObj; }

                bool IsNull() const
                {
                    const KindType kind = GetKind();
                    return (IsObject(kind) || IsString(kind)) && value.VS._1.VObj == 0;
                }

                static bool IsString(const KindType kind) { return kind == kString; }

                static bool IsUndefined(const KindType kind) { return kind == kUndefined; }

                bool IsNullOrUndefined() const { return IsUndefined(GetKind()) || IsNull(); }

                // the object kinds lie between the namespace and the thunk closure
                static bool IsObject(const KindType kind) { return kind > kNamespace && kind < kThunkClosure; }
                bool IsObject() const { return IsObject(GetKind()); }

                CheckResult Convert2String(ASString&) const;

                void Assign(const ASString&);

                Value& operator=(const ASString& text) { Assign(text); return *this; }

            private:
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

            // src: PDB 1.10.155 (enumeration, enumerator AS3Builtin_empty_; 65 entries in all)
            enum BuiltinType
            {
                AS3Builtin_empty_ = 0
            };

            // src: PDB 1.10.155 (class, base)
            class StringManager : public ASStringBuiltinManagerT<BuiltinType, 65>
            {
            };

            // src: PDB 1.10.155 (class, members StringManagerRef and CurrentDomain, GetStringManager, GetCurrentAppDomain,
            // IsOfType); the members between are gaps
            class VM
            {
            public:
                StringManager& GetStringManager() const { return StringManagerRef; }

                bool IsOfType(const Value&, const char*, VMAppDomain&);

                VMAppDomain& GetCurrentAppDomain() const { return *CurrentDomain; }

            private:
                unsigned char unknown000[0x10];
                StringManager& StringManagerRef;
                unsigned char unknown018[0x188];
                SPtr<VMAppDomain> CurrentDomain;
                unsigned char unknown1a8[0x128];
            };

            namespace Instances
            {
                namespace fl
                {
                    // src: PDB 1.10.155 (class, base)
                    class Object : public Instance
                    {
                    };

                    struct real_pcre;

                    // src: PDB 1.10.155 (class, base, members CompRegExp, MatchOffset, MatchLength, Pattern, IsGlobal,
                    // LastIndex, OptionFlags and HasNamedGroups, GetMatchOffset, GetMatchLength, globalGet, AS3exec)
                    class RegExp : public Instances::fl::Object
                    {
                    public:
                        long GetMatchOffset() { return MatchOffset; }
                        long GetMatchLength() { return MatchLength; }

                        void globalGet(bool& flag);
                        void AS3exec(SPtr<Instances::fl::Object>&, const ASString&);

                        // the call forms returning their answer
                        bool globalGet()
                        {
                            bool flag;
                            globalGet(flag);
                            return flag;
                        }
                        SPtr<Instances::fl::Object> AS3exec(const ASString& subject)
                        {
                            SPtr<Instances::fl::Object> found;
                            AS3exec(found, subject);
                            return found;
                        }

                        real_pcre* CompRegExp;
                        long MatchOffset;
                        long MatchLength;
                        Scaleform::String Pattern;
                        bool IsGlobal;
                        long LastIndex;
                        int OptionFlags;
                        bool HasNamedGroups;
                    };
                }
            }

            namespace InstanceTraits
            {
                namespace fl
                {
                    // src: PDB 1.10.155 (class, AS3replace); its base and members are left out
                    class String
                    {
                    public:
                        static void AS3replace(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned int argc, const Value* argv);
                    };

                    // written after the Scaleform GFx 4.3 source: the string's text with the first match (every match for a
                    // global regular expression) replaced by the second argument's text
                    void String::AS3replace(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned int argc, const Value* argv)
                    {
                        StringManager& strings = vm.GetStringManager();

                        ASString str = strings.CreateEmptyString();
                        if (!_this.Convert2String(str))
                            return;

                        if (argc >= 1 && !argv[0].IsNullOrUndefined())
                        {
                            SPtr<Instances::fl::RegExp> regex;
                            ASString orig = strings.CreateEmptyString();
                            // a regular-expression object, or else a plain text to find
                            if (argv[0].IsObject() && vm.IsOfType(argv[0], "RegExp", vm.GetCurrentAppDomain()))
                            {
                                regex = static_cast<Instances::fl::RegExp*>(argv[0].GetObjectA());
                            }
                            else
                            {
                                if (!argv[0].Convert2String(orig))
                                    return;
                            }

                            // the replacement text (empty when missing)
                            ASString repl = strings.CreateEmptyString();
                            if (argc >= 2 && !argv[1].IsNullOrUndefined())
                            {
                                if (!argv[1].Convert2String(repl))
                                    return;
                            }

                            if (regex)
                            {
                                while (regex->AS3exec(str))
                                {
                                    int matchAt = regex->GetMatchOffset();
                                    int matchLen = regex->GetMatchLength();
                                    int afterMatch = matchAt + matchLen;
                                    Scaleform::String head(str.ToCStr(), matchAt);
                                    Scaleform::String tail(str.ToCStr() + afterMatch, str.GetSize() - afterMatch);
                                    str = strings.CreateString(head) + repl + strings.CreateString(tail);

                                    if (!regex->globalGet())
                                        break;
                                }
                                result = str;
                            }
                            else
                            {
                                const char* hit = strstr(str.ToCStr(), orig.ToCStr());
                                if (!hit)
                                {
                                    result = str;
                                    return;
                                }
                                unsigned __int64 matchAt = hit - str.ToCStr();
                                unsigned __int64 afterMatch = matchAt + orig.GetLength();
                                Scaleform::String head(str.ToCStr(), matchAt);
                                Scaleform::String tail(str.ToCStr() + afterMatch, str.GetSize() - afterMatch);
                                str = strings.CreateString(head) + repl + strings.CreateString(tail);
                                result = str;
                            }
                        }
                    }
                }
            }

            namespace Instances
            {
                namespace fl
                {
                    // the regular expression's global flag (the library defines it in the regular-expression source,
                    // which the unit includes after the string's)
                    void RegExp::globalGet(bool& flag)
                    {
                        flag = IsGlobal;
                    }
                }
            }
        }
    }
}
}   // namespace f4m_142178ba0
