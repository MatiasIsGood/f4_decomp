// src/f4staging/f4blk_1421b0000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <atomic>

// @f4 0x1421b3340
namespace f4m_1421b3340 {
struct State_1421b2c80;

struct Result_1421b3340
{
    uint8_t unk00[0x18];
    int32_t index;              
};
uint32_t FUN_1421a8890(State_1421b2c80*);
bool FUN_1421b4060(void *self, void *key, Result_1421b3340 *result);

bool FUN_1421b3340(void *self, void *key, Result_1421b3340 *result)
{
    int index = FUN_1421a8890((State_1421b2c80*)((char *)self + 8));
    result->index = index;
    bool found = FUN_1421b4060(self, key, result);
    int32_t resultIndex = result->index;
    return found && resultIndex >= 0;
}
}   // namespace f4m_1421b3340

// @f4 0x1421b33b0
namespace f4m_1421b33b0 {
namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            namespace Abc
            {
                class TraitTable;

                struct HasCode
                {
                    uint64_t unk00;
                    uint64_t unk08;
                    uint64_t unk10;
                    uint64_t unk18;
                };

                struct InstanceInterfaces
                {
                    uint64_t unk00;
                    uint64_t unk08;
                };

                class Instance : public HasCode
                {
                public:
                    uint8_t flags;
                    int32_t name_ind;
                    int32_t super_name_ind;
                    int32_t protected_namespace_ind;
                    InstanceInterfaces implemented_interfaces;
                };

                class Reader
                {
                public:
                    uint64_t Size;
                    const uint8_t* CP;

                    bool FUN_1421b33b0(TraitTable& t, Instance& obj);
                };
            }
        }
    }
}

extern "C" int FUN_1421a8890(const uint8_t*& cp);
extern "C" bool FUN_1421b2bc0(void* reader, void* interfaces);
extern "C" bool FUN_1421b3340(void* reader, void* t, void* hasCode);

bool Scaleform::GFx::AS3::Abc::Reader::FUN_1421b33b0(Scaleform::GFx::AS3::Abc::TraitTable& t,
                                                     Scaleform::GFx::AS3::Abc::Instance& obj)
{
    obj.name_ind = FUN_1421a8890(CP);
    obj.super_name_ind = FUN_1421a8890(CP);

    uint8_t flags = *CP;
    ++CP;
    obj.flags = flags;

    bool valid = obj.name_ind >= 0 && obj.super_name_ind >= 0;

    if ((flags & 8) != 0)
    {
        if (valid)
            obj.protected_namespace_ind = FUN_1421a8890(CP);
        else
            valid = false;
    }
    else if (!valid)
    {
        valid = false;
    }

    if (valid && FUN_1421b2bc0(this, &obj.implemented_interfaces) && FUN_1421b3340(this, &t, &obj))
        return true;
    return false;
}
}   // namespace f4m_1421b33b0

// @f4 0x1421b3460
namespace f4m_1421b3460 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
};

struct Object2
{
    uint8_t pad0[0x18];
    int m18; // +0x18
    int m1c; // +0x1c
    int m20; // +0x20
    int m24; // +0x24
    int m28; // +0x28
    uint8_t pad2c[0xc];
    void* m38; // +0x38
    unsigned char m40; // +0x40
};

int FUN_1421a8890(void*);
unsigned char FUN_1421b2940(void*, void*);
unsigned char FUN_1421b4060(void*, void*, void*);

unsigned char FUN_1421b3460(Object* apArg1, void* apArg2, Object2* apArg3)
{
    apArg3->m18 = FUN_1421a8890(&apArg1->m8);
    apArg3->m1c = FUN_1421a8890(&apArg1->m8);
    apArg3->m20 = FUN_1421a8890(&apArg1->m8);
    apArg3->m24 = FUN_1421a8890(&apArg1->m8);
    apArg3->m28 = FUN_1421a8890(&apArg1->m8);
    apArg3->m38 = apArg1->m8;
    (*(__int64*)&apArg1->m8) += (__int64)FUN_1421a8890(&apArg1->m8);
    unsigned char value2;
    if (((FUN_1421b2940(apArg1, &apArg3->m40)) != 0 && (FUN_1421b4060(apArg1, apArg2, apArg3)) != 0) && apArg3->m18 >= 0)
    {
        value2 = 1;
    }
    else
    {
        value2 = 0;
    }
    return value2;
}
}   // namespace f4m_1421b3460

