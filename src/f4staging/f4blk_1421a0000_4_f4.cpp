// src/f4staging/f4blk_1421a0000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x1421a47e0
namespace f4m_1421a47e0 {
// src: PC_PDB_2019 0x1421a47e0
// GlobalObjectCPP::decodeURIComponent (Scaleform/GFx/AS3/Obj/AS3_Obj_All.cpp): unescapes a URI component; a
// malformed one throws URIError 1052.

namespace Scaleform {
class MemoryHeap;
}

extern Scaleform::MemoryHeap* DAT_146577eb0;   // Scaleform::Memory::pGlobalHeap

namespace Scaleform {

typedef unsigned __int64 UPInt;

// src: Scaleform SDK (MemoryHeap, Free is virtual slot 12)
class MemoryHeap
{
public:
    virtual ~MemoryHeap();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual bool ArenaIsEmpty();
    virtual MemoryHeap* CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void* Alloc(UPInt size, const void* info);
    virtual void* Alloc(UPInt size, UPInt align, const void* info);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
};

// src: Scaleform SDK (Memory)
class Memory
{
public:
    static void Free(void* p) { DAT_146577eb0->Free(p); }
};

// src: Scaleform SDK (String: the data pointer carries the heap type in its low two bits)
class String
{
public:
    struct DataDesc
    {
        static const UPInt Size_Mask = 0x7FFFFFFFFFFFFFFFull;

        void Release()
        {
            if (_InterlockedDecrement(&RefCount) == 0)
                Memory::Free(this);
        }
        UPInt GetSize() const { return Size & Size_Mask; }

        UPInt Size;
        volatile long RefCount;
        char Data[1];
    };

    String();
    ~String() { GetData()->Release(); }

    DataDesc* GetData() const { return (DataDesc*)(HeapTypeBits & ~(UPInt)3); }
    const char* ToCStr() const { return GetData()->Data; }
    UPInt GetSize() const { return GetData()->GetSize(); }

    union
    {
        DataDesc* pData;
        UPInt HeapTypeBits;
    };
};

namespace GFx {

// src: Scaleform SDK (ASStringNode)
struct ASStringNode
{
    void ReleaseNode();
    void AddRef() { RefCount++; }
    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }

    const char* pData;              // 00
    void* pManager;                 // 08
    ASStringNode* pNextAlloc;       // 10
    int RefCount;                   // 18
    unsigned HashFlags;             // 1C
    unsigned Size;                  // 20
};

// src: Scaleform SDK (ASString)
class ASString
{
public:
    ASString(ASStringNode* node) : pNode(node) { pNode->AddRef(); }
    ~ASString() { pNode->Release(); }

    ASString& operator=(const ASString& s)
    {
        s.pNode->AddRef();
        pNode->Release();
        pNode = s.pNode;
        return *this;
    }

    const char* ToCStr() const { return pNode->pData; }
    UPInt GetSize() const { return pNode->Size; }

    ASStringNode* pNode;
};

// src: Scaleform SDK (ASStringManager)
class ASStringManager
{
public:
    ASStringNode* CreateStringNode(const char* pstr, UPInt length);
    __forceinline ASString CreateString(const char* pstr, UPInt length) { return ASString(CreateStringNode(pstr, length)); }
};

namespace ASUtils { namespace AS3 {
bool Unescape(const char* str, UPInt len, String& result, bool isURIComponent);
} }

namespace AS3 {

// src: Scaleform SDK (AS3 StringManager: the builtin-string table over the GFx string manager)
class StringManager
{
public:
    __forceinline ASString CreateString(const char* pstr, UPInt length) { return pStringManager->CreateString(pstr, length); }

    char m_builtins[0x208];             // 000
    ASStringManager* pStringManager;    // 208
};

class VM
{
public:
    enum ErrorID
    {
        eInvalidURIError = 1052
    };

    class Error
    {
    public:
        Error(ErrorID id, VM& vm);

        int ID;
        ASString Message;
    };

    StringManager& GetStringManager() { return *StringManagerRef; }
    void ThrowURIError(const Error& e);

    char m_pad00[0x10];
    StringManager* StringManagerRef;    // 10
};

// src: Scaleform SDK (Traits, reduced)
class Traits
{
public:
    char m_pad00[0x80];
    VM* pVM;                            // 80
};

namespace Instances {
namespace fl {

// src: PC_PDB_2019 (GlobalObjectCPP, reduced: the traits pointer of its Object base)
class GlobalObjectCPP
{
public:
    VM& GetVM() const { return *pTraits->pVM; }
    void decodeURIComponent(ASString& result, const ASString& uri);

    char m_pad00[0x28];
    Traits* pTraits;                    // 28
};

void GlobalObjectCPP::decodeURIComponent(ASString& result, const ASString& uri)
{
    String unescapedStr;
    if (!ASUtils::AS3::Unescape(uri.ToCStr(), uri.GetSize(), unescapedStr, true))
    {
        VM& vm = GetVM();
        vm.ThrowURIError(VM::Error(VM::eInvalidURIError, vm));
        return;
    }
    result = GetVM().GetStringManager().CreateString(unescapedStr.ToCStr(), unescapedStr.GetSize());
}

}
}
}
}
}
}   // namespace f4m_1421a47e0

