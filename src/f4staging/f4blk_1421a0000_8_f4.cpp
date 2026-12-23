// src/f4staging/f4blk_1421a0000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x1421a80f0
namespace f4m_1421a80f0 {
// src: PC_PDB_2019 0x1421a80f0
// Scaleform::GFx::AS3::Classes::fl::Object::toStringProto: the class object prints as "[class <name>]".

namespace Scaleform { namespace GFx {

    struct ASStringNode
    {
    public:
        void AddRef() { ++RefCount; }
        void Release()
        {
            if (--RefCount == 0)
                ReleaseNode();
        }
        void ReleaseNode();

        const char* pData;          // 00
        void* pManager;             // 08
        ASStringNode* pNextAlloc;   // 10
        unsigned int RefCount;      // 18
    };

    class ASString;

    class ASConstString
    {
    public:
        ASConstString(ASStringNode* pnode) : pNode(pnode) { pNode->AddRef(); }
        ~ASConstString() { pNode->Release(); }

    protected:
        ASStringNode* pNode;    // 00
    };

    class ASString : public ASConstString
    {
    public:
        ASString(ASStringNode* pnode) : ASConstString(pnode) {}

        ASString operator+(const ASString& str) const;
        ASString operator+(const char* pstr) const;

        void operator=(const ASString& str)
        {
            ASStringNode* pnode = str.pNode;
            pnode->AddRef();
            pNode->Release();
            pNode = pnode;
        }
    };


    class ASStringManager
    {
    public:
        ASStringNode* CreateConstStringNode(const char* pstr, size_t length, unsigned long flags);
        ASString CreateConstString(const char* pstr)
        {
            return ASString(CreateConstStringNode(pstr, strlen(pstr), 0));
        }
    };

namespace AS3 {

    class MovieRoot
    {
    public:
        char unk00[0x208];
        ASStringManager* pStringManager;    // 208
    };

    class VM
    {
    public:
        ASStringManager& GetStringManager() const { return *pRoot->pStringManager; }

        char unk00[0x10];
        MovieRoot* pRoot;   // 10
    };

    class Traits
    {
    public:
        virtual void Unk00();
        virtual void Unk01();
        virtual void Unk02();
        virtual void Unk03();
        virtual ASString GetName() const;

        VM& GetVM() const { return *pVM; }

        char unk08[0x78];
        VM* pVM;    // 80
    };

    class Class
    {
    public:
        Traits& GetTraits() const { return *pTraits; }
        VM& GetVM() const { return GetTraits().GetVM(); }

        char unk00[0x28];
        Traits* pTraits;    // 28
    };

namespace Classes { namespace fl {

    class Object : public Class
    {
    public:
        void toStringProto(ASString& result);
    };

    void Object::toStringProto(ASString& result)
    {
        result = GetVM().GetStringManager().CreateConstString("[class ") + GetTraits().GetName() + "]";
    }

} }
}
} }
}   // namespace f4m_1421a80f0

// @f4 0x1421a83d0
namespace f4m_1421a83d0 {
// src: PC_PDB_2019 0x1421a83d0 (function name, class names)
// src: PDB 1.10.155 (members, parameter, local and helper names, layouts, base classes, enum values, virtual slots)
namespace Scaleform
{
    // src: PDB 1.10.155 (slot Free)
    class MemoryHeap
    {
    public:
        virtual ~MemoryHeap();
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
        virtual void Free(void* p) = 0;
    };

    extern MemoryHeap* DAT_146577eb0;   // Memory::pGlobalHeap (src: PDB 1.10.155)

    // src: PDB 1.10.155 (members, DataDesc with members, Release, GetSize; constructor, destructor, GetData, ToCStr, GetSize)
    class String
    {
    public:
        struct DataDesc
        {
            unsigned __int64 GetSize() const { return Size & 0x7fffffffffffffffull; }
            void Release()
            {
                if (_InterlockedDecrement(&RefCount) == 0)
                {
                    DAT_146577eb0->Free(this);
                }
            }

            unsigned __int64 Size;
            volatile long RefCount;
            char Data[1];
        };

        String();
        ~String() { GetData()->Release(); }

        // the low two bits of the pointer carry the heap type
        DataDesc* GetData() const { return reinterpret_cast<DataDesc*>(reinterpret_cast<unsigned __int64>(pData) & ~3ull); }
        const char* ToCStr() const { return GetData()->Data; }
        unsigned __int64 GetSize() const { return GetData()->GetSize(); }

        DataDesc* pData;
    };

    namespace GFx
    {
        // src: PDB 1.10.155 (members, AddRef, Release, ReleaseNode)
        struct ASStringNode
        {
            void ReleaseNode();
            void AddRef() { ++RefCount; }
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
            uint8_t unknown01c[0x4];
            unsigned int Size;
        };

        // src: PDB 1.10.155 (member)
        struct ASStringNodeHolder
        {
            ASStringNode* pNode;
        };

        // src: PDB 1.10.155 (base, ToCStr, GetSize)
        class ASConstString : protected ASStringNodeHolder
        {
        public:
            const char* ToCStr() const { return pNode->pData; }
            unsigned int GetSize() const { return pNode->Size; }
        };

        // src: PDB 1.10.155 (base, constructor, destructor)
        class ASString : public ASConstString
        {
        public:
            explicit ASString(ASStringNode* node)
            {
                pNode = node;
                pNode->AddRef();
            }
            ~ASString() { pNode->Release(); }
        };

