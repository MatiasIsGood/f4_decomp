// src/f4staging/f4blk_142180000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>

// @f4 0x142186310
namespace f4m_142186310 {
// Empty stub: returns immediately without touching any state.
void FUN_142186310() {
}
}   // namespace f4m_142186310

// @f4 0x142186320
namespace f4m_142186320 {
// Empty stub: returns immediately without touching any state.
void FUN_142186320() {
}
}   // namespace f4m_142186320

// @f4 0x1421866b0
namespace f4m_1421866b0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x28];
    Object2* m28;
    uint8_t pad30[0x18];
    void* m48;
};

struct Object2
{
    uint8_t pad0[0x80];
    void* m80;
};

struct ValueA
{
    uint32_t m0;
    uint8_t pad4[0x4];
    void* m8;
    void* m10;
    void* m18;
};

struct ValueB
{
    uint32_t m0;
    uint8_t pad4[0x4];
    void* m8;
    void* m10;
    void* m18;
};

extern "C" void FUN_14207dae0(void*);
extern "C" void FUN_14207db50(void*);
extern "C" void FUN_142098020(void*, void*, void*, void*, int, void*, unsigned char);
extern "C" void* FUN_1420ae1d0();
extern "C" void FUN_1420c6890(void*);
extern "C" void FUN_1420c6b30(void*);

void FUN_1421866b0(Object* this_, void* _this, unsigned int argc, void* argv, bool discard_result)
{
    ValueB tmp;
    ValueA tmp2;
    void* thunk = this_->m48;
    tmp.m0 = 5;
    tmp.m8 = 0;
    tmp.m10 = thunk;
    void* vm = this_->m28->m80;
    ValueA* result = (ValueA*)FUN_1420ae1d0();
    tmp2.m0 = result->m0;
    tmp2.m8 = result->m8;
    tmp2.m10 = result->m10;
    tmp2.m18 = result->m18;
    uint32_t flags = result->m0;
    if ((int)(flags & 0x1f) > 9)
    {
        uint8_t shifted = (uint8_t)(flags >> 9);
        if ((shifted & 1) != 0)
        {
            FUN_14207db50(result);
        }
        else
        {
            FUN_14207dae0(result);
        }
    }
    bool notDiscard = !discard_result;
    FUN_142098020(vm, &tmp, _this, &tmp2, argc, argv, notDiscard);
    uint32_t flags2 = tmp2.m0;
    if ((int)(flags2 & 0x1f) > 9)
    {
        uint8_t shifted = (uint8_t)(flags2 >> 9);
        if ((shifted & 1) != 0)
        {
            FUN_1420c6b30(&tmp2);
        }
        else
        {
            FUN_1420c6890(&tmp2);
        }
    }
    uint32_t flags3 = tmp.m0;
    if ((int)(flags3 & 0x1f) > 9)
    {
        uint8_t shifted = (uint8_t)(flags3 >> 9);
        if ((shifted & 1) != 0)
        {
            FUN_1420c6b30(&tmp);
        }
        else
        {
            FUN_1420c6890(&tmp);
        }
    }
}
}   // namespace f4m_1421866b0

// @f4 0x1421867d0
namespace f4m_1421867d0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0x28];
    Object3* m28;
    uint8_t pad30[0x20];
    Object2* m50;
};

struct Object2
{
    uint8_t pad0[0x28];
    void* m28;
};

struct Object3
{
    uint8_t pad0[0x80];
    void* m80;
};

struct Object4
{
    uint8_t pad0[0x18];
    int m18;
};

struct StackObj30
{
    uint8_t pad0[0x8];
    Object4* m8;
};

extern "C" void* FUN_1420a3550(void*, void*);
extern "C" unsigned char FUN_1420b4e80(void*, void*);
extern "C" void* FUN_14205fb80(void*, int, void*);
extern "C" void FUN_1420d8800(void*, void*);
extern "C" void FUN_142186950(Object*, void*, void*, int, void*);
extern "C" void FUN_1421aca00(void*);

void FUN_1421867d0(Object* apArg1, void* apArg2, void* apArg3, int apArg4, void* apArg5)
{
    StackObj30 tmp;
    void* value = apArg1->m50->m28;
    void* vm = apArg1->m28->m80;
    void* result = FUN_1420a3550(vm, apArg2);
    unsigned char result2 = FUN_1420b4e80(value, result);
    if (result2 == 0)
    {
        void* value4 = apArg1->m28->m80;
        void* result3 = FUN_14205fb80(&tmp, 0x40a, value4);
        FUN_1420d8800(value4, result3);
        Object4* ref = tmp.m8;
        if (--ref->m18 != 0)
        {
            return;
        }
        FUN_1421aca00(ref);
    }
    else
    {
        FUN_142186950(apArg1, apArg2, apArg3, apArg4, apArg5);
    }
}
}   // namespace f4m_1421867d0

