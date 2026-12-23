// src/f4staging/f4blk_1421a0000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <string.h>

// @f4 0x1421a2310
namespace f4m_1421a2310 {
namespace Scaleform
{
    typedef unsigned __int64 UPInt;

    class MemoryHeap
    {
    public:
        virtual void vf00();
        virtual void vf08();
        virtual void vf10();
        virtual void vf18();
        virtual void vf20();
        virtual void vf28();
        virtual void vf30();
        virtual void vf38();
        virtual void vf40();
        virtual void vf48();
        virtual void vf50();
        virtual void vf58();
        virtual void Free(void* p);
    };
}

// Scaleform::Memory::pGlobalHeap
extern Scaleform::MemoryHeap* DAT_146577eb0;

namespace Scaleform
{
    class String
    {
    public:
        struct DataDesc
        {
            enum
            {
                Size_Mask = 0x7FFFFFFF
            };

            UPInt GetSize() const { return Size & ((UPInt)0x7FFFFFFFFFFFFFFF); }
            void Release()
            {
                if (_InterlockedDecrement(reinterpret_cast<long*>(&RefCount)) == 0)
                    DAT_146577eb0->Free(this);
            }

            UPInt Size;
            int RefCount;
            char Data[1];
        };

        String(const wchar_t* data);
        ~String() { GetData()->Release(); }

        DataDesc* GetData() const { return (DataDesc*)((UPInt)pData & ~(UPInt)3); }
        const char* ToCStr() const { return GetData()->Data; }
        UPInt GetSize() const { return GetData()->GetSize(); }

        DataDesc* pData;
    };

    class RefCountVImpl
    {
    public:
        virtual ~RefCountVImpl();
        void Release();

        int RefCount;
    };

    template <class C>
    class Ptr
    {
    public:
        Ptr(C& robj) : pObject(&robj) {}
        ~Ptr()
        {
            if (pObject)
                pObject->Release();
        }
        operator C*() const { return pObject; }

        C* pObject;
    };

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

            ASString& operator=(const ASString& src)
            {
                src.pNode->AddRef();
                pNode->Release();
                pNode = src.pNode;
                return *this;
            }
            ASString operator+(const ASString& src) const;

            ASStringNode* pNode;
        };

        class ASStringManager
        {
        public:
            __forceinline ASString CreateEmptyString() { return ASString(&EmptyStringNode); }
            ASStringNode* CreateConstStringNode(const char* pstr, UPInt length, unsigned long stringFlags);
            __forceinline ASString CreateConstString(const char* pstr, UPInt length, unsigned long stringFlags = 0) { return ASString(CreateConstStringNode(pstr, length, stringFlags)); }
            __forceinline ASString CreateConstString(const char* pstr) { return CreateConstString(pstr, strlen(pstr)); }
            ASStringNode* CreateStringNode(const char* pstr, UPInt length);
            __forceinline ASString CreateString(const char* pstr, UPInt length) { return ASString(CreateStringNode(pstr, length)); }
            __forceinline ASString CreateString(const String& str) { return CreateString(str.ToCStr(), str.GetSize()); }

            void* unk00[8];
            ASStringNode EmptyStringNode;
        };

        namespace AS3
        {
            class StringManager
            {
            public:
                __forceinline ASString CreateConstString(const char* pstr) { return pStringManager->CreateConstString(pstr); }
                __forceinline ASString CreateEmptyString() { return pStringManager->CreateEmptyString(); }
                __forceinline ASString CreateString(const char* pstr, UPInt length) { return pStringManager->CreateString(pstr, length); }
                __forceinline ASString CreateString(const String& str) { return pStringManager->CreateString(str); }

                ASStringNode* Builtins[65];
                ASStringManager* pStringManager;
            };

            class VM
            {
            public:
                StringManager& GetStringManager() const { return StringManagerRef; }

                void* unk00[2];
                StringManager& StringManagerRef;
            };

            class Traits
            {
            public:
                VM& GetVM() const { return *pVM; }

                void* unk00[16];
                VM* pVM;
            };

            namespace Instances
            {
                namespace fl
                {
                    // stand-in: only the traits and the pattern are reached here
                    class RegExp
                    {
                    public:
                        VM& GetVM() const { return pTraits->GetVM(); }
                        ASString ToString();
                        __forceinline ASString GetSourceString()
                        {
                            ASString pattern = GetVM().GetStringManager().CreateEmptyString();
                            sourceGet(pattern);
                            return pattern;
                        }
                        __forceinline void sourceGet(ASString& result) { result = GetVM().GetStringManager().CreateString(Pattern); }

                    protected:
                        ASString optionFlagsGet();

                    public:
                        void* unk00[5];
                        Traits* pTraits;
                        void* unk30[4];
                        String Pattern;
                    };

                    // src: PC_PDB_2019 0x1421a2310
                    ASString RegExp::ToString()
                    {
                        StringManager& sm = GetVM().GetStringManager();
                        return sm.CreateConstString("/") + GetSourceString() + sm.CreateConstString("/") + optionFlagsGet();
                    }
                }
            }
        }
    }
}
}   // namespace f4m_1421a2310
