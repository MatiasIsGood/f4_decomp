// src/f4staging/f4blk_1420b0000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1420b2bb0
namespace f4m_1420b2bb0 {
// src: reasoned
struct PoolEntry_1420b2bb0 {
    char pad[0xa];
    unsigned short flags;
};

bool FUN_1420b2bb0(char* self)
{
    char* p = *(char**)(self + 0x48);
    if (p) {
        char* page = (char*)((unsigned long long)p & 0xfffffffffffff000ULL);
        long long idx = (p - page - 0x38) / 0x38;
        char* table = *(char**)(page + 0x20);
        PoolEntry_1420b2bb0** slots = (PoolEntry_1420b2bb0**)(table + 0x28);
        PoolEntry_1420b2bb0* e = slots[(unsigned)idx];
        if (((unsigned char)(e->flags >> 9)) & 1) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_1420b2bb0

// @f4 0x1420b2c10
namespace f4m_1420b2c10 {
namespace Scaleform
{
namespace Render
{

namespace ContextImpl
{

class EntryData
{
public:
    virtual ~EntryData();

protected:
    unsigned short Type;

public:
    unsigned short Flags;
};

}

class TreeNode
{
public:
    class NodeData;
};

class TreeNode::NodeData : public ContextImpl::EntryData
{
public:
    bool Is3D() const;
};

enum
{
    NF_3D = 0x0200
};

// src: PC_PDB_2019 0x1420b2c10
bool TreeNode::NodeData::Is3D() const
{
    return (Flags & NF_3D) != 0;
}

}
}
}   // namespace f4m_1420b2c10

// @f4 0x1420b2c20
namespace f4m_1420b2c20 {
struct ChunkHeader_1420b2c20;

struct ChunkTable_1420b2c20
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    struct Node_1420b2c20* slots[1];
};

struct ChunkHeader_1420b2c20
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    ChunkTable_1420b2c20* table;
};

struct Node_1420b2c20
{
    uint16_t unk00;
    uint16_t unk02;
    uint16_t unk04;
    uint16_t unk06;
    uint16_t unk08;
    uint16_t flags0a;
};

bool FUN_1420b2c20(Node_1420b2c20* node)
{
    uintptr_t address = (uintptr_t)node;
    ChunkHeader_1420b2c20* chunk = (ChunkHeader_1420b2c20*)(address & 0xfffffffffffff000);
    int64_t offset = (int64_t)(address - (uintptr_t)chunk - 0x38);
    int64_t index = offset / 56;
    Node_1420b2c20* entry = chunk->table->slots[(uint32_t)index];
    return ((entry->flags0a >> 9) & 1) != 0;
}
}   // namespace f4m_1420b2c20

// @f4 0x1420b2c70
namespace f4m_1420b2c70 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x20];
    Object2* m20; // +0x20
};

struct Object2
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};


bool FUN_1420b2c70(Object* apArg1)
{
    return (apArg1->m20->m20 == 2);
}
}   // namespace f4m_1420b2c70

// @f4 0x1420b2c80
namespace f4m_1420b2c80 {
namespace Scaleform
{
namespace GFx
{
namespace AS3
{

class Traits
{
public:
    bool IsAbcObject() const;
};

enum
{
    IsAbcObjectMask = 0x10
};

// src: PC_PDB_2019 0x1420b2c80
bool Traits::IsAbcObject() const
{
    return (*reinterpret_cast<const __int64*>(reinterpret_cast<const char*>(this) + 0x70) & IsAbcObjectMask) != 0;
}

}
}
}
}   // namespace f4m_1420b2c80

// @f4 0x1420b2c90
namespace f4m_1420b2c90 {
struct UnkObject_1420b2c90
{
    uint8_t unk00[0x88];
    uint16_t flags;                 
};

uint32_t FUN_1420b2c90(const UnkObject_1420b2c90* self)
{
    return (self->flags >> 3) & 1;
}
}   // namespace f4m_1420b2c90

