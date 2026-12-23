// src/f4staging/f4blk_1420a0000_e_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1420ae2b0
namespace f4m_1420ae2b0 {
namespace Scaleform
{
    typedef unsigned __int64 UPInt;
    typedef __int64 SPInt;
    typedef unsigned long UInt32;
    typedef long SInt32;

    class StringDataPtr
    {
    public:
        const char* pStr;
        UPInt Size;
    };

    namespace GFx
    {
        class ASStringManager;

        struct ASStringNode
        {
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
            ~ASString() { pNode->Release(); }

            bool operator==(const ASString& other) const { return pNode == other.pNode; }

            ASStringNode* pNode;
        };

        namespace AS3
        {
            class VMAppDomain;

            namespace Instances
            {
                namespace fl
                {
                    // stand-in: only the URI string is reached here
                    class Namespace
                    {
                    public:
                        const ASString& GetUri() const { return Uri; }

                        void* unk00;
                        void* unk08;
                        void* unk10;
                        void* unk18;
                        void* unk20;
                        void* unk28;
                        void* unk30;
                        ASString Uri;
                    };
                }
            }

            namespace Abc
            {
                // stand-in: only the name index is reached here
                class Instance
                {
                public:
                    SInt32 GetNameInd() const { return name_ind; }

                    void* unk00;
                    UPInt unk08;
                    UPInt unk10;
                    UInt32 unk18;
                    SInt32 unk1c;
                    SInt32 unk20;
                    SInt32 name_ind;
                };

                class ClassInfo
                {
                public:
                    const Instance& GetInstanceInfo() const { return inst_info; }

                    Instance inst_info;
                };

                class Multiname
                {
                public:
                    bool IsAnyType() const { return Kind == 0 && NameIndex == 0 && Ind == 0; }
                    SInt32 GetNamespaceInd() const { return Ind; }
                    SInt32 GetNextMultinameIndex() const { return NextIndex; }
                    SInt32 GetNameInd() const { return NameIndex; }

                    long Ind;
                    long NextIndex;
                    long NameIndex;
                    int Kind;
                };
            }

            class StringManager
            {
            public:
                const ASString& GetBuiltin(int ind) const { return reinterpret_cast<const ASString&>(Builtins[ind]); }

                ASStringNode* Builtins[65];
            };

            enum BuiltinType
            {
                // index of the "*" type name in the builtin string table
                AS3Builtin_any = 3
            };

            class Class;

            namespace ClassTraits
            {
                class Traits;
            }

            // stand-in: only the lookup is reached here
            template <class T, int SID>
            class MultinameHash
            {
            public:
                T* Get(const ASString& name, const Instances::fl::Namespace& ns);

                void* unk00;
                void* unk08;
            };

            // stand-in: GASRefCountBase fields are not reached here
            class VMAppDomain
            {
            public:
                ClassTraits::Traits** GetClassTrait(const ASString& name, const Instances::fl::Namespace& ns)
                {
                    ClassTraits::Traits** ptr = NULL;
                    if (ParentDomain)
                        ptr = ParentDomain->GetClassTrait(name, ns);
                    if (ptr == NULL)
                        ptr = ClassTraitsSet.Get(name, ns);
                    return ptr;
                }

                void* unk00;
                void* unk08;
                void* unk10;
                void* unk18;
                void* unk20;
                VMAppDomain* ParentDomain;
                MultinameHash<ClassTraits::Traits*, 329> ClassTraitsSet;
            };

            class Traits
            {
            public:
                // Traits::GetClass: no decorated name in the symbol map
                Class& FUN_1420a2e70() const;
            };

            namespace InstanceTraits
            {
                class Traits : public AS3::Traits
                {
                };
            }

            namespace ClassTraits
            {
                // stand-in: only the instance traits pointer is reached here
                class Traits
                {
                public:
                    InstanceTraits::Traits& GetInstanceTraits() const { return *ITraits; }
                    bool HasInstanceTraits() const { return ITraits != NULL; }

                    void* unk00[25];
                    InstanceTraits::Traits* ITraits;
                };
            }

            namespace Classes
            {
                namespace fl_vec
                {
                    // the Vector class object; a shared header owns the name Vector, so its
                    // Resolve2Vector is reached through the address placeholder
                    class VectorClass
                    {
                    public:
                        const ClassTraits::Traits& FUN_1422ce0b0(const ClassTraits::Traits& elem) const;
                    };
                }
            }

            // stand-in: vtable slot 3 is GetMultiname; the app domain follows the VM reference
            class VMFile
            {
            public:
                virtual void vf00();
                virtual void vf08();
                virtual void vf10();
                virtual const Abc::Multiname& GetMultiname(UPInt ind) const;

                ASString GetInternedString(UPInt ind);
                Instances::fl::Namespace& GetInternedNamespace(UPInt ind);
                VMAppDomain& GetAppDomain() const { return *AppDomain; }

                void* unk08[5];
                VMAppDomain* AppDomain;
            };

            // stand-in: only the fields reached here
            class VM
            {
            public:
                StringManager& GetStringManager() const { return StringManagerRef; }
                const ClassTraits::Traits* Resolve2ClassTraits(VMFile& file, const Abc::Multiname& mn);
                const ClassTraits::Traits* FUN_1420ae2b0(VMFile& file, const Abc::ClassInfo& ci);
                const ClassTraits::Traits* Resolve2ClassTraits(const ASString& name, const Instances::fl::Namespace& ns, VMAppDomain& appDomain);

                void* unk00[2];
                StringManager& StringManagerRef;
                void* unk18[55];
                ClassTraits::Traits* TraitsClassClass;
                ClassTraits::Traits* TraitsObject;
                ClassTraits::Traits* TraitsNamespace;
                ClassTraits::Traits* TraitsFunction;
                ClassTraits::Traits* TraitsBoolean;
                ClassTraits::Traits* TraitsNumber;
                ClassTraits::Traits* TraitsInt;
                ClassTraits::Traits* TraitsUint;
                ClassTraits::Traits* TraitsString;
                ClassTraits::Traits* TraitsArray;
                ClassTraits::Traits* TraitsQName;
                ClassTraits::Traits* TraitsCatch;
                ClassTraits::Traits* TraitsVector;
                ClassTraits::Traits* TraitsVector_int;
                ClassTraits::Traits* TraitsVector_uint;
                ClassTraits::Traits* TraitsVector_Number;
                ClassTraits::Traits* TraitsVector_String;
            };

            // src: reasoned (VM user-defined class traits lookup by the ClassInfo instance name)
            const ClassTraits::Traits* VM::FUN_1420ae2b0(VMFile& file, const Abc::ClassInfo& ci)
            {
            const Abc::Multiname& mn = file.GetMultiname(ci.GetInstanceInfo().GetNameInd());
            const ASString name = file.GetInternedString(mn.GetNameInd());
            const Instances::fl::Namespace& ns = file.GetInternedNamespace(mn.GetNamespaceInd());
            ClassTraits::Traits** ptr = file.GetAppDomain().GetClassTrait(name, ns);
            if (ptr == NULL)
            {
                StringDataPtr uri;
                uri.pStr = ns.GetUri().pNode->pData;
                uri.Size = ns.GetUri().pNode->Size;
                if (uri.Size >= 13 && strncmp(uri.pStr, "scaleform.gfx", 13) == 0)
                    return Resolve2ClassTraits(file, mn);
            }
            return *ptr;
            }
        }
    }
}
}   // namespace f4m_1420ae2b0