// @f4 0x1421b36e0
namespace f4m_1421b36e0 {
namespace Scaleform {

template <int N>
class NewOverrideBase {};

struct ArrayDefaultPolicy {};

template <class T, int Stat, class Policy>
class ArrayLH_POD
{
public:
    T* Data;
    uint64_t Size;
    uint64_t Policy_;
};

namespace GFx { namespace AS3 { namespace Abc {

template <class T> int ReadU30(const T*& pos);

class TraitTable : public NewOverrideBase<338>
{
public:
    char data[0x18];
};

class HasCode
{
public:
    ArrayLH_POD<long, 338, ArrayDefaultPolicy> Traits;     // 0x00
};

class ScriptInfo : public HasCode
{
public:
    int MethodInfoInd;                                    // 0x18
};

class Reader : public NewOverrideBase<338>
{
public:
    bool Read(TraitTable& t, ScriptInfo& obj);
    bool ReadTraits(TraitTable& t, ArrayLH_POD<long, 338, ArrayDefaultPolicy>& traits);

    const uint64_t Size;
    const unsigned char* CP;
};

// src: PC_PDB_2019 0x1421b36e0
bool Reader::Read(TraitTable& t, ScriptInfo& obj)
{
    obj.MethodInfoInd = ReadU30(CP);
    if (ReadTraits(t, obj.Traits) && obj.MethodInfoInd >= 0)
        return true;
    return false;
}

} } } }
}   // namespace f4m_1421b36e0

// @f4 0x1421b3910
namespace f4m_1421b3910 {
struct Result_1421b3340;
struct State_1421b2c80;

struct Result_1421b3910
{
    uint8_t unk00[0x18];
    int32_t index;              
};
uint32_t FUN_1421a8890(State_1421b2c80*);
bool FUN_1421b4060(void*,void*,Result_1421b3340*);

bool FUN_1421b3910(void *self, void *key, Result_1421b3910 *result)
{
    int index = FUN_1421a8890((State_1421b2c80*)((char *)self + 8));
    result->index = index;
    bool found = FUN_1421b4060(self, key, (Result_1421b3340*)result);
    int32_t resultIndex = result->index;
    return found && resultIndex >= 0;
}
}   // namespace f4m_1421b3910

// @f4 0x1421b3970
namespace f4m_1421b3970 {
extern "C" int FUN_1421a8890(__int64);
extern "C" void FUN_1421b0770(__int64, __int64);
extern "C" __int64 FUN_1421b1c60(__int64);
extern "C" int FUN_1421b47f0(__int64, __int64, __int64);

bool FUN_1421b3970(__int64 a0, __int64 a1, __int64 a2)
{
    struct { __int64 q[2]; } lframe;

    __int64 v1008;
    __int64 v1010;
    __int64 v1011;
    __int64 v1012;
    unsigned int v1017;
    __int64 v1026;
    __int64 v1027;

    __int64 v1029;
    __int64 v1043;
    __int64 v1044;
    __int64 v1045;
    unsigned int v1050;
    __int64 v1059;
    bool v1060;
    __int64 v1061;
    __int64 v1062;
    __int64 v1063;
    __int64 v1064;
    __int64 v1065;

    __int64 v1093;
    __int64 v1094;
    unsigned int v1099;
    __int64 v1109;
    __int64 v1110;

    unsigned int v1116;
    __int64 t17;
    __int64 t3;
    v1008 = (__int64)((__int64)(a0) + (__int64)8);
    __int64 v1009;
    v1009 = (__int64)((__int64)(a2));
    v1010 = (__int64)((__int64)(a1));
    v1011 = (__int64)(v1008);
    v1012 = (unsigned int)((unsigned int)0);
    v1017 = (int)FUN_1421a8890((__int64)(v1011));
    __int64 v1028;
    if (v1017 == (unsigned int)0) {
        *(__int64*)((char*)(v1009)) = (__int64)(v1012);
        *(__int64*)((char*)(v1009) + 8) = (__int64)(v1012);
    } else {
        v1026 = (unsigned int)(v1017);
        v1027 = (__int64)(*(__int64*)((char*)(v1010) + 64));
        v1028 = (__int64)((__int64)&lframe);
        t3 = (__int64)(v1026 << (int)3);
        v1029 = (__int64)(v1027 + t3);
        FUN_1421b0770((__int64)(v1029), (__int64)(v1028));
        v1043 = lframe.q[0];
        v1044 = lframe.q[1];
        std::atomic_signal_fence(std::memory_order_seq_cst);
        *(__int64*)((char*)(v1009)) = (__int64)(v1043);
        *(__int64*)((char*)(v1009) + 8) = (__int64)(v1044);
    }
    v1045 = (__int64)(v1008);
    v1050 = (int)FUN_1421a8890((__int64)(v1045));
    v1059 = (__int64)(v1009 + (__int64)16);
    v1060 = true;
    v1062 = (unsigned int)(v1050);
    v1061 = (__int64)((int)(v1050));
    if ((unsigned __int64)(v1061) > (unsigned __int64)*(__int64*)((char*)(v1059) + 16)) {
        v1063 = (__int64)(v1061);
        v1064 = (__int64)(v1059);
        v1065 = (__int64)(v1059);
        FUN_1421b47f0((__int64)(v1065), (__int64)(v1064), (__int64)(v1063));
    }
    __int64 v1084;
    if ((int)((unsigned int)(v1062)) > (int)0) {
        __int64 v1079;
        do {
            v1079 = (__int64)(v1059);
            v1084 = (__int64)FUN_1421b1c60((__int64)(v1079));
            v1093 = (__int64)(v1084);
            if (v1060) {
                v1094 = (__int64)(v1008);
                v1099 = (int)FUN_1421a8890((__int64)(v1094));
                *(int*)((char*)(v1093)) = (int)(v1099);
                v1060 = true;
            } else {
                v1060 = false;
            }
            v1062 = (__int64)(v1062 - (__int64)1);
        } while (v1062 != (__int64)0);
    }
    __int64 v1111;
    if (v1061 > (__int64)0) {
        do {
            v1109 = (__int64)(*(__int64*)((char*)(v1059)));
            t17 = (__int64)(v1012 << (int)3);
            v1110 = (__int64)(v1109 + t17);
            if (v1060) {
                v1111 = (__int64)(v1008);
                v1116 = (int)FUN_1421a8890((__int64)(v1111));
                *(int*)((char*)(v1110) + 4) = (int)(v1116);
                v1060 = true;
            } else {
                v1060 = false;
            }
            v1012 = (__int64)(v1012 + (__int64)1);
        } while (v1012 < v1061);
    }
    return v1060;
}
}   // namespace f4m_1421b3970

