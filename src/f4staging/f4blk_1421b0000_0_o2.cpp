// src/f4staging/f4blk_1421b0000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1421b0070
#pragma push_macro("strncmp")
namespace f4m_1421b0070 {
extern "C" int FUN_142936c92(const char*, const char*, unsigned __int64);
#define strncmp FUN_142936c92

// src: PC_PDB_2019 0x1421b0070
// Scaleform::GFx::AS3::Abc::Multiname::IsFixedNumType(ConstPool const&) const

namespace Scaleform {

class StringDataPtr {
public:
    const char* pStr;
    unsigned __int64 Size;
    StringDataPtr() {}
    StringDataPtr(const char* p) : pStr(p), Size(0) {}
    StringDataPtr(const char* p, unsigned __int64 s) : pStr(p), Size(s) {}
    bool IsEmpty() const { return Size == 0; }

    bool operator==(const StringDataPtr& other) const
    {
        return (other.Size == Size &&
                (other.pStr == pStr ||
                 (pStr && other.pStr && strncmp(pStr, other.pStr, Size) == 0)));
    }
};

namespace GFx {
namespace AS3 {
namespace Abc {

class ConstPool;

template <class T> int ReadU30(const T*& data);
template <class T> StringDataPtr ReadStringPtr(const T*& data, unsigned __int64 size);

enum NamespaceKind : unsigned int {
    NS_Undefined = 0xffffffffu,
    NS_Explicit = 0,
    NS_Public = 4,
};

enum MultinameKindBits : unsigned int {
    MN_NS_Mask = 0x03,
    MN_NS_Qualified = 0x00,
    MN_NS_Runtime = 0x01,
};

class StringView {
public:
    const unsigned char* Data;
};

struct ArrayDefaultPolicy { unsigned __int64 Capacity; };
template <class T> struct ArrayLH_POD { T* Data; unsigned __int64 Size; ArrayDefaultPolicy Policy; };

class NamespaceInfo {
public:
    NamespaceKind Kind;
    char pad[4];
    StringDataPtr NameURI;
    bool IsPublic() const { return IsUserDefined(); }
    bool IsUserDefined() const { return GetKind() == NS_Public || GetKind() == NS_Explicit; }
    NamespaceKind GetKind() const { return Kind; }
    const StringDataPtr& GetNameURI() const { return NameURI; }
};

class Multiname {
public:
    int Ind;
    int NextIndex;
    unsigned int NameIndex;
    unsigned int Kind;

    bool IsQName() const
    {
        const MultinameKindBits bits = (MultinameKindBits)(Kind & MN_NS_Mask);
        return bits == MN_NS_Qualified || bits == MN_NS_Runtime;
    }
    StringDataPtr GetName(const ConstPool& cp) const;
    const NamespaceInfo& GetNamespace(const ConstPool& cp) const;
    bool IsFixedNumType(const ConstPool& cp) const;
};

class ConstPool {
public:
    unsigned long DoubleCount;
    const unsigned char* Doubles;
    ArrayLH_POD<long> ConstInt;
    ArrayLH_POD<unsigned long> ConstUInt;
    ArrayLH_POD<StringView> ConstStr;
    ArrayLH_POD<NamespaceInfo> ConstNamespace;
    char pad[0x30];
    NamespaceInfo any_namespace;

    const NamespaceInfo& GetNamespace(unsigned __int64 ind) const
    {
        if (!ind)
            return any_namespace;
        return ConstNamespace.Data[ind];
    }
};

inline StringDataPtr Multiname::GetName(const ConstPool& cp) const
{
    const unsigned char* d = cp.ConstStr.Data[NameIndex].Data;
    if (d == 0)
        return "";
    const int size = ReadU30(d);
    return ReadStringPtr(d, size);
}

inline const NamespaceInfo& Multiname::GetNamespace(const ConstPool& cp) const
{
    return cp.GetNamespace(Ind);
}

bool Multiname::IsFixedNumType(const ConstPool& cp) const
{
    bool result = false;

    if (IsQName())
    {
        const StringDataPtr name = GetName(cp);
        const NamespaceInfo& ns = GetNamespace(cp);

        if (ns.IsPublic() && ns.GetNameURI().IsEmpty())
        {
            const char* p = name.pStr;
            unsigned __int64 sz = name.Size;
            result = (name == StringDataPtr("int", 3) || StringDataPtr(p, sz) == StringDataPtr("uint", 4));
        }
    }

    return result;
}

} // namespace Abc
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1421b0070
#pragma pop_macro("strncmp")

// @f4 0x1421b0190
namespace f4m_1421b0190 {
// src: PC_PDB_2019 0x1421b0270

extern "C" int FUN_142936c92(const char* s1, const char* s2, size_t n);

namespace Scaleform {

class StringDataPtr {
public:
    const char* pStr;
    size_t Size;

