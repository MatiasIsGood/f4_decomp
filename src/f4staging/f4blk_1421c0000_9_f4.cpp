// src/f4staging/f4blk_1421c0000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1421c9a30
namespace f4m_1421c9a30 {
// src: PC_PDB_2019 0x1421c9a30 (function name, parameter names, local names name, pstr and value)
// src: PDB 1.10.155 (class, struct, union, enumeration, member, method and enumerator names, layouts and template arguments of the stand-in types)
namespace Scaleform
{
    class MemoryHeap;

    extern MemoryHeap* DAT_146577eb0;   // Memory::pGlobalHeap (src: PDB 1.10.155)

    // src: PDB 1.10.155 (class, GetGlobalHeap)
    class Memory
    {
    public:
        static MemoryHeap* GetGlobalHeap() { return DAT_146577eb0; }
    };

    extern const unsigned short DAT_142eb60a0[];   // UnicodeXDigitBits, the hexadecimal digits' bit table (src: PDB 1.10.155)

    // src: PDB 1.10.155 (function name)
    // a character's bit in a two-level Unicode bit table: the high byte picks a row (0 none, 1 all), the next four bits
    // a 16-bit word of that row, the low four bits the bit
    inline int UnicodeCharIs(const unsigned short* bits, wchar_t ch)
    {
        unsigned row = bits[ch >> 8];
        if (row == 0) return 0;
        if (row == 1) return 1;
        return (bits[row + ((ch >> 4) & 15)] & (1 << (ch & 15))) != 0;
    }

    // src: PDB 1.10.155 (function name)
    inline int SFiswxdigit(wchar_t ch) { return UnicodeCharIs(DAT_142eb60a0, ch); }

    // src: PDB 1.10.155 (function name)
    // ASCII lower case
    inline int SFtolower(int letter)
    {
        return (letter >= 'A' && letter <= 'Z') ? letter - 'A' + 'a' : letter;
    }

    // src: PDB 1.10.155 (class, members pData, Size, BufferSize, GrowSize, LengthIsSize and pHeap, the constructor from a
    // heap, the destructor, GetSize, GetLength, ToCStr, Clear, Resize, AppendChar, operator[])
    class StringBuffer
    {
    public:
        StringBuffer(MemoryHeap* = Memory::GetGlobalHeap());
        ~StringBuffer();

        unsigned __int64 GetSize() const { return Size; }
        unsigned __int64 GetLength() const;
        const char* ToCStr() const { return (pData) ? pData : ""; }

        void Clear();
        void Resize(unsigned __int64);

        void AppendChar(unsigned long);

        char& operator[](unsigned __int64 position) { return pData[position]; }

    private:
        char* pData;
        unsigned __int64 Size;
        unsigned __int64 BufferSize;
        unsigned __int64 GrowSize;
        bool LengthIsSize;
        MemoryHeap* pHeap;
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

        // src: PDB 1.10.155 (class, base, IsEmpty, GetFirstCharAt, GetNextChar)
        class ASConstString : protected ASStringNodeHolder
        {
        public:
            explicit ASConstString(ASStringNode* node) : ASStringNodeHolder(node) {}

            bool IsEmpty() const { return pNode->Size == 0; }

            unsigned long GetFirstCharAt(unsigned __int64, const char**) const;
            unsigned long GetNextChar(const char**) const;
        };

        // src: PDB 1.10.155 (class, base, the constructors from a node and from another string, the destructor)
        class ASString : public ASConstString
        {
        public:
            explicit ASString(ASStringNode* node) : ASConstString(node) { pNode->AddRef(); }
            ASString(const ASString& other) : ASConstString(other.pNode) { pNode->AddRef(); }
            ~ASString() { pNode->Release(); }
        };

        // src: PDB 1.10.155 (class, CreateString, CreateStringNode)
        class ASStringManager
        {
        public:
            ASString CreateString(const char* text) { return ASString(CreateStringNode(text)); }

            ASStringNode* CreateStringNode(const char*);
        };