// @f4 0x1421a4b20
namespace f4m_1421a4b20 {
// src: PC_PDB_2019 0x1421a4b20

namespace Scaleform {

class MemoryHeap {
public:
    virtual void vf00() = 0;
    virtual void vf01() = 0;
    virtual void vf02() = 0;
    virtual void vf03() = 0;
    virtual void vf04() = 0;
    virtual void vf05() = 0;
    virtual void vf06() = 0;
    virtual void vf07() = 0;
    virtual void vf08() = 0;
    virtual void vf09() = 0;
    virtual void vf10() = 0;
    virtual void vf11() = 0;
    virtual void vf12() = 0;
    virtual void vf13() = 0;
    virtual void vf14() = 0;
    virtual void vf15() = 0;
    virtual void vf16() = 0;
    virtual void vf17() = 0;
    virtual void vf18() = 0;
    virtual void vf19() = 0;
    virtual void vf20() = 0;
    virtual void vf21() = 0;
    virtual void vf22() = 0;
    virtual void vf23() = 0;
    virtual void vf24() = 0;
    virtual void vf25() = 0;
    virtual void vf26() = 0;
    virtual void vf27() = 0;
    virtual void vf28() = 0;
    virtual void vf29() = 0;
    virtual void vf30() = 0;
    virtual void vf31() = 0;
    virtual void vf32() = 0;
    virtual void vf33() = 0;
    virtual void vf34() = 0;
    virtual void vf35() = 0;
    virtual void vf36() = 0;
    virtual void vf37() = 0;
    virtual void vf38() = 0;
    virtual void vf39() = 0;
    virtual void vf40() = 0;
    virtual void vf41() = 0;
    virtual void vf42() = 0;
    virtual void vf43() = 0;
    virtual void vf44() = 0;
    virtual void vf45() = 0;
    virtual void vf46() = 0;
    virtual void vf47() = 0;
    virtual void vf48() = 0;
    virtual MemoryHeap* GetHeapByAddress(const void*) = 0;
};
extern MemoryHeap* DAT_146577eb0;

class String {
protected:
    struct DataDesc {
        unsigned __int64 Size;
        volatile long RefCount;
        char Data[1];
        unsigned __int64 GetSize() const { return Size & 0x7fffffffffffffffULL; }
    };
    union {
        DataDesc* pData;
        unsigned __int64 HeapTypeBits;
    };
public:
    const char* GetChars() const {
        return (const char*)((uintptr_t)pData & ~(uintptr_t)3) + 0xc;
    }
    unsigned __int64 GetLength() const {
        const DataDesc* d = (const DataDesc*)((uintptr_t)pData & ~(uintptr_t)3);
        return d->Size & 0x7fffffffffffffffULL;
    }
    String() throw();
    ~String() {
        DataDesc* d = (DataDesc*)((uintptr_t)pData & ~(uintptr_t)3);
        if (_InterlockedDecrement(&d->RefCount) == 0) {
            void* alloc = DAT_146577eb0;
            void** vt = *(void***)alloc;
            ((void (*)(void*, void*))vt[0x60 / 8])(alloc, d);
        }
    }
};

namespace GFx {

struct ASStringManager;

struct ASStringNode {
    const char* pData;           // +0x00
    ASStringManager* pManager;   // +0x08
    ASStringNode* pLower;        // +0x10
    unsigned int RefCount;       // +0x18
    unsigned int HashFlags;      // +0x1c
    unsigned int Size;           // +0x20

    void AddRef() { ++RefCount; }
    void Release() { if (--RefCount == 0) ReleaseNode(); }
    void ReleaseNode();
};

class ASString {
public:
    ASStringNode* pNode;
    ASString(ASStringNode* node) : pNode(node) { pNode->AddRef(); }
    ASString& operator=(const ASString& other) {
        ASStringNode* n = other.pNode;
        n->AddRef();
        ASStringNode* old = pNode;
        if (--old->RefCount == 0) old->ReleaseNode();
        pNode = n;
        return *this;
    }
    ~ASString() { pNode->Release(); }
};

struct ASStringManager {
    ASStringNode* CreateStringNode(const char* chars, size_t length);
};

namespace ASUtils {
namespace AS3 {
void EncodeURI(const char* uri, size_t length, String& result, bool encodeReserved);
}
}

namespace AS3 {
namespace Instances {
namespace fl {

class GlobalObjectCPP {
public:
    char pad_00[0x28];
    void* pTraits;

    void encodeURI(ASString& result, const ASString& uri);
};

// src: PC_PDB_2019 0x1421a4b20
void GlobalObjectCPP::encodeURI(ASString& result, const ASString& uri)
{
    String encodedStr;
    ASUtils::AS3::EncodeURI(uri.pNode->pData, uri.pNode->Size, encodedStr, false);

    void* obj1 = *(void**)((char*)pTraits + 0x80);
    void* obj2 = *(void**)((char*)obj1 + 0x10);
    ASStringManager* manager = *(ASStringManager**)((char*)obj2 + 0x208);

    ASString tmp(manager->CreateStringNode(encodedStr.GetChars(), encodedStr.GetLength()));
    result = tmp;
}

} // namespace fl
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1421a4b20

// @f4 0x1421a4cb0
namespace f4m_1421a4cb0 {
// src: PC_PDB_2019 0x1421a4cb0 (function name, class names)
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
                void Escape(const char* str, unsigned __int64 length, String& escapedStr, bool flag);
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
                    // src: PDB 1.10.155 (base, escape)
                    class GlobalObjectCPP : public Object
                    {
                    public:
                        void escape(Value& result, unsigned int argc, const Value* const argv);
                    };

                    void GlobalObjectCPP::escape(Value& result, unsigned int argc, const Value* const argv)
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
                                    String escapedStr;
                                    ASUtils::AS3::Escape(s.ToCStr(), s.GetSize(), escapedStr, false);
                                    result = GetVM().GetStringManager().CreateString(escapedStr.ToCStr(), escapedStr.GetSize());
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
}   // namespace f4m_1421a4cb0