    StringDataPtr(const char* pstr, size_t sz) : pStr(pstr), Size(sz) {}

    bool operator==(const StringDataPtr& other) const {
        if (Size == other.Size) {
            if (other.pStr == pStr) {
                return true;
            }
            if (pStr && FUN_142936c92(pStr, other.pStr, Size) == 0) {
                return true;
            }
        }
        return false;
    }
};

namespace GFx {
namespace AS3 {
namespace Abc {

enum MultinameKind {
    MN_QName = 0,
    MN_QNameA = 1
};

template <class T>
int ReadU30(const T*& ptr);

template <class T>
Scaleform::StringDataPtr ReadStringPtr(const T*& ptr, size_t size);

struct StringView {
    const unsigned char* Data;

    Scaleform::StringDataPtr ToStringDataPtr() const {
        const unsigned char* ptr = Data;
        if (!ptr) {
            return Scaleform::StringDataPtr("", 0);
        }
        int len = ReadU30<unsigned char>(ptr);
        return ReadStringPtr<unsigned char>(ptr, static_cast<size_t>(static_cast<intptr_t>(len)));
    }
};

struct NamespaceInfo {
    uint32_t Kind;
    uint32_t pad04;
    const char* NameStr;
    size_t NameSize;
};

class ConstPool {
public:
    uint8_t pad00[0x40];
    StringView* ConstStrData;
    uint64_t pad48;
    uint64_t pad50;
    NamespaceInfo* ConstNamespaceData;
    uint8_t pad60[0x40];
    NamespaceInfo AnyNamespace;

    const NamespaceInfo& GetNamespace(intptr_t ind) const {
        if (ind == 0) {
            return AnyNamespace;
        }
        return ConstNamespaceData[ind];
    }
};

class Multiname {
public:
    long Ind;
    long NextIndex;
    long NameIndex;
    MultinameKind Kind;

    bool IsQName() const {
        int k = Kind & 3;
        return k == MN_QName || k == MN_QNameA;
    }

    Scaleform::StringDataPtr GetName(const ConstPool& cp) const {
        return cp.ConstStrData[static_cast<uint32_t>(NameIndex)].ToStringDataPtr();
    }

    bool FUN_1421b0190(const ConstPool& cp) const;
};

bool Multiname::FUN_1421b0190(const ConstPool& cp) const {
    if (IsQName()) {
        Scaleform::StringDataPtr name = GetName(cp);
        const NamespaceInfo& ns = cp.GetNamespace(Ind);
        if ((ns.Kind & ~4u) == 0 && ns.NameSize == 0) {
            if (name == Scaleform::StringDataPtr("int", 3)) {
                return true;
            }
        }
    }
    return false;
}

}
}
}
}
}   // namespace f4m_1421b0190

// @f4 0x1421b0270
namespace f4m_1421b0270 {
// src: PC_PDB_2019 0x1421b0270

extern "C" int FUN_142936c92(const char* s1, const char* s2, size_t n);

namespace Scaleform {

class StringDataPtr {
public:
    const char* pStr;
    size_t Size;

    StringDataPtr(const char* pstr, size_t sz) : pStr(pstr), Size(sz) {}

    bool operator==(const StringDataPtr& other) const {
        if (Size == other.Size) {
            if (other.pStr == pStr) {
                return true;
            }
            if (pStr && FUN_142936c92(pStr, other.pStr, Size) == 0) {
                return true;
            }
        }
        return false;
    }
};

namespace GFx {
namespace AS3 {
namespace Abc {

enum MultinameKind {
    MN_QName = 0,
    MN_QNameA = 1
};

template <class T>
int ReadU30(const T*& ptr);

template <class T>
Scaleform::StringDataPtr ReadStringPtr(const T*& ptr, size_t size);

struct StringView {
    const unsigned char* Data;