// @f4 0x142186890
namespace f4m_142186890 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    virtual void vf1();
    virtual void vf0();
    virtual void vf2();
    virtual void vf4();
    virtual void vf6();
    virtual void vf3();
    virtual void vf5();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void* vf21(void*, int, void*, unsigned char) throw();
    uint8_t pad8[0x18];
    int m20; // +0x20
    uint8_t pad24[0x4];
    Object2* m28; // +0x28
    void FUN_142186890(void* apArg2, void* apArg3, int apArg4, void* apArg5);
};

struct Object2
{
    uint8_t pad0[0x80];
    Object3* m80; // +0x80
};

struct Object3
{
    uint8_t pad0[0xa8];
    bool ma8; // +0xa8
};

void* FUN_142093ff0(void*, int);
void* FUN_1420c6790(Object*);
void* FUN_14219d4b0(Object*, void*);

void Object::FUN_142186890(void* apArg2, void* apArg3, int apArg4, void* apArg5)
{
    this->vf21(apArg2, apArg4, apArg5, 0);
    if (this->m28->m80->ma8 == 0)
    {
        this->m20 = 0x8fbfffff & ((&this->m20)[0] + 1);
        FUN_142093ff0((&this->m28->m80)[0], 1);
        if (!this->m28->m80->ma8)
        {
            FUN_14219d4b0(this, apArg3);
        }
        if ((((unsigned __int64)this) & 1) == 0 && (0x3fffff & this->m20) != 0)
        {
            auto t1 = this->m20;
            this->m20 = t1 - 1;
            FUN_1420c6790(this);
        }
    }
}
}   // namespace f4m_142186890

// @f4 0x142186940
namespace f4m_142186940 {
// Empty stub: returns immediately without touching any state.
void FUN_142186940() {
}
}   // namespace f4m_142186940

// @f4 0x142186950
namespace f4m_142186950 {
struct StackObj40
{
    int m0;
    uint8_t pad4[0x4];
    void* m8;
    void* m10;
};

struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x28];
    Object2* m28;
    uint8_t pad30[0x18];
    void* m48;
};

struct Object2
{
    uint8_t pad0[0x80];
    void* m80;
};

void FUN_142098020(void*, void*, void*, void*, int, void*, unsigned char);
void FUN_1420c6890(void*);
void FUN_1420c6b30(void*);

void FUN_142186950(Object* apArg1, void* apArg2, void* apArg3, int apArg4, void* apArg5)
{
    StackObj40 tmp;
    Object2* value = apArg1->m28;
    tmp.m10 = apArg1->m48;
    tmp.m0 = 5;
    tmp.m8 = 0;
    FUN_142098020(value->m80, &tmp, apArg2, apArg3, apArg4, apArg5, 0);
    unsigned int val = tmp.m0;
    int ty = val & 0x1f;
    if (ty > 9)
    {
        uint8_t shifted = (uint8_t)(val >> 9);
        if (shifted & 1)
            FUN_1420c6b30(&tmp);
        else
            FUN_1420c6890(&tmp);
    }
}
}   // namespace f4m_142186950

// @f4 0x1421869d0
namespace f4m_1421869d0 {
void FUN_14215d930(void*, void*);

void* FUN_1421869d0(void* apArg1, void* apArg2)
{
    FUN_14215d930(apArg1, apArg2);
    return apArg2;
}
}   // namespace f4m_1421869d0

// @f4 0x1421869f0
namespace f4m_1421869f0 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform { namespace GFx { namespace AS3 {

class Value
{
    uint8_t unknown000[0x48];
};

bool StrictEqual(const Value& left, const Value& right);

struct NamespaceEntry
{
    uint8_t unknown000[0x38];
    const void* type;
    uint8_t unknown040[0x8];
    Value value;
};

struct NamespaceArray
{
    NamespaceEntry** entries;
    uint64_t count;
};

}}}

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl {

struct Namespace
{
    uint8_t unknown000[0x38];
    const void* type;
    uint8_t unknown040[0x8];
    Value value;
};

}}}}}

bool FUN_1421869f0(const Scaleform::GFx::AS3::NamespaceArray* object, const Scaleform::GFx::AS3::Instances::fl::Namespace& key)
{
    uint64_t count = object->count;
    for (uint64_t index = 0; index < count; ++index)
    {
        Scaleform::GFx::AS3::NamespaceEntry* entry = object->entries[index];
        if (entry->type == key.type && Scaleform::GFx::AS3::StrictEqual(entry->value, key.value))
            return true;
    }
    return false;
}
}   // namespace f4m_1421869f0