        // src: PDB 1.10.155 (class template, members Builtins, pStringManager and pStaticStrings, CreateString)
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

        namespace AS3
        {
            class Traits;
            class VM;
            class Multiname;

            namespace Instances
            {
                namespace fl
                {
                    class Namespace;
                }
            }

            template <int Id>
            class RefCountCollector;

            // src: PDB 1.10.155 (class template, member RefCount, the first three virtual slots, IsRefCntZero, Decrement,
            // Release, ReleaseInternal); the reference count is the low 22 bits (a literal, the PDB lacks the enumerator);
            // the collector links before it are one gap
            template <int Id>
            class RefCountBaseGC
            {
                friend class RefCountCollector<Id>;
                friend class Value;
                template <class Pointee>
                friend class SPtr;

            public:
                virtual void ForEachChild_GC(RefCountCollector<Id>*, void (*)(RefCountCollector<Id>*, const RefCountBaseGC<Id>**)) const = 0;
                virtual ~RefCountBaseGC();
                virtual void Finalize_GC();

            private:
                void Release() const;

                bool IsRefCntZero() const { return (RefCount & 0x3fffffu) == 0; }
                unsigned Decrement() const { return (--RefCount) & 0x3fffffu; }
                void ReleaseInternal() const;

                unsigned char unknown008[0x18];
                mutable unsigned long RefCount;
            };

            // src: PC_PDB_2019 0x1420c5aa0 (function name; kept copy)
            // the library defines Release after the class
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

            // src: PDB 1.10.155 (class template, member pObject, the destructor, operator*, Release); a pointer with its
            // low bit set holds no reference
            template <class Pointee>
            class SPtr
            {
            public:
                ~SPtr() { Release(); }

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

            // src: PDB 1.10.155 (class, member Result, the constructor, the copy constructor, the destructor, DoNotCheck,
            // operator!)
            class CheckResult
            {
            public:
                CheckResult(bool outcome) : Result(outcome) {}
                CheckResult(const CheckResult& source) : Result(source.Result) {}
                ~CheckResult() {}

                void DoNotCheck() const {}
                bool operator!() const { return !Result; }

            private:
                bool Result;
            };

            class Object;
            class WeakProxy;

            // src: PDB 1.10.155 (class, members Flags, Bonus and value, the constructor from a string, the destructor, the
            // kind enumerators, the union Extra with its constructor, the unions V1U, V2U and VU, the struct VStruct, GetKind,
            // IsRefCounted, IsWeakRef, Release, ReleaseWeakRef, ReleaseInternal)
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

                Value(const ASString&);
                ~Value() { Release(); }

                // the library declares GetKind force-inlined; the kind lives in the low five flag bits (a literal, the PDB
                // lacks the mask enumerator)
                __forceinline KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }

            private:
                // the weak-reference bit is 0x200 (a literal, the PDB lacks the enumerator)
                static bool IsRefCounted(const KindType kind) { return kind > kClassTraits; }
                bool IsRefCounted() const { return IsRefCounted(GetKind()); }
                bool IsWeakRef() const { return (Flags & 0x200) != 0; }

                void ReleaseInternal();
                void ReleaseWeakRef();

                // the library declares Release force-inlined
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

            // src: PDB 1.10.155 (enumeration, enumerator AS3Builtin_empty_; 65 entries in all)
            enum BuiltinType
            {
                AS3Builtin_empty_ = 0
            };

            // src: PDB 1.10.155 (class, base)
            class StringManager : public ASStringBuiltinManagerT<BuiltinType, 65>
            {
            };

            // src: PDB 1.10.155 (class, members StringManagerRef and PublicNamespace, GetStringManager, GetPublicNamespace);
            // the members between are gaps
            class VM
            {
            public:
                StringManager& GetStringManager() const { return StringManagerRef; }

                Instances::fl::Namespace& GetPublicNamespace() const { return *PublicNamespace; }

            private:
                unsigned char unknown000[0x10];
                StringManager& StringManagerRef;
                unsigned char unknown018[0x190];
                SPtr<Instances::fl::Namespace> PublicNamespace;
            };