    Scaleform::StringDataPtr ToStringDataPtr() const {
        const unsigned char* ptr = Data;
        if (!ptr) {
            return Scaleform::StringDataPtr("", 0);
        }
        int len = ReadU30<unsigned char>(ptr);
        return ReadStringPtr<unsigned char>(ptr, static_cast<size_t>(static_cast<intptr_t>(len)));
    }
};

struct NamespaceInfo {
    uint32_t Kind;
    uint32_t pad04;
    const char* NameStr;
    size_t NameSize;
};

class ConstPool {
public:
    uint8_t pad00[0x40];
    StringView* ConstStrData;
    uint64_t pad48;
    uint64_t pad50;
    NamespaceInfo* ConstNamespaceData;
    uint8_t pad60[0x40];
    NamespaceInfo AnyNamespace;

    const NamespaceInfo& GetNamespace(intptr_t ind) const {
        if (ind == 0) {
            return AnyNamespace;
        }
        return ConstNamespaceData[ind];
    }
};

class Multiname {
public:
    long Ind;
    long NextIndex;
    long NameIndex;
    MultinameKind Kind;

    bool IsQName() const {
        int k = Kind & 3;
        return k == MN_QName || k == MN_QNameA;
    }

    Scaleform::StringDataPtr GetName(const ConstPool& cp) const {
        return cp.ConstStrData[static_cast<uint32_t>(NameIndex)].ToStringDataPtr();
    }

    bool IsNumber(const ConstPool& cp) const;
};

bool Multiname::IsNumber(const ConstPool& cp) const {
    if (IsQName()) {
        Scaleform::StringDataPtr name = GetName(cp);
        const NamespaceInfo& ns = cp.GetNamespace(Ind);
        if ((ns.Kind & ~4u) == 0 && ns.NameSize == 0) {
            if (name == Scaleform::StringDataPtr("Number", 6)) {
                return true;
            }
        }
    }
    return false;
}

}
}
}
}
}   // namespace f4m_1421b0270

// @f4 0x1421b0350
#pragma push_macro("strncmp")
namespace f4m_1421b0350 {
extern "C" int FUN_142936c92(const char*, const char*, unsigned __int64);
#define strncmp FUN_142936c92

// src: PC_PDB_2019 0x1421b0350
// Scaleform::GFx::AS3::Abc::Multiname::IsNumericType(ConstPool const&) const

namespace Scaleform {

class StringDataPtr {
public:
    const char* pStr;
    unsigned __int64 Size;
    StringDataPtr() {}
    StringDataPtr(const char* p, unsigned __int64 s) : pStr(p), Size(s) {}
    bool IsEmpty() const { return Size == 0; }

    bool operator==(const StringDataPtr& other) const
    {
        return (other.Size == Size &&
                (other.pStr == pStr ||
                 (pStr && other.pStr && strncmp(pStr, other.pStr, Size) == 0)));
    }
};

namespace GFx {
namespace AS3 {
namespace Abc {

class ConstPool;

template <class T> int ReadU30(const T*& data);
template <class T> StringDataPtr ReadStringPtr(const T*& data, unsigned __int64 size);

enum MultinameKindBits : unsigned int {
    MN_NS_Mask = 0x03,
    MN_NS_Qualified = 0x00,
    MN_NS_Runtime = 0x01,
};

enum NamespaceKind : unsigned int {
    NS_Explicit = 0,
    NS_Public = 4,
};

class StringView {
public:
    unsigned __int64 Data;
};

struct ArrayDefaultPolicy { unsigned __int64 Capacity; };
template <class T> struct ArrayLH_POD { T* Data; unsigned __int64 Size; ArrayDefaultPolicy Policy; };

class NamespaceInfo {
public:
    NamespaceKind Kind;
    char pad[4];
    StringDataPtr NameURI;
    bool IsPublic() const { return Kind == NS_Public || Kind == NS_Explicit; }
    const StringDataPtr& GetNameURI() const { return NameURI; }
};

class Multiname {
public:
    int Ind;
    int NextIndex;
    unsigned int NameIndex;
    unsigned int Kind;

    bool IsFixedNumType(const ConstPool& cp) const;
    bool IsNumericType(const ConstPool& cp) const;
};

class ConstPool {
public:
    unsigned long DoubleCount;
    const unsigned char* Doubles;
    ArrayLH_POD<long> ConstInt;
    ArrayLH_POD<unsigned long> ConstUInt;
    ArrayLH_POD<StringView> ConstStr;
    ArrayLH_POD<NamespaceInfo> ConstNamespace;
    char pad[0x30];
    NamespaceInfo any_namespace;