// @f4 0x1421b3c30
namespace f4m_1421b3c30 {
extern int FUN_1421a8890(const unsigned char *&cursor);

namespace Scaleform { namespace GFx { namespace AS3 { namespace Abc {
enum NameKind {
    QName, RTQName, MultinameKind, RTQNameL = 5, MultinameL,
    QNameA = 8, RTQNameA, MultinameA, RTQNameLA = 13, MultinameLA,
    TypeName = 16, InvalidName = 32
};
class Multiname {
public:
    int nameSpace, typeParameter, name;
    NameKind kind;
};
class ConstPool {
public:
    char precedingPools[0x88];
    Multiname *names;
};
class Reader {
public:
    const unsigned char *start, *cursor;
    bool Read(const ConstPool &pool, Multiname &out);
    bool readIndex(int &out) { out = FUN_1421a8890(cursor); return true; }
};

bool Reader::Read(const ConstPool &pool, Multiname &out) {
    bool ok = true;
    NameKind kind;
    const unsigned char byte = *cursor;
    ++cursor;
    switch (byte) {
    case 7: kind = QName; break;
    case 13: kind = QNameA; break;
    case 15: kind = RTQName; break;
    case 16: kind = RTQNameA; break;
    case 17: kind = RTQNameL; break;
    case 18: kind = RTQNameLA; break;
    case 9: kind = MultinameKind; break;
    case 27: kind = MultinameL; break;
    case 14: kind = MultinameA; break;
    case 28: kind = MultinameLA; break;
    case 29: kind = TypeName; break;
    default: kind = InvalidName; ok = false; break;
    }
    out.kind = kind;
    switch (kind) {
    case QName: case QNameA:
        ok = ok && readIndex(out.nameSpace) && readIndex(out.name);
        break;
    case RTQName: case RTQNameA:
        ok = ok && readIndex(out.name);
        break;
    case MultinameKind: case MultinameA:
        ok = ok && readIndex(out.name) && readIndex(out.nameSpace);
        break;
    case MultinameL: case MultinameLA:
        ok = ok && readIndex(out.nameSpace);
        break;
    case TypeName: {
        int index, count;
        ok = ok && readIndex(index);
        if (ok) out = pool.names[index];
        ok = ok && readIndex(count) && count == 1 && readIndex(out.typeParameter);
        break;
    }
    }
    if (!ok) out.kind = InvalidName;
    return ok;
}

} } } }
}   // namespace f4m_1421b3c30

// @f4 0x1421b3eb0
namespace f4m_1421b3eb0 {
extern const char DAT_142c4bb83[];

namespace Scaleform
{
    typedef unsigned __int64 UPInt;
    typedef unsigned char UInt8;
    typedef unsigned long UInt32;

    class StringDataPtr
    {
    public:
        StringDataPtr(const char* pstr, UPInt sz) : pStr(pstr), Size(sz) {}

        const char* pStr;
        UPInt Size;
    };

    namespace GFx
    {
        namespace AS3
        {
            namespace Abc
            {
                template <typename T>
                int ReadU30(const T*& p);