            // src: PDB 1.10.155 (class, base, member pVM, GetVM); the members before it are one gap
            class Traits : public GASRefCountBase
            {
            public:
                VM& GetVM() const { return *pVM; }

            private:
                unsigned char unknown028[0x58];
                VM* pVM;
            };

            // src: PDB 1.10.155 (class, base, member pTraits, GetTraits, GetVM, the virtual SetProperty in its slot after
            // the base's three); the members after it are left out
            class Object : public GASRefCountBase
            {
            public:
                virtual CheckResult SetProperty(const Multiname&, const Value&);

                const Traits& GetTraits() const { return *pTraits; }
                VM& GetVM() const;

            private:
                SPtr<Traits> pTraits;
            };

            // src: PDB 1.10.155 (function name)
            // the library defines Object::GetVM after the traits class
            inline VM& Object::GetVM() const
            {
                return GetTraits().GetVM();
            }

            // src: PDB 1.10.155 (class, base)
            class Instance : public Object
            {
            };

            namespace Instances
            {
                namespace fl
                {
                    // src: PDB 1.10.155 (class, base); its members are left out
                    class Object : public Instance
                    {
                    };
                }

                namespace fl_net
                {
                    // src: PDB 1.10.155 (class, base, decode)
                    class URLVariables : public fl::Object
                    {
                    public:
                        void decode(const Value& result, const ASString& source);
                    };

                    // written after the Scaleform GFx 4.3 source: decodes "name=value&name=value" into dynamic
                    // properties; "%" with two hexadecimal digits is one byte (an invalid digit drops the escape),
                    // a carriage return becomes a line feed; a failed property set ends the decoding
                    void URLVariables::decode(const Value& result, const ASString& source)
                    {
                        bool readingName = true;

                        StringBuffer name, value;
                        const char* pstr;

                        if (source.IsEmpty())
                            return;

                        unsigned long ch = source.GetFirstCharAt(0, &pstr);
                        while (ch)
                        {
                            if ((unsigned long)'%' == ch)
                            {
                                ch = source.GetNextChar(&pstr);
                                unsigned long code = 0;
                                for (int digit = 0; ch && digit < 2; ++digit)
                                {
                                    if (!SFiswxdigit((wchar_t)ch))
                                    {
                                        code = 0;
                                        break;
                                    }
                                    ch = SFtolower(ch);
                                    code <<= digit * 4;
                                    code |= ((ch <= '9') ? ch - '0' : ch - 'a' + 0xa);

                                    ch = source.GetNextChar(&pstr);
                                }
                                if (code > 0)
                                {
                                    StringBuffer& target = (readingName) ? name : value;
                                    unsigned __int64 length = target.GetSize();
                                    target.Resize(length + 1);
                                    target[length] = (char)code;
                                }
                                else
                                    ch = source.GetNextChar(&pstr);
                                continue;
                            }

                            if ((unsigned long)'\r' == ch)
                            {
                                ch = '\n';
                            }
                            if ((unsigned long)'&' == ch)
                            {
                                StringManager& strings = GetVM().GetStringManager();

                                if (!SetProperty(Multiname(GetVM().GetPublicNamespace(), strings.CreateString(name.ToCStr())),
                                        Value(strings.CreateString(value.ToCStr()))))
                                    return;
                                name.Clear();
                                value.Clear();
                                readingName = true;
                            }
                            else if (readingName)
                            {
                                if ((unsigned long)'=' == ch)
                                    readingName = false;
                                else
                                    name.AppendChar(ch);
                            }
                            else
                                value.AppendChar(ch);

                            ch = source.GetNextChar(&pstr);
                        }

                        if (name.GetLength() > 0)
                        {
                            StringManager& strings = GetVM().GetStringManager();

                            SetProperty(Multiname(GetVM().GetPublicNamespace(), strings.CreateString(name.ToCStr())),
                                Value(strings.CreateString(value.ToCStr()))).DoNotCheck();
                        }
                    }
                }
            }
        }
    }
}
}   // namespace f4m_1421c9a30