    const NamespaceInfo& GetNamespace(unsigned __int64 ind) const
    {
        if (!ind)
            return any_namespace;
        return ConstNamespace.Data[ind];
    }
};

static inline bool isQName(unsigned int kind)
{
    unsigned int bits = kind & MN_NS_Mask;
    return bits == MN_NS_Qualified || bits == MN_NS_Runtime;
}

static inline StringDataPtr toStringDataPtr(const unsigned char* d)
{
    if (!d)
        return StringDataPtr("", 0);
    int size = ReadU30<unsigned char>(d);
    return ReadStringPtr<unsigned char>(d, size);
}

bool Multiname::IsNumericType(const ConstPool& cp) const
{
    bool result = IsFixedNumType(cp);
    if (result)
        goto done;
    if (isQName(Kind))
    {
        StringDataPtr name = toStringDataPtr((const unsigned char*)cp.ConstStr.Data[NameIndex].Data);
        const NamespaceInfo& ns = cp.GetNamespace(Ind);
        if (ns.IsPublic() && ns.GetNameURI().IsEmpty())
            result = (name == StringDataPtr("Number", 6));
    }
done:
    return result;
}

} // namespace Abc
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1421b0350
#pragma pop_macro("strncmp")

// @f4 0x1421b05b0
namespace f4m_1421b05b0 {
// src: PC_PDB_2019 0x1421b0270

extern "C" int FUN_142936c92(const char* s1, const char* s2, size_t n);

namespace Scaleform {

class StringDataPtr {
public:
    const char* pStr;
    size_t Size;

    StringDataPtr(const char* pstr, size_t sz) : pStr(pstr), Size(sz) {}

    bool operator==(const StringDataPtr& other) const {
        if (Size == other.Size) {
            if (other.pStr == pStr) {
                return true;
            }
            if (pStr && FUN_142936c92(pStr, other.pStr, Size) == 0) {
                return true;
            }
        }
        return false;
    }
};

namespace GFx {
namespace AS3 {
namespace Abc {

enum MultinameKind {
    MN_QName = 0,
    MN_QNameA = 1
};

template <class T>
int ReadU30(const T*& ptr);

template <class T>
Scaleform::StringDataPtr ReadStringPtr(const T*& ptr, size_t size);

struct StringView {
    const unsigned char* Data;

    Scaleform::StringDataPtr ToStringDataPtr() const {
        const unsigned char* ptr = Data;
        if (!ptr) {
            return Scaleform::StringDataPtr("", 0);
        }
        int len = ReadU30<unsigned char>(ptr);
        return ReadStringPtr<unsigned char>(ptr, static_cast<size_t>(static_cast<intptr_t>(len)));
    }
};

struct NamespaceInfo {
    uint32_t Kind;
    uint32_t pad04;
    const char* NameStr;
    size_t NameSize;
};

class ConstPool {
public:
    uint8_t pad00[0x40];
    StringView* ConstStrData;
    uint64_t pad48;
    uint64_t pad50;
    NamespaceInfo* ConstNamespaceData;
    uint8_t pad60[0x40];
    NamespaceInfo AnyNamespace;

    const NamespaceInfo& GetNamespace(intptr_t ind) const {
        if (ind == 0) {
            return AnyNamespace;
        }
        return ConstNamespaceData[ind];
    }
};

class Multiname {
public:
    long Ind;
    long NextIndex;
    long NameIndex;
    MultinameKind Kind;

    bool IsQName() const {
        int k = Kind & 3;
        return k == MN_QName || k == MN_QNameA;
    }

    Scaleform::StringDataPtr GetName(const ConstPool& cp) const {
        return cp.ConstStrData[static_cast<uint32_t>(NameIndex)].ToStringDataPtr();
    }

    bool IsString(const ConstPool& cp) const;
};

bool Multiname::IsString(const ConstPool& cp) const {
    if (IsQName()) {
        Scaleform::StringDataPtr name = GetName(cp);
        const NamespaceInfo& ns = cp.GetNamespace(Ind);
        if ((ns.Kind & ~4u) == 0 && ns.NameSize == 0) {
            if (name == Scaleform::StringDataPtr("String", 6)) {
                return true;
            }
        }
    }
    return false;
}

}
}
}
}
}   // namespace f4m_1421b05b0

// @f4 0x1421b0690
#pragma push_macro("strncmp")
namespace f4m_1421b0690 {
extern "C" int FUN_142936c92(const char*, const char*, unsigned __int64);
#define strncmp FUN_142936c92

// src: PC_PDB_2019 0x1421b0690
// Scaleform::GFx::AS3::Abc::Multiname::IsUInt(ConstPool const&) const

namespace Scaleform {

class StringDataPtr {
public:
    const char* pStr;
    unsigned __int64 Size;
    StringDataPtr() {}
    StringDataPtr(const char* p, unsigned __int64 s) : pStr(p), Size(s) {}
    bool IsEmpty() const { return Size == 0; }

