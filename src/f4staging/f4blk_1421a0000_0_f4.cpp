// src/f4staging/f4blk_1421a0000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1421a0460
namespace f4m_1421a0460 {
namespace Scaleform
{
    typedef unsigned __int64 UPInt;

    namespace GFx
    {
        class ASStringManager;

        struct ASStringNode
        {
            void AddRef() { ++RefCount; }
            void Release()
            {
                if (--RefCount == 0)
                    ReleaseNode();
            }
            void ReleaseNode();

            const char* pData;
            ASStringManager* pManager;
            ASStringNode* pNextAlloc;
            unsigned int RefCount;
            unsigned int HashFlags;
            unsigned int Size;
        };

        class ASString
        {
        public:
            explicit ASString(ASStringNode* pnode) : pNode(pnode) { pNode->AddRef(); }
            ASString(const ASString& src) : pNode(src.pNode) { pNode->AddRef(); }
            ~ASString() { pNode->Release(); }

            __forceinline void operator=(const ASString& src) { AssignNode(src.pNode); }
            void AssignNode(ASStringNode* pnode)
            {
                pnode->AddRef();
                pNode->Release();
                pNode = pnode;
            }

            ASStringNode* pNode;
        };

        class ASStringManager
        {
        public:
            ASStringNode* CreateConstStringNode(const char* pstr, UPInt length, unsigned long stringFlags);
            ASString CreateConstString(const char* pstr, UPInt length, unsigned long stringFlags = 0)
            {
                return ASString(CreateConstStringNode(pstr, length, stringFlags));
            }
            ASString CreateConstString(const char* pstr) { return CreateConstString(pstr, strlen(pstr)); }
        };

        namespace AS3
        {
            class StringManager
            {
            public:
                ASString CreateConstString(const char* pstr) { return pStringManager->CreateConstString(pstr); }

                ASStringNode* Builtins[65];
                ASStringManager* pStringManager;
            };

            class CheckResult
            {
            public:
                CheckResult(bool result) : Result(result) {}
                ~CheckResult() {}
                operator bool() const { return Result; }

                bool Result;
            };

            class Object;

            // stand-in: only the payload pointer is reached here
            class Value
            {
            public:
                Object* GetObject() const { return value.VObj; }
                CheckResult Convert2String(ASString& result) const;

                unsigned Flags;
                void* Bonus;
                union
                {
                    Object* VObj;
                    void* VPtr[2];
                } value;
            };

            enum BuiltinTraitsType
            {
                Traits_QName = 12
            };

            // stand-in: only the flags and the type reached here
            class Traits
            {
            public:
                bool IsSealed() const { return ((Flags >> 5) & 1) != 0; }
                bool IsNotSealed() const { return ((unsigned char)~(unsigned char)(Flags >> 5) & 1) != 0; }
                BuiltinTraitsType GetTraitsType() const { return TraitsType; }

                char unk00[0x70];
                unsigned char Flags;
                char unk71[7];
                BuiltinTraitsType TraitsType;
            };

            // stand-in: only the fields reached here
            class VM
            {
            public:
                StringManager& GetStringManager() const { return StringManagerRef; }
                Traits& GetValueTraits(const Value& v) const;

                void* unk00[2];
                StringManager& StringManagerRef;
            };

            class Object
            {
            public:
                char unk00[0x30];
            };

            namespace Instances
            {
                namespace fl
                {
                    class Namespace : public AS3::Object
                    {
                    public:
                        void SetUri(const Value& uri);
                        VM& GetVM() const { return *pVM; }
                        const ASString& GetUri() const { return Uri; }

                        VM* pVM;
                        ASString Uri;
                    };

                    // stand-in: only the namespace is reached here
                    class QName : public AS3::Object
                    {
                    public:
                        Namespace* GetNamespace() const { return pNamespace; }

                        char unk30[0x18];
                        Namespace* pNamespace;
                    };

                    // src: PC_PDB_2019 0x1421a0460
                    void Namespace::SetUri(const Value& uri)
                    {
                        VM& vm = GetVM();
                        const Traits& tr = vm.GetValueTraits(uri);
                        if (tr.GetTraitsType() == Traits_QName && tr.IsNotSealed())
                        {
                            QName* qn = static_cast<QName*>(uri.GetObject());
                            if (qn == NULL)
                                return;
                            Namespace* ns = qn->GetNamespace();
                            if (ns == NULL)
                                Uri = vm.GetStringManager().CreateConstString("*");
                            else
                                Uri = ns->GetUri();
                        }
                        else
                            uri.Convert2String(Uri);
                    }
                }
            }
        }
    }
}
}   // namespace f4m_1421a0460