// @f4 0x142186b20
namespace f4m_142186b20 {
// src: PC_PDB_2019 0x142186b20
namespace Scaleform { namespace GFx {

struct ASStringNode
{
    char pad[0x18];
    unsigned int RefCount;
    void ReleaseNode();
    void AddRef() { ++RefCount; }
    void Release() { if (--RefCount == 0) ReleaseNode(); }
};

class ASString
{
public:
    explicit ASString(ASStringNode* pnode) : pNode(pnode) { pNode->AddRef(); }
    ~ASString() { pNode->Release(); }
    bool operator==(const ASString& str) const { return pNode == str.pNode; }
    ASStringNode* pNode;
};

namespace AS3 {

class Value
{
public:
    enum KindType { kUndefined = 0, kNamespace = 10, kObject = 12 };
    unsigned int Flags;
    void* Bonus;
    void* pValue;
    KindType GetKind() const { return (KindType)(Flags & 0x1F); }
    bool IsUndefined() const { return GetKind() == kUndefined; }
    bool IsNull() const
    {
        unsigned int k = GetKind();
        return ((k - kObject) <= 3 || k == kNamespace) && pValue == 0;
    }
    ASStringNode* GetStringNode() const { return (ASStringNode*)pValue; }
};

namespace Instances { namespace fl {
class Namespace
{
public:
    char pad[0x48];
    Value Prefix; // +0x48
    const Value& GetPrefix() const { return Prefix; }
};
} }

class NamespaceArray
{
public:
    Instances::fl::Namespace** Data;
    unsigned __int64 Size;
    unsigned __int64 Policy;
    void* pHeap;

    bool FindByPrefix(const ASString& pref) const;
};

bool NamespaceArray::FindByPrefix(const ASString& pref) const
{
    bool found = false;
    const unsigned __int64 size = Size;
    unsigned __int64 i = 0;
    do
    {
        if (i >= size)
            break;
        const Value& prefix = Data[i]->GetPrefix();
        if (!prefix.IsUndefined() && !prefix.IsNull())
            found = (ASString(prefix.GetStringNode()) == pref);
        ++i;
    } while (!found);
    return found;
}

} } }
}   // namespace f4m_142186b20

// @f4 0x142186f30
namespace f4m_142186f30 {
// src: PC_PDB_2019 0x142186f30

namespace Scaleform
{
    namespace GFx
    {
        class ASString;

        namespace AS3
        {
            class SlotInfo;
            class Traits;

            namespace Instances
            {
                namespace fl
                {
                    class Namespace
                    {
                    };
                }
            }

            class Object;

            // The fixed-slot lookup shared by every object.
            SlotInfo const* FindFixedSlot(const Traits& traits, ASString const& name,
                                          Instances::fl::Namespace const& ns, unsigned __int64& index,
                                          Object* pObject);

            class Object
            {
            public:
                SlotInfo const* FindFixedSlot(ASString const& name, Instances::fl::Namespace const& ns,
                                             unsigned __int64& index);

            private:
                uint8_t m_reserved[0x28];
                Traits* pTraits;
            };

            // src: PC_PDB_2019 0x142186f30
            SlotInfo const* Object::FindFixedSlot(ASString const& name, Instances::fl::Namespace const& ns,
                                                 unsigned __int64& index)
            {
                return Scaleform::GFx::AS3::FindFixedSlot(*pTraits, name, ns, index, this);
            }
        }
    }
}
}   // namespace f4m_142186f30

// @f4 0x142186f50
namespace f4m_142186f50 {
namespace Scaleform {
namespace GFx {

struct ASStringNode {
    const char* pData;
};

class ASString {
public:
    ASStringNode* pNode;
};

namespace AS3 {

namespace Instances {
namespace fl {
class Namespace;
}
}

class VM {
public:
    uint8_t pad0[0x1C8];
    Instances::fl::Namespace* XMLNamespace;
};

class Traits {
public:
    uint8_t pad0[0x80];
    VM* pVM;
};

namespace Instances {
namespace fl {

class XML {
public:
    uint8_t pad0[0x20];
    Traits* pTraits;
    uint8_t pad30[0x18];
    XML* Parent;

    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual Namespace* FindNamespaceByPrefix(const ASString& prefix, XML* lp) const;
};

// src: PC_PDB_2019 0x142186f50
Namespace* XML::FindNamespaceByPrefix(const ASString& prefix, XML* lp) const {
    if (Parent != lp) {
        return Parent->FindNamespaceByPrefix(prefix, lp);
    }

    if (strcmp(prefix.pNode->pData, "xml") == 0) {
        return pTraits->pVM->XMLNamespace;
    }

    return 0;
}

} // namespace fl
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_142186f50