// @f4 0x1420b2ca0
namespace f4m_1420b2ca0 {
struct Obj_1420b2ca0
{
    char pad[108];
    unsigned char f;
    unsigned char FUN_1420b2ca0();
};

unsigned char Obj_1420b2ca0::FUN_1420b2ca0()
{
    return f;
}
}   // namespace f4m_1420b2ca0

// @f4 0x1420b2cb0
namespace f4m_1420b2cb0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};


bool FUN_1420b2cb0(Object* apArg1)
{
    return (apArg1->m0 != 0);
}
}   // namespace f4m_1420b2cb0

// @f4 0x1420b2cc0
namespace f4m_1420b2cc0 {
struct UnkObject_1420b2cc0 {
    uint8_t unk00[0x94];
    uint8_t flags;                  
};

uint32_t FUN_1420b2cc0(const UnkObject_1420b2cc0* obj)
{
    return (obj->flags >> 1) & 1;
}
}   // namespace f4m_1420b2cc0

// @f4 0x1420b2cd0
namespace f4m_1420b2cd0 {
struct Object;

struct Object
{
    uint8_t pad0[0xb8];
    unsigned char mb8; // +0xb8
};


bool FUN_1420b2cd0(Object* apArg1)
{
    return ((apArg1->mb8 & 0xc) != 0);
}
}   // namespace f4m_1420b2cd0

// @f4 0x1420b2ce0
namespace f4m_1420b2ce0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
};


bool FUN_1420b2ce0(Object* apArg1)
{
    return (apArg1->m8 != 0);
}
}   // namespace f4m_1420b2ce0

// @f4 0x1420b2cf0
namespace f4m_1420b2cf0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
};


bool FUN_1420b2cf0(Object* apArg1)
{
    return (apArg1->m8 != 0);
}
}   // namespace f4m_1420b2cf0

// @f4 0x1420b2d00
namespace f4m_1420b2d00 {
namespace Scaleform
{
namespace GFx
{
namespace AS3
{

namespace Abc
{
enum MultinameKind
{
    MN_NS_Qualified = 0,
    MN_NS_Runtime = 1,
    MN_NS_Mask = 0x03,
    MN_NameLate = 0x04
};
}

class Multiname
{
public:
    bool IsAnyNamespace() const;

private:
    bool IsQName() const;

    Abc::MultinameKind Kind;
    void* Obj;
};

bool Multiname::IsQName() const
{
    const int bits = Kind & Abc::MN_NS_Mask;
    return bits == Abc::MN_NS_Qualified || bits == Abc::MN_NS_Runtime;
}

// src: PC_PDB_2019 0x1420b2d00
bool Multiname::IsAnyNamespace() const
{
    return IsQName() && Obj == 0;
}

}
}
}
}   // namespace f4m_1420b2d00

// @f4 0x1420b2d20
namespace f4m_1420b2d20 {
struct Object;

struct Object
{
    int m0; // +0x0
};


bool FUN_1420b2d20(Object* apArg1)
{
    return (apArg1->m0 == 0);
}
}   // namespace f4m_1420b2d20

// @f4 0x1420b2e50
namespace f4m_1420b2e50 {
// addr: 0x1420b2e50
// src: reasoned from instruction semantics and struct offsets

struct Node_1420b2e50
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t value;
};

struct Leaf_1420b2e50
{
    uint64_t pad[0x1d0 / 8];
    Node_1420b2e50* second;
    Node_1420b2e50* first;
};

struct Mid_1420b2e50
{
    uint64_t pad[0x28 / 8];
    Leaf_1420b2e50* leaf;
};

struct Inner_1420b2e50
{
    uint64_t pad[0x28 / 8];
    Mid_1420b2e50* mid;
};

struct Chain_1420b2e50
{
    uint64_t pad[0x20 / 8];
    Inner_1420b2e50* inner;
};