                enum NamespaceKind
                {
                    NS_Public = 0,
                    NS_Protected = 1,
                    NS_StaticProtected = 2,
                    NS_Private = 3,
                    NS_Explicit = 4,
                    NS_PackageInternal = 5
                };

                enum
                {
                    CONSTANT_PrivateNs = 0x05,
                    CONSTANT_Namespace = 0x08,
                    CONSTANT_PackageNamespace = 0x16,
                    CONSTANT_PackageInternalNs = 0x17,
                    CONSTANT_ProtectedNamespace = 0x18,
                    CONSTANT_ExplicitNamespace = 0x19,
                    CONSTANT_StaticProtectedNs = 0x1A
                };

                class StringView
                {
                public:
                    StringDataPtr ToStringDataPtr() const;

                    const char* pStr;
                };

                class ConstPool
                {
                public:
                    const StringView& GetString(UPInt ind) const { return Strings[ind]; }

                    char pad00[0x40];
                    StringView* Strings;
                };

                class NamespaceInfo
                {
                public:
                    void SetKind(NamespaceKind k) { Kind = k; }

                    NamespaceKind Kind;
                    StringDataPtr NameURI;
                };

                class Reader
                {
                public:
                    UInt8 ReadU8() { return *CP++; }
                    bool Read(const ConstPool& cp, NamespaceInfo& obj);

                    const void* pFile;
                    const UInt8* CP;
                };

                // src: PC_PDB_2019 0x1421b3eb0
                bool Reader::Read(const ConstPool& cp, NamespaceInfo& obj)
                {
                    const UInt8 kind = ReadU8();
                    const StringDataPtr empty(DAT_142c4bb83, 0);
                    const UInt32 name_ind = ReadU30(CP);
                    if (name_ind == 0)
                        obj.NameURI = empty;
                    else
                    {
                        const StringDataPtr s = cp.GetString(name_ind).ToStringDataPtr();
                        obj.NameURI = StringDataPtr(s.pStr, s.Size);
                    }
                    bool ok = true;
                    switch (kind)
                    {
                    case CONSTANT_Namespace:
                    case CONSTANT_PackageNamespace:
                        obj.Kind = NS_Public;
                        break;
                    case CONSTANT_PackageInternalNs:
                        obj.Kind = NS_PackageInternal;
                        break;
                    case CONSTANT_ProtectedNamespace:
                        obj.Kind = NS_Protected;
                        break;
                    case CONSTANT_ExplicitNamespace:
                        obj.Kind = NS_Explicit;
                        break;
                    case CONSTANT_StaticProtectedNs:
                        obj.Kind = NS_StaticProtected;
                        break;
                    case CONSTANT_PrivateNs:
                        obj.Kind = NS_Private;
                        break;
                    default:
                        ok = false;
                        break;
                    }
                    return ok;
                }
            }
        }
    }
}
}   // namespace f4m_1421b3eb0

// @f4 0x1421b3fe0
namespace f4m_1421b3fe0 {
// src: PC_PDB_2019 0x1421b3fe0
// Scaleform::GFx::AS3::Abc::Reader::Read(ConstPool const&, StringDataPtr&, StringDataPtr const&)
namespace Scaleform {
class StringDataPtr { public: const char* pStr; unsigned __int64 Size; };
namespace GFx { namespace AS3 { namespace Abc {

class ConstPool;
template <class T> int ReadU30(const T*& data);

class Reader {
public:
    const unsigned __int64 Size;
    const unsigned char* CP;
    bool Read(ConstPool const& cp, Scaleform::StringDataPtr& obj, Scaleform::StringDataPtr const& zero_val);
};

class StringView { public: unsigned __int64 Data; Scaleform::StringDataPtr ToStringDataPtr() const; };

struct ArrayDefaultPolicy { unsigned __int64 Capacity; };
template <class T> struct ArrayLH_POD { T* Data; unsigned __int64 Size; ArrayDefaultPolicy Policy; };

class ConstPool {
public:
    unsigned long DoubleCount;
    const unsigned char* Doubles;
    ArrayLH_POD<long> ConstInt;
    ArrayLH_POD<unsigned long> ConstUInt;
    ArrayLH_POD<StringView> ConstStr;
};

inline StringDataPtr Make(const char* p, unsigned __int64 s)
{
    StringDataPtr r;
    r.pStr = p;
    r.Size = s;
    return r;
}

bool Reader::Read(ConstPool const& cp, Scaleform::StringDataPtr& obj, Scaleform::StringDataPtr const& zero_val)
{
    unsigned int i = ReadU30<unsigned char>(CP);
    if (i == 0) { obj = zero_val; return true; }
    Scaleform::StringDataPtr tmp = cp.ConstStr.Data[i].ToStringDataPtr();
    obj = Make(tmp.pStr, tmp.Size);
    return true;
}

} // namespace Abc
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1421b3fe0