    bool operator==(const StringDataPtr& other) const
    {
        return (other.Size == Size &&
                (other.pStr == pStr ||
                 (pStr && other.pStr && strncmp(pStr, other.pStr, Size) == 0)));
    }
};

namespace GFx {
namespace AS3 {
namespace Abc {

class ConstPool;

template <class T> int ReadU30(const T*& data);
template <class T> StringDataPtr ReadStringPtr(const T*& data, unsigned __int64 size);

enum MultinameKindBits : unsigned int {
    MN_NS_Mask = 0x03,
    MN_NS_Qualified = 0x00,
    MN_NS_Runtime = 0x01,
};

enum NamespaceKind : unsigned int {
    NS_Explicit = 0,
    NS_Public = 4,
};

class StringView {
public:
    unsigned __int64 Data;
};

struct ArrayDefaultPolicy { unsigned __int64 Capacity; };
template <class T> struct ArrayLH_POD { T* Data; unsigned __int64 Size; ArrayDefaultPolicy Policy; };

class NamespaceInfo {
public:
    NamespaceKind Kind;
    char pad[4];
    StringDataPtr NameURI;
    bool IsPublic() const { return Kind == NS_Public || Kind == NS_Explicit; }
    const StringDataPtr& GetNameURI() const { return NameURI; }
};

class Multiname {
public:
    int Ind;
    int NextIndex;
    unsigned int NameIndex;
    unsigned int Kind;

    bool IsUInt(const ConstPool& cp) const;
};

class ConstPool {
public:
    unsigned long DoubleCount;
    const unsigned char* Doubles;
    ArrayLH_POD<long> ConstInt;
    ArrayLH_POD<unsigned long> ConstUInt;
    ArrayLH_POD<StringView> ConstStr;
    ArrayLH_POD<NamespaceInfo> ConstNamespace;
    char pad[0x30];
    NamespaceInfo any_namespace;

    const NamespaceInfo& GetNamespace(unsigned __int64 ind) const
    {
        if (!ind)
            return any_namespace;
        return ConstNamespace.Data[ind];
    }
};

static inline bool isQName(unsigned int kind)
{
    unsigned int bits = kind & MN_NS_Mask;
    return bits == MN_NS_Qualified || bits == MN_NS_Runtime;
}

static inline StringDataPtr toStringDataPtr(const unsigned char* d)
{
    if (!d)
        return StringDataPtr("", 0);
    int size = ReadU30<unsigned char>(d);
    return ReadStringPtr<unsigned char>(d, size);
}

bool Multiname::IsUInt(const ConstPool& cp) const
{
    bool result = false;
    if (isQName(Kind))
    {
        StringDataPtr name = toStringDataPtr((const unsigned char*)cp.ConstStr.Data[NameIndex].Data);
        const NamespaceInfo& ns = cp.GetNamespace(Ind);
        if (ns.IsPublic() && ns.GetNameURI().IsEmpty())
            result = (name == StringDataPtr("uint", 4));
    }
    return result;
}

} // namespace Abc
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1421b0690
#pragma pop_macro("strncmp")

// @f4 0x1421b0770
namespace f4m_1421b0770 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
};

struct Object2
{
    void* __restrict m0; // +0x0
    void* m8; // +0x8
};

extern unsigned char DAT_142c4bb83[];
void FUN_1421a8850(void*, void*, __int64);
int FUN_1421a8890(void*, Object2*);

void* FUN_1421b0770(Object* apArg1, Object2* __restrict apArg2)
{
    void* tmp;
    tmp = apArg1->m0;
    if (apArg1->m0 == 0)
    {
        apArg2->m0 = DAT_142c4bb83;
        apArg2->m8 = 0;
        return apArg2;
    }
    FUN_1421a8850(apArg2, &tmp, (__int64)(FUN_1421a8890(&tmp, apArg2)));
    return apArg2;
}
}   // namespace f4m_1421b0770