bool FUN_1420b2e50(Chain_1420b2e50* chain, uint64_t value)
{
    Leaf_1420b2e50* leaf = chain->inner->mid->leaf;
    if (value == leaf->first->value || value == leaf->second->value)
        return true;
    return false;
}
}   // namespace f4m_1420b2e50

// @f4 0x1420b2e90
namespace f4m_1420b2e90 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class Traits {
    char _pad0[112];
public:
    __int64 Flags;

    // src: PC_PDB_2019 0x1420b2e90
    bool IsArrayLike() const;
};

bool Traits::IsArrayLike() const {
    return (Flags & 1) != 0;
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1420b2e90

// @f4 0x1420b2ea0
namespace f4m_1420b2ea0 {
struct UnkObject_1420b2ea0 {
    uint32_t flags;  
};

uint32_t FUN_1420b2ea0(UnkObject_1420b2ea0* obj)
{
    return (obj->flags >> 10) & 1;
}
}   // namespace f4m_1420b2ea0

// @f4 0x1420b2eb0
namespace f4m_1420b2eb0 {
unsigned int FUN_1420b2eb0(const unsigned int* p) {
    return (unsigned int)(((unsigned long long)*p >> 1) & 1ULL);
}
}   // namespace f4m_1420b2eb0

// @f4 0x1420b2ec0
namespace f4m_1420b2ec0 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class SlotInfo;
class Value;

class PropRef
{
public:
    bool IsAsValue() const;
};

bool PropRef::IsAsValue() const
{
    // A tagged reference: bit 0 of the first word marks a direct Value.
    return (*(const unsigned int*)this & 1u) != 0;
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

// src: PC_PDB_2019 0x1420b2ec0
}   // namespace f4m_1420b2ec0

// @f4 0x1420b2ed0
namespace f4m_1420b2ed0 {
struct FlagsObject_1420b2ed0 {
    uint32_t flags;  
};

bool FUN_1420b2ed0(FlagsObject_1420b2ed0* obj)
{
    return (obj->flags >> 3) & 1;
}
}   // namespace f4m_1420b2ed0

// @f4 0x1420b2ee0
namespace f4m_1420b2ee0 {
struct Object;

struct Object
{
    uint8_t pad0[0xfc];
    int mfc; // +0xfc
};


int FUN_1420b2ee0(Object* apArg1)
{
    return apArg1->mfc & 1;
}
}   // namespace f4m_1420b2ee0

// @f4 0x1420b2fb0
namespace f4m_1420b2fb0 {
namespace Scaleform { namespace GFx { namespace AS3
{
    class Traits
    {
    public:
        virtual ~Traits();
    };

    namespace ClassTraits
    {
        class Traits : public AS3::Traits
        {
        public:
            AS3::Traits* GetInstanceTraits() const { return ITraits; }

            uint64_t unk08;
            uint64_t unk10;
            uint64_t unk18;
            uint64_t unk20;
            uint64_t unk28;
            uint64_t unk30;
            uint64_t unk38;
            uint64_t unk40;
            uint64_t unk48;
            uint64_t unk50;
            uint64_t unk58;
            uint64_t unk60;
            uint64_t unk68;
            uint64_t unk70;
            uint64_t unk78;
            uint64_t unk80;
            uint64_t unk88;
            uint64_t unk90;
            uint64_t unk98;
            uint64_t unkA0;
            uint64_t unkA8;
            uint64_t unkB0;
            uint64_t unkB8;
            uint64_t unkC0;
            AS3::Traits* ITraits;
        };
    }

    class Value
    {
    public:
        enum KindType
        {
            kUndefined = 0,
            kInstanceTraits = 8,
            kClassTraits = 9
        };

        KindType GetKind() const { return static_cast<KindType>(Flags & 0x1F); }
        Traits* GetTraits() const { return value.VTraits; }

        unsigned long Flags;
        void*         Bonus;
        struct VU
        {
            Traits* VTraits;
            void*   VS2;
        } value;
    };

    class VM
    {
    public:
        virtual ~VM();

        Traits& GetValueTraits(const Value& v) const;

            uint64_t unk008;
            uint64_t unk010;
            uint64_t unk018;
            uint64_t unk020;
            uint64_t unk028;
            uint64_t unk030;
            uint64_t unk038;
            uint64_t unk040;
            uint64_t unk048;
            uint64_t unk050;
            uint64_t unk058;
            uint64_t unk060;
            uint64_t unk068;
            uint64_t unk070;
            uint64_t unk078;
            uint64_t unk080;
            uint64_t unk088;
            uint64_t unk090;
            uint64_t unk098;
            uint64_t unk0A0;
            uint64_t unk0A8;
            uint64_t unk0B0;
            uint64_t unk0B8;
            uint64_t unk0C0;
            uint64_t unk0C8;
            uint64_t unk0D0;
            uint64_t unk0D8;
            uint64_t unk0E0;
            uint64_t unk0E8;
            uint64_t unk0F0;
            uint64_t unk0F8;
            uint64_t unk100;
            uint64_t unk108;
            uint64_t unk110;
            uint64_t unk118;
            uint64_t unk120;
            uint64_t unk128;
            uint64_t unk130;
            uint64_t unk138;
            uint64_t unk140;
            uint64_t unk148;
            uint64_t unk150;
            uint64_t unk158;
            uint64_t unk160;
            uint64_t unk168;
            uint64_t unk170;
            uint64_t unk178;
            uint64_t unk180;
            uint64_t unk188;
            uint64_t unk190;
            uint64_t unk198;
            uint64_t unk1A0;
            uint64_t unk1A8;
            uint64_t unk1B0;
            uint64_t unk1B8;
            uint64_t unk1C0;
            uint64_t unk1C8;
            ClassTraits::Traits* TraitsClassClass;
            ClassTraits::Traits* TraitsObject;
            uint64_t unk1E0;
            uint64_t unk1E8;
            ClassTraits::Traits* TraitsBoolean;
            uint64_t unk1F8;
            uint64_t unk200;
            uint64_t unk208;
            uint64_t unk210;
            uint64_t unk218;
            uint64_t unk220;
            uint64_t unk228;
            uint64_t unk230;
            uint64_t unk238;
            uint64_t unk240;
            uint64_t unk248;
            uint64_t unk250;
            uint64_t unk258;
            uint64_t unk260;
            uint64_t unk268;
            Traits* TraitsVoid;
    };

    class VMAbcFile
    {
    public:
        virtual ~VMAbcFile();

        uint64_t unk08;
        uint64_t unk10;
        uint64_t unk18;
        uint64_t unk20;
        VM&      VMRef;
    };

    class CallFrame
    {
    public:
        VM& GetVM() const { return pFile->VMRef; }

        uint64_t   unk00;
        uint64_t   unk08;
        uint64_t   unk10;
        uint64_t   unk18;
        uint64_t   unk20;
        VMAbcFile* pFile;
    };

    class Tracer
    {
    public:
        VM& GetVM() const { return CF.GetVM(); }

        const Traits* GetValueTraits(const Value& v) const
        {
            switch (v.GetKind())
            {
            case Value::kUndefined:
                return GetVM().TraitsVoid;
            case Value::kInstanceTraits:
                return v.GetTraits();
            case Value::kClassTraits:
                return v.GetTraits();
            default:
                break;
            }
            return &GetVM().GetValueTraits(v);
        }

        bool IsBooleanType(const Value& v) const;

        uint64_t         unk00;
        uint64_t         unk08;
        bool             Done;
        void*            Heap;
        const CallFrame& CF;
    };

    // A class object is checked as an Object.
    // src: PC_PDB_2019 0x1420b2fb0
    bool Tracer::IsBooleanType(const Value& v) const
    {
        const Traits* tr = GetValueTraits(v);
        if (tr && tr == GetVM().TraitsClassClass)
            tr = GetVM().TraitsObject;
        return tr == GetVM().TraitsBoolean->GetInstanceTraits();
    }
} } }
}   // namespace f4m_1420b2fb0