        // src: PDB 1.10.155 (member, GetEmptyStringNode, CreateStringNode, CreateString)
        class ASStringManager
        {
        public:
            ASStringNode* GetEmptyStringNode() { return &EmptyStringNode; }
            ASStringNode* CreateStringNode(const char* str, unsigned __int64 length);
            ASString CreateString(const char* str, unsigned __int64 length) { return ASString(CreateStringNode(str, length)); }

            uint8_t unknown000[0x40];
            ASStringNode EmptyStringNode;
        };

        // src: PDB 1.10.155 (members, CreateEmptyString, CreateString, GetBuiltin)
        template <class Kind, int Count>
        class ASStringBuiltinManagerT
        {
        public:
            ASString CreateEmptyString() const { return ASString(pStringManager->GetEmptyStringNode()); }
            ASString CreateString(const char* str, unsigned __int64 length) const
            {
                return pStringManager->CreateString(str, length);
            }
            const ASString& GetBuiltin(Kind kind) const { return static_cast<const ASString&>(Builtins[kind]); }

            ASStringNodeHolder Builtins[Count];
            ASStringManager* pStringManager;
            const char** pStaticStrings;
        };

        namespace ASUtils
        {
            namespace AS3
            {
                bool Unescape(const char* str, unsigned __int64 length, String& decoded, bool flag);
            }
        }

        namespace AS3
        {
            // src: PDB 1.10.155 (enum values)
            enum BuiltinType
            {
                AS3Builtin_undefined = 1,
                AS3Builtin_null = 2
            };

            // src: PDB 1.10.155 (base)
            class StringManager : public ASStringBuiltinManagerT<BuiltinType, 65>
            {
            };

            // src: PDB 1.10.155 (member, constructor, destructor, conversion)
            class CheckResult
            {
            public:
                CheckResult(bool result) : Result(result) {}
                ~CheckResult() {}

                operator bool() const { return Result; }

                bool Result;
            };

            class Object;

            // src: PDB 1.10.155 (members, KindType, unions, kind tests, Convert2String, Assign, operator=)
            class Value
            {
            public:
                enum KindType
                {
                    kUndefined = 0,
                    kString = 10,
                    kNamespace = 11,
                    kThunkClosure = 0x10
                };

                union V1U
                {
                    Object* VObj;
                    uint8_t unknown000[0x8];
                };

                struct VStruct
                {
                    V1U _1;
                    uint8_t unknown008[0x8];
                };

                union VU
                {
                    VStruct VS;
                    uint8_t unknown000[0x10];
                };

                KindType GetKind() const { return KindType(Flags & 0x1f); }
                static bool IsUndefined(KindType kind) { return kind == kUndefined; }
                static bool IsString(KindType kind) { return kind == kString; }
                static bool IsObject(KindType kind) { return kind > kNamespace && kind < kThunkClosure; }

                bool IsNull() const
                {
                    KindType kind = GetKind();
                    return (IsObject(kind) || IsString(kind)) && value.VS._1.VObj == 0;
                }
                bool IsNullOrUndefined() const { return IsUndefined(GetKind()) || IsNull(); }

                CheckResult Convert2String(ASString& result) const;

                void Assign(const ASString& v);
                Value& operator=(const ASString& v)
                {
                    Assign(v);
                    return *this;
                }

                unsigned long Flags;
                uint8_t unknown004[0xc];
                VU value;
            };

            // src: PDB 1.10.155 (member, GetStringManager)
            class VM
            {
            public:
                StringManager& GetStringManager() const { return StringManagerRef; }

                uint8_t unknown000[0x10];
                StringManager& StringManagerRef;
            };

            // src: PDB 1.10.155 (member, GetVM)
            class Traits
            {
            public:
                VM& GetVM() const { return *pVM; }

                uint8_t unknown000[0x80];
                VM* pVM;
            };

            // src: PDB 1.10.155 (member, operator*)
            template <class T>
            class SPtr
            {
            public:
                T& operator*() const { return *pObject; }

                T* pObject;
            };

            // src: PDB 1.10.155 (member, GetTraits, GetVM, GetStringManager)
            class Object
            {
            public:
                Traits& GetTraits() const { return *pTraits; }
                VM& GetVM() const { return GetTraits().GetVM(); }
                StringManager& GetStringManager() const { return GetVM().GetStringManager(); }

                uint8_t unknown000[0x28];
                SPtr<Traits> pTraits;
            };

            namespace Instances
            {
                namespace fl
                {
                    // src: PDB 1.10.155 (base, unescape)
                    class GlobalObjectCPP : public Object
                    {
                    public:
                        void unescape(Value& result, unsigned int argc, const Value* const argv);
                    };

                    void GlobalObjectCPP::unescape(Value& result, unsigned int argc, const Value* const argv)
                    {
                        // no argument gives "undefined", null or undefined give "null"
                        if (argc > 0)
                        {
                            const Value& arg = argv[0];
                            if (arg.IsNullOrUndefined())
                            {
                                result = GetVM().GetStringManager().GetBuiltin(AS3Builtin_null);
                            }
                            else
                            {
                                ASString s = GetStringManager().CreateEmptyString();
                                if (arg.Convert2String(s))
                                {
                                    String unescapedStr;
                                    ASUtils::AS3::Unescape(s.ToCStr(), s.GetSize(), unescapedStr, false);
                                    result = GetVM().GetStringManager().CreateString(unescapedStr.ToCStr(), unescapedStr.GetSize());
                                }
                            }
                        }
                        else
                        {
                            result = GetVM().GetStringManager().GetBuiltin(AS3Builtin_undefined);
                        }
                    }
                }
            }
        }
    }
}
}   // namespace f4m_1421a83d0
