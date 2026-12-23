// src/f4staging/f4blk_1420b0000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include <float.h>

// @f4 0x1420b5010
namespace f4m_1420b5010 {
typedef uint64_t code_t(...);




uint8_t FUN_1420b5010(int64_t a1,int64_t a2)
{
  uint8_t u1;
  uint8_t field = *(uint8_t *)(a2 + 0x70);
  uint8_t shifted = (uint8_t)(field >> 5);
  uint8_t inverted = (uint8_t)~shifted;
  
  if ((inverted & 1) != 0) {
    u1 = 0;
    if (((a2 == *(int64_t *)(*(int64_t *)(a1 + 0x1f0) + 200)) || (a2 == *(int64_t *)(*(int64_t *)(a1 + 0x210) + 200))) || ((a2 == *(int64_t *)(*(int64_t *)(a1 + 0x200) + 200) || ((a2 == *(int64_t *)(*(int64_t *)(a1 + 0x208) + 200) || (a2 == *(int64_t *)(*(int64_t *)(a1 + 0x1f8) + 200))))))) {
      u1 = 1;
    }
    return u1;
  }
  u1 = 0;
  if ((((a2 == *(int64_t *)(a1 + 0x1f0)) || (a2 == *(int64_t *)(a1 + 0x210))) || (a2 == *(int64_t *)(a1 + 0x200))) || ((a2 == *(int64_t *)(a1 + 0x208) || (a2 == *(int64_t *)(a1 + 0x1f8))))) {
    u1 = 1;
  }
  return u1;
}
}   // namespace f4m_1420b5010

// @f4 0x1420b50b0
namespace f4m_1420b50b0 {
struct Object_1420b50b0
{
    uint8_t unk000[0x1f0];   
    void* field1f0;          
    void* field1f8;          
    void* field200;          
    void* field208;          
    void* field210;          
};

bool FUN_1420b50b0(Object_1420b50b0* object, void* value)
{
    return value == object->field1f0
        || value == object->field210
        || value == object->field200
        || value == object->field208
        || value == object->field1f8;
}
}   // namespace f4m_1420b50b0

// @f4 0x1420b50f0
namespace f4m_1420b50f0 {
uint8_t FUN_1420b50f0(int64_t argument1, uint64_t argument2)
{
  bool result = false;

  if (argument2 == *(uint64_t *)(*(int64_t *)(argument1 + 0x1f0) + 0xc8)) {
    result = true;
  } else if (argument2 == *(uint64_t *)(*(int64_t *)(argument1 + 0x210) + 0xc8)) {
    result = true;
  } else if (argument2 == *(uint64_t *)(*(int64_t *)(argument1 + 0x200) + 0xc8) ||
             argument2 == *(uint64_t *)(*(int64_t *)(argument1 + 0x208) + 0xc8) ||
             argument2 == *(uint64_t *)(*(int64_t *)(argument1 + 0x1f8) + 0xc8)) {
    result = true;
  }

  return result;
}
}   // namespace f4m_1420b50f0

// @f4 0x1420b5150
namespace f4m_1420b5150 {
struct Object;

struct Object
{
    int m0; // +0x0
};


bool FUN_1420b5150(Object* apArg1)
{
    return ((apArg1->m0 & 0xfffffffb) == 0);
}
}   // namespace f4m_1420b5150

// @f4 0x1420b5160
namespace f4m_1420b5160 {
// src: PC_PDB_2019 0x1420b5160

namespace Scaleform
{
namespace GFx
{
namespace AS3
{

class Multiname
{
public:
    bool IsQName() const;

private:
    unsigned int Kind;          // +0x00
    char m_kUnused04[0x2C];     // +0x04
};

bool Multiname::IsQName() const
{
    const int iKind = (int)(Kind & 3);

    return iKind == 0 || iKind == 1;
}

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform
}   // namespace f4m_1420b5160

// @f4 0x1420b5170
namespace f4m_1420b5170 {
// src: PC_PDB_2019 0x1420b5170
// Scaleform::GFx::AS3::Abc::Multiname::IsQName

namespace Scaleform { namespace GFx { namespace AS3 { namespace Abc {

enum MultinameKind
{
    MN_Invalid = 0
};

class Multiname
{
public:
    bool IsQName() const;

private:
    long Ind;                   // 0x00
    long NextIndex;             // 0x04
    long NameIndex;             // 0x08
    MultinameKind Kind;         // 0x0C
};

} } } } // namespace Scaleform::GFx::AS3::Abc

bool Scaleform::GFx::AS3::Abc::Multiname::IsQName() const
{
    const int bits = static_cast<int>(Kind) & 0x3;
    return bits == 0 || bits == 1;
}
}   // namespace f4m_1420b5170

// @f4 0x1420b5180
namespace f4m_1420b5180 {
// bool Scaleform::GFx::AS3::IsQNameObject(Scaleform::GFx::AS3::Value const& v)
// src: PC_PDB_2019 0x1420b5180
namespace Scaleform { namespace GFx { namespace AS3 {

enum BuiltinTraitsType { Traits_QName = 12 };

class Traits
{
public:
    char pad[0x70];
    unsigned char Flags;
    char pad2[0x78 - 0x71];
    BuiltinTraitsType TraitsType;

    bool IsClassTraits() const { return (Flags >> 5) & 1; }
    bool IsInstanceTraits() const { return (unsigned char)~(Flags >> 5) & 1; }
    BuiltinTraitsType GetTraitsType() const { return TraitsType; }
};

class Object
{
public:
    char pad[0x28];
    Traits* pTraits;
    const Traits& GetTraits() const { return *pTraits; }
};

class Value
{
public:
    unsigned int Flags;
    void* Bonus;
    Object* VObj;
    void* pad;

    unsigned int GetKind() const { return Flags & 0x1F; }
    bool IsObjectKind() const { int k = (int)GetKind(); return k >= 12 && k <= 15; }
    Object* GetObject() const { return VObj; }
};

// src: PC_PDB_2019 0x1420b5180
bool IsQNameObject(const Value& v)
{
    bool result = false;
    if (v.IsObjectKind() && v.GetObject())
    {
        const Traits& tr = v.GetObject()->GetTraits();
        if (tr.GetTraitsType() == Traits_QName && tr.IsInstanceTraits())
            result = true;
    }
    return result;
}

}}}
}   // namespace f4m_1420b5180

// @f4 0x1420b51c0
namespace f4m_1420b51c0 {
bool FUN_1420b51c0(const void *a1)
{
    return (*(const unsigned char *)a1 & 3) != 0;
}
}   // namespace f4m_1420b51c0

// @f4 0x1420b51d0
namespace f4m_1420b51d0 {
struct Object;

struct Object
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};


bool FUN_1420b51d0(Object* apArg1)
{
    return ((apArg1->m20 & 0x3fffff) == 0);
}
}   // namespace f4m_1420b51d0

// @f4 0x1420b51e0
namespace f4m_1420b51e0 {
// src: PC_PDB_2019 0x1420b51e0

namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            // An AS3 value; the low bits of its flags word hold the kind.
            class Value
            {
            public:
                bool IsRefCounted() const;

                unsigned long Flags;
            };

            // src: PC_PDB_2019 0x1420b51e0
            bool Value::IsRefCounted() const
            {
                return static_cast<int>(Flags & 0x1f) > 9;
            }
        }
    }
}
}   // namespace f4m_1420b51e0

// @f4 0x1420b51f0
namespace f4m_1420b51f0 {
// src: PC_PDB_2019 0x1420b51f0
bool FUN_1420b51f0(int k)
{
    return k > 9;
}
}   // namespace f4m_1420b51f0

// @f4 0x1420b5200
namespace f4m_1420b5200 {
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
    bool IsRunTime() const;

private:
    bool IsNameLate() const;

    Abc::MultinameKind Kind;
    void* Obj;
};

bool Multiname::IsNameLate() const
{
    return (Kind & Abc::MN_NameLate) != 0;
}

// src: PC_PDB_2019 0x1420b5200
bool Multiname::IsRunTime() const
{
    return (Kind & Abc::MN_NS_Mask) == Abc::MN_NS_Runtime || IsNameLate();
}

}
}
}
}   // namespace f4m_1420b5200

// @f4 0x1420b5220
namespace f4m_1420b5220 {
struct Object;

struct Object
{
    uint8_t pad0[0xc];
    int mc; // +0xc
};


bool FUN_1420b5220(Object* apArg1)
{
    return ((apArg1->mc & 3) == 1);
}
}   // namespace f4m_1420b5220

// @f4 0x1420b5230
namespace f4m_1420b5230 {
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
            ClassTraits::Traits* TraitsInt;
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

        bool IsSIntType(const Value& v) const;

        uint64_t         unk00;
        uint64_t         unk08;
        bool             Done;
        void*            Heap;
        const CallFrame& CF;
    };

    // A class object is checked as an Object.
    // src: PC_PDB_2019 0x1420b5230
    bool Tracer::IsSIntType(const Value& v) const
    {
        const Traits* tr = GetValueTraits(v);
        if (tr && tr == GetVM().TraitsClassClass)
            tr = GetVM().TraitsObject;
        return tr == GetVM().TraitsInt->GetInstanceTraits();
    }
} } }
}   // namespace f4m_1420b5230

// @f4 0x1420b52e0
namespace f4m_1420b52e0 {
extern int DAT_146577d68;
extern uint64_t DAT_146577d58;
extern uint64_t DAT_146577d60;
int FUN_142936c92(const char*, const char*, uint64_t);

struct Namespace
{
    char* name;
    uint8_t pad8[0x18];
    uint32_t length;
};

struct Object
{
    uint8_t pad0[0x38];
    Namespace* ns;
};

bool FUN_1420b52e0(const Object* ns)
{
    int flags = DAT_146577d68;
    uint64_t scaleformGfxLength;
    const char* scaleformGfxName;

    if ((flags & 1) == 0)
    {
        scaleformGfxName = "scaleform.gfx";
        flags |= 1;
        DAT_146577d58 = (uint64_t)scaleformGfxName;
        DAT_146577d68 = flags;
        scaleformGfxLength = 13;
        DAT_146577d60 = scaleformGfxLength;
    }
    else
    {
        scaleformGfxLength = DAT_146577d60;
        scaleformGfxName = (const char*)DAT_146577d58;
    }

    const Namespace* value = ns->ns;
    uint64_t nameLength = (uint64_t)value->length;
    if (nameLength >= scaleformGfxLength && FUN_142936c92(value->name, scaleformGfxName, scaleformGfxLength) == 0)
        return true;
    return false;
}
}   // namespace f4m_1420b52e0

// @f4 0x1420b53d0
namespace f4m_1420b53d0 {
namespace Scaleform
{
namespace GFx
{
class MovieImpl
{
public:
    bool IsShutdowning() const;

    unsigned char m_pad_0000[0x88];            // +0x0000
    void* pRenderRoot;                         // +0x0088
    unsigned char m_pad_0090[0x2F84 - 0x90];   // +0x0090
    unsigned int Flags2;                       // +0x2F84
};

// src: PC_PDB_2019 0x1420b53d0
bool MovieImpl::IsShutdowning() const
{
    const bool bFlagged = ((Flags2 >> 2) & 1) != 0;
    return !pRenderRoot || bFlagged;
}
}
}
}   // namespace f4m_1420b53d0

// @f4 0x1420b53f0
namespace f4m_1420b53f0 {
namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            namespace Abc
            {
                class TraitInfo
                {
                public:
                    enum Type
                    {
                        tSlot = 0,
                        tMethod = 1,
                        tGetter = 2,
                        tSetter = 3,
                        tClass = 4,
                        tFunction = 5,
                        tConst = 6
                    };

                    Type GetType() const { return static_cast<Type>(kind & 0x0F); }
                    bool IsSlotOrConst() const;

                    unsigned char kind;
                    long name_ind;
                    long SlotId;
                    long Ind;
                };

                // src: PC_PDB_2019 0x1420b53f0
                bool TraitInfo::IsSlotOrConst() const
                {
                    switch (GetType())
                    {
                    case tSlot:
                    case tConst:
                        return true;
                    default:
                        return false;
                    }
                }
            }
        }
    }
}
}   // namespace f4m_1420b53f0

// @f4 0x1420b5410
namespace f4m_1420b5410 {
// src: PC_PDB_2019 0x1420b5410

namespace Scaleform
{
    namespace GFx
    {
        // A display object; its flag word sits at 0x6a.
        class DisplayObjectBase
        {
        public:
            bool IsSprite() const;

        private:
            uint8_t m_reserved[0x6a];
            unsigned short Flags;
        };

        // src: PC_PDB_2019 0x1420b5410
        bool DisplayObjectBase::IsSprite() const
        {
            return ((Flags >> 10) & 1) != 0;
        }
    }
}
}   // namespace f4m_1420b5410

// @f4 0x1420b5420
namespace f4m_1420b5420 {
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool FUN_1420b5420()
{
    return false;
}
}   // namespace f4m_1420b5420

// @f4 0x1420b5430
namespace f4m_1420b5430 {
// Constant affirmative answer for the interior-cell world location query.
bool FUN_1420b5430()
{
    return true;
}
}   // namespace f4m_1420b5430

// @f4 0x1420b5440
namespace f4m_1420b5440 {
namespace Scaleform
{
namespace GFx
{
namespace AS3
{

struct DisplayObject
{
    unsigned char beforeParent[0x38];
    DisplayObject* pParent;                 // 0x38
    unsigned char beforeFlags[0x2a];
    unsigned short flags;                   // 0x6a
    unsigned char blendMode;                // 0x6c
    unsigned char avmObjOffset;             // 0x6d

    bool IsInteractiveObject() const
    {
        return (unsigned char)(flags >> 7) & 1;
    }
};

struct AvmObjBase
{
    virtual void unk00();
    virtual void* getAS3Obj();              // slot 1
};

struct AvmInteractiveObj
{
    virtual void vf00(); virtual void vf01(); virtual void vf02(); virtual void vf03();
    virtual void vf04(); virtual void vf05(); virtual void vf06(); virtual void vf07();
    virtual void vf08(); virtual void vf09(); virtual void vf0a(); virtual void vf0b();
    virtual void vf0c(); virtual void vf0d(); virtual void vf0e(); virtual void vf0f();
    virtual void vf10(); virtual void vf11(); virtual void vf12(); virtual void vf13();
    virtual void vf14(); virtual void vf15(); virtual bool IsStage();

    unsigned char pad00[0x10];
    DisplayObject* pDispObj;                // 0x18
    unsigned char pad18[0x18];

    AvmInteractiveObj* GetAvmParent() const;
};

static inline AvmInteractiveObj* ToAvmInteractiveObj(DisplayObject* obj)
{
    if (!obj)
        return nullptr;
    AvmObjBase* base = (AvmObjBase*)((unsigned char*)obj + (uintptr_t)obj->avmObjOffset * 4);
    void* as3 = base->getAS3Obj();
    return as3 ? (AvmInteractiveObj*)((unsigned char*)as3 - sizeof(AvmInteractiveObj)) : nullptr;
}

inline AvmInteractiveObj* AvmInteractiveObj::GetAvmParent() const
{
    return ToAvmInteractiveObj(pDispObj->pParent);
}

struct AvmDisplayObj
{
    unsigned char pad00[0x18];
    DisplayObject* pDispObj;                // 0x18
    unsigned char pad18[0x20];

    AvmInteractiveObj* GetAvmParent() const;
    bool IsStageAccessible() const;
};

inline AvmInteractiveObj* AvmDisplayObj::GetAvmParent() const
{
    return ToAvmInteractiveObj(pDispObj->pParent);
}

// src: PC_PDB_2019 0x1420b5440
bool AvmDisplayObj::IsStageAccessible() const
{
    if (pDispObj->IsInteractiveObject() && ToAvmInteractiveObj(pDispObj)->IsStage())
        return true;

    AvmInteractiveObj* p = GetAvmParent();
    for (; p && p->GetAvmParent(); p = p->GetAvmParent())
        ;
    if (p)
        return p->IsStage();
    return false;
}

}
}
}
}   // namespace f4m_1420b5440

// @f4 0x1420b5540
namespace f4m_1420b5540 {
// bool Scaleform::GFx::AS3::TypeInfo::IsString() const
// src: PC_PDB_2019 0x1420b5540
namespace Scaleform { namespace GFx { namespace AS3 {

struct TypeInfo
{
    void* pad[2];
    const char* Name;
    const char* PkgName;
    void* pad2[2];
    bool IsString() const;
};

// src: PC_PDB_2019 0x1420b5540
bool TypeInfo::IsString() const
{
    if (PkgName && *PkgName)
        return false;
    const char* s = "String";
    unsigned __int64 i = 0;
    do
    {
        char c = Name[i++];
        if (c != s[i - 1])
            return false;
    } while (i != 7);
    return true;
}

}}}
}   // namespace f4m_1420b5540

// @f4 0x1420b5580
namespace f4m_1420b5580 {
struct Object;

struct Object
{
    int m0; // +0x0
};


bool FUN_1420b5580(Object* apArg1)
{
    return ((apArg1->m0 & 0x1f) == 0xa);
}
}   // namespace f4m_1420b5580

// @f4 0x1420b5590
namespace f4m_1420b5590 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

struct Value {
    enum KindType {
        KindType_String = 10
    };

    static bool IsString(KindType k);
};

// src: PC_PDB_2019 0x1420b5590
bool Value::IsString(KindType k) {
    return k == KindType_String;
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1420b5590

// @f4 0x1420b55a0
namespace f4m_1420b55a0 {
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
            ClassTraits::Traits* TraitsString;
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

        bool IsStringType(const Value& v) const;

        uint64_t         unk00;
        uint64_t         unk08;
        bool             Done;
        void*            Heap;
        const CallFrame& CF;
    };

    // A class object is checked as an Object.
    // src: PC_PDB_2019 0x1420b55a0
    bool Tracer::IsStringType(const Value& v) const
    {
        const Traits* tr = GetValueTraits(v);
        if (tr && tr == GetVM().TraitsClassClass)
            tr = GetVM().TraitsObject;
        return tr == GetVM().TraitsString->GetInstanceTraits();
    }
} } }
}   // namespace f4m_1420b55a0

// @f4 0x1420b56b0
namespace f4m_1420b56b0 {
struct Obj_1420b56b0 {
    virtual bool v0(); virtual bool v1(); virtual bool v2(); virtual bool v3(); virtual bool v4();
    virtual bool v5(); virtual bool v6(); virtual bool v7(); virtual bool v8(); virtual bool v9();
    virtual bool v10(); virtual bool v11(); virtual bool v12(); virtual bool v13(); virtual bool v14();
    virtual bool v15(); virtual bool v16(); virtual bool v17(); virtual bool v18(); virtual bool v19();
    virtual bool v20(); virtual bool v21(); virtual bool v22(); virtual bool v23(); virtual bool v24();
    virtual bool v25(); virtual bool v26(); virtual bool v27(); virtual bool v28(); virtual bool v29();
    virtual bool v30(); virtual bool v31(); virtual bool v32(); virtual bool v33(); virtual bool v34();
    virtual bool v35(); virtual bool v36(); virtual bool v37(); virtual bool v38(); virtual bool v39();
    virtual bool v40(); virtual bool v41(); virtual bool v42(); virtual bool v43(); virtual bool v44();
    virtual bool v45(); virtual bool v46(); virtual bool v47(); virtual bool v48(); virtual bool v49();
    virtual bool v50(); virtual bool v51(); virtual bool v52(); virtual bool v53(); virtual bool v54();
    virtual bool v55(); virtual bool v56(); virtual bool v57(); virtual bool v58();
    virtual bool IsTabable();   // slot 59 (+0x1d8)  src: reasoned
    char pad[0xb8 - 8];
    uint32_t flags;
    int16_t tabIndex;
};

struct AvmBase_1420b56b0 { char pad[0x20]; };

// src: PC_PDB_2019 0x1420b56b0
bool FUN_1420b56b0(char* self) {
    Obj_1420b56b0* o = *(Obj_1420b56b0**)(self - 0x20);
    bool tabable = o->IsTabable();
    if (!tabable) {
        return tabable;
    }
    o = *(Obj_1420b56b0**)(self - 0x20);
    uint32_t f = o->flags & 0x60;
    bool r;
    if (f) {
        r = (f == 0x60);
    } else {
        r = o->tabIndex > 0;
    }
    return r;
}
}   // namespace f4m_1420b56b0

// @f4 0x1420b56fc
namespace f4m_1420b56fc {
// src: Reasoned from the secondary base adjustment for AvmButton::IsTabable.
namespace Scaleform {
namespace GFx {
namespace AS3 {
class ButtonBase
{
public:
    virtual bool IsTabable() const;
    class Button* pButton;
};

class TabTarget
{
public:
    virtual bool IsTabable() const;
};

class AvmButton : public ButtonBase, public TabTarget
{
public:
    virtual bool IsTabable() const;
};
}
}
}

// src: PC_PDB_2019 0x1420b56fc
// The secondary TabTarget interface forwards to AvmButton::IsTabable.
Scaleform::GFx::AS3::AvmButton button;
}   // namespace f4m_1420b56fc

// @f4 0x1420b5710
namespace f4m_1420b5710 {
struct Obj_1420b5710 {
    virtual bool v0(); virtual bool v1(); virtual bool v2(); virtual bool v3(); virtual bool v4();
    virtual bool v5(); virtual bool v6(); virtual bool v7(); virtual bool v8(); virtual bool v9();
    virtual bool v10(); virtual bool v11(); virtual bool v12(); virtual bool v13(); virtual bool v14();
    virtual bool v15(); virtual bool v16(); virtual bool v17(); virtual bool v18(); virtual bool v19();
    virtual bool v20(); virtual bool v21(); virtual bool v22(); virtual bool v23(); virtual bool v24();
    virtual bool v25(); virtual bool v26(); virtual bool v27(); virtual bool v28(); virtual bool v29();
    virtual bool v30(); virtual bool v31(); virtual bool v32(); virtual bool v33(); virtual bool v34();
    virtual bool v35(); virtual bool v36(); virtual bool v37(); virtual bool v38(); virtual bool v39();
    virtual bool v40(); virtual bool v41(); virtual bool v42(); virtual bool v43(); virtual bool v44();
    virtual bool v45(); virtual bool v46(); virtual bool v47(); virtual bool v48(); virtual bool v49();
    virtual bool v50(); virtual bool v51(); virtual bool v52(); virtual bool v53(); virtual bool v54();
    virtual bool v55(); virtual bool v56(); virtual bool v57(); virtual bool v58();
    virtual bool IsTabable();   // slot 59 (+0x1d8)  src: reasoned
    char pad[0xb8 - 8];
    uint32_t flags;
    int16_t tabIndex;
};

struct AvmBase_1420b5710 { char pad[0x20]; };

// src: PC_PDB_2019 0x1420b5710
bool FUN_1420b5710(char* self) {
    Obj_1420b5710* o = *(Obj_1420b5710**)(self - 0x20);
    bool tabable = o->IsTabable();
    if (!tabable) {
        return tabable;
    }
    o = *(Obj_1420b5710**)(self - 0x20);
    uint32_t f = o->flags & 0x60;
    bool r;
    if (f) {
        r = (f == 0x60);
    } else {
        r = o->tabIndex > 0;
    }
    return r;
}
}   // namespace f4m_1420b5710

// @f4 0x1420b575c
namespace f4m_1420b575c {
namespace Scaleform {
namespace GFx {
namespace AS3 {

// src: reasoned from the two IsTabable interfaces and the display object back pointer
class DisplayObject;
class AvmDisplayObjBase
{
public:
    virtual bool IsTabable() const;
    DisplayObject* pDispObj;
};

class AvmInteractiveObjBase
{
public:
    virtual bool IsTabable() const;
};

// src: PC_PDB_2019 0x1420b575c (IsTabable adjustment thunk)
class AvmDisplayObjContainer : public AvmDisplayObjBase, public AvmInteractiveObjBase
{
public:
    template <class T> explicit AvmDisplayObjContainer(T* displayObject)
    {
        pDispObj = displayObject;
    }

    virtual bool IsTabable() const;
};

template AvmDisplayObjContainer::AvmDisplayObjContainer(DisplayObject*);

}
}
}
}   // namespace f4m_1420b575c

// @f4 0x1420b5770
namespace f4m_1420b5770 {
struct Object;
struct Object2;

struct Object
{
    Object2* __restrict m0;
    bool FUN_1420b5770();
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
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
    virtual void vf20();
    virtual void vf19();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual uint8_t vf59();
    char pad8[176];
    int mb8;
    int16_t mbc; // +0xbc
};

bool Object::FUN_1420b5770()
{
    if (0 == ((((Object*)((bool*)this - 0x20))->m0)->vf59()))
    {
        return false;
    }
    if ((0x60 & ((((Object*)((uint8_t*)this - 0x20))->m0)->mb8)) != 0)
    {
        auto t1 = (uint8_t*)this;
        return 0x60 == (((((Object*)(((t1)) - 0x20))->m0)->mb8) & 0x60);
    }
    auto t2 = (char*)this;
    if (((Object*)(t2 - 0x20))->m0->mbc <= 0)
    {
        return false;
    }
    return true;
}
}   // namespace f4m_1420b5770

// @f4 0x1420b57c0
namespace f4m_1420b57c0 {
namespace Scaleform {
template<class T> class Ptr;
namespace Render {
class TreeNode;
namespace ContextImpl { class Context; }
template<class T> class Matrix2x4;
template<class T> class Matrix3x4;
template<class T> class Matrix4x4;
template<class T> class Rect;
template<class T> class Point;
enum BlendMode : int;
class FilterSet;
}
namespace GFx {
class DisplayObjectBase {
public:
    virtual ~DisplayObjectBase();
    virtual Ptr<Render::TreeNode> CreateRenderNode(Render::ContextImpl::Context&) const;
    virtual const Render::Matrix2x4<float>& GetMatrix() const;
    virtual void SetMatrix(const Render::Matrix2x4<float>&);
    virtual const Render::Matrix3x4<float>& GetMatrix3D() const;
    virtual void SetMatrix3D(const Render::Matrix3x4<float>&);
    virtual bool GetProjectionMatrix3D(Render::Matrix4x4<float>*, bool) const;
    virtual void SetProjectionMatrix3D(const Render::Matrix4x4<float>&);
    virtual void ClearProjectionMatrix3D();
    virtual bool GetViewMatrix3D(Render::Matrix3x4<float>*, bool) const;
    virtual void SetViewMatrix3D(const Render::Matrix3x4<float>&);
    virtual void ClearViewMatrix3D();
    virtual void UpdateViewAndPerspective();
    virtual void UpdateTransform3D();
    virtual bool Has3D();
    virtual Render::BlendMode GetBlendMode() const;
    virtual void SetBlendMode(Render::BlendMode);
    virtual float GetRatio() const;
    virtual void SetRatio(float);
    virtual void SetScale9Grid(const Render::Rect<float>&);
    virtual void PropagateScale9GridExists();
    virtual void SetX(double);
    virtual double GetX() const;
    virtual void SetY(double);
    virtual double GetY() const;
    virtual void SetZ(double);
    virtual double GetZ() const;
    virtual void SetXScale(double);
    virtual double GetXScale() const;
    virtual void SetYScale(double);
    virtual double GetYScale() const;
    virtual void SetZScale(double);
    virtual double GetZScale() const;
    virtual void SetRotation(double);
    virtual double GetRotation() const;
    virtual void SetXRotation(double);
    virtual double GetXRotation() const;
    virtual void SetYRotation(double);
    virtual double GetYRotation() const;
    virtual void SetFOV(double);
    virtual double GetFOV() const;
    virtual void SetFocalLength(double);
    virtual double GetFocalLength() const;
    virtual void SetProjectionCenter(Render::Point<float>);
    virtual Render::Point<float> GetProjectionCenter() const;
    virtual void SetWidth(double);
    virtual double GetWidth() const;
    virtual void SetHeight(double);
    virtual double GetHeight() const;
    virtual double GetMouseX() const;
    virtual double GetMouseY() const;
    virtual bool GetAcceptAnimMoves() const;
    virtual bool GetContinueAnimationFlag() const;
    virtual void SetAcceptAnimMoves(bool);
    virtual bool GetCacheAsBitmap() const;
    virtual void SetCacheAsBitmap(bool);
    virtual void SetFilters(const Render::FilterSet*);
    virtual const Render::FilterSet* GetFilters() const;
    virtual void SetVisible(bool);
    virtual bool GetVisible() const;
};
class InteractiveObject;
class DisplayObject : public DisplayObjectBase {
public:
    const InteractiveObject* GetParent() const {
        return *reinterpret_cast<InteractiveObject* const*>(reinterpret_cast<const char*>(this) + 0x38);
    }
};
class InteractiveObject : public DisplayObject {
public:
    unsigned TabEnabledBits() const {
        return *reinterpret_cast<const unsigned*>(reinterpret_cast<const char*>(this) + 0xb8) & 0x60;
    }
    bool IsTabEnabledFlagTrue() const { return TabEnabledBits() == 0x60; }
    bool HasTabDisabledChildren() const {
        return (*reinterpret_cast<const unsigned*>(reinterpret_cast<const char*>(this) + 0xb8) >> 15) & 1;
    }
    short TabIndex() const {
        return *reinterpret_cast<const short*>(reinterpret_cast<const char*>(this) + 0xbc);
    }
};
class AvmDisplayObjBase {
public:
    virtual ~AvmDisplayObjBase();
};
class AvmInteractiveObjBase {
public:
    virtual ~AvmInteractiveObjBase();
    virtual bool IsTabable() const;
};
namespace AS3 {
class VMAppDomain;
namespace Instances { namespace fl_display { class DisplayObject; }}
template<class T> class SPtr {
public:
    T* pointer;
};
class AvmDisplayObj : public AvmDisplayObjBase {
protected:
    typedef Instances::fl_display::DisplayObject ASObject;
    SPtr<ASObject> collectible;
    ASObject* raw;
    GFx::DisplayObject* displayObject;
    char* className;
    VMAppDomain* appDomain;
    unsigned char flags;
};
class AvmInteractiveObj : public AvmDisplayObj, public AvmInteractiveObjBase {
public:
    virtual bool IsTabable() const;
};

class AvmSprite : public AvmInteractiveObj {
    bool ButtonMode() const { return (*reinterpret_cast<const unsigned char*>(reinterpret_cast<const char*>(this) + 0x68) & 1) != 0; }
public:
    virtual bool IsTabable() const;
};

// src: PC_PDB_2019 0x1420b57c0
bool AvmSprite::IsTabable() const
{
    if (!displayObject->GetVisible())
        return false;
    const GFx::InteractiveObject* object = static_cast<const GFx::InteractiveObject*>(displayObject);
    if (object->TabEnabledBits()) {
        if (!object->IsTabEnabledFlagTrue())
            return false;
        for (const GFx::InteractiveObject* parent = object->GetParent(); parent; parent = parent->GetParent()) {
            if (parent->HasTabDisabledChildren())
                return false;
        }
        return true;
    }
    if (object->TabIndex() > 0)
        return true;
    return ButtonMode();
}
}}}
}   // namespace f4m_1420b57c0

// @f4 0x1420b5838
namespace f4m_1420b5838 {
namespace Scaleform {

namespace GFx {
namespace AS3 {

struct AvmSpritePrimaryBase_1420b5838 {
    virtual ~AvmSpritePrimaryBase_1420b5838();
    virtual bool IsTabable() const;
    char pad[0x8];
};

struct AvmSpriteSecondaryBase_1420b5838 {
    virtual bool IsTabable() const;
};

class AvmSprite : public AvmSpritePrimaryBase_1420b5838, public AvmSpriteSecondaryBase_1420b5838 {
public:
    // src: RTTI 0x1420b5838
    virtual bool IsTabable() const;
};

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

template <class T>
void InstantiateVtable_1420b5838() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_1420b5838<Scaleform::GFx::AS3::AvmSprite>();
}   // namespace f4m_1420b5838

// @f4 0x1420b5850
namespace f4m_1420b5850 {
struct Parent_1420b5850;

struct Prefix_1420b5850 {
    Parent_1420b5850* parent;    
    uint64_t unk08;              
    uint64_t unk10;              
    uint64_t unk18;              
};

struct Parent_1420b5850 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual void unkb8();
    virtual void unkc0();
    virtual void unkc8();
    virtual void unkd0();
    virtual void unkd8();
    virtual void unke0();
    virtual void unke8();
    virtual void unkf0();
    virtual void unkf8();
    virtual void unk100();
    virtual void unk108();
    virtual void unk110();
    virtual void unk118();
    virtual void unk120();
    virtual void unk128();
    virtual void unk130();
    virtual void unk138();
    virtual void unk140();
    virtual void unk148();
    virtual void unk150();
    virtual void unk158();
    virtual void unk160();
    virtual void unk168();
    virtual void unk170();
    virtual void unk178();
    virtual void unk180();
    virtual void unk188();
    virtual void unk190();
    virtual void unk198();
    virtual void unk1a0();
    virtual void unk1a8();
    virtual void unk1b0();
    virtual void unk1b8();
    virtual void unk1c0();
    virtual void unk1c8();
    virtual void unk1d0();
    virtual bool unk1d8();

    uint64_t pad08;              
    uint64_t pad10;              
    uint64_t pad18;              
    uint64_t pad20;              
    uint64_t pad28;              
    uint64_t pad30;              
    uint64_t pad38;              
    uint64_t pad40;              
    uint64_t pad48;              
    uint64_t pad50;              
    uint64_t pad58;              
    uint64_t pad60;              
    uint64_t pad68;              
    uint64_t pad70;              
    uint64_t pad78;              
    uint64_t pad80;              
    uint64_t pad88;              
    uint64_t pad90;              
    uint64_t pad98;              
    uint64_t pada0;              
    uint64_t pada8;              
    uint64_t padb0;              
    uint32_t flags;              
    int16_t count;               
};

bool FUN_142295830(Parent_1420b5850* owner);

static inline Parent_1420b5850* getOwner_1420b5850(Prefix_1420b5850* arg)
{
    return arg[-1].parent;
}

bool FUN_1420b5850(Prefix_1420b5850* arg)
{
    if (!getOwner_1420b5850(arg)->unk1d8())
        return false;

    Parent_1420b5850* owner = getOwner_1420b5850(arg);
    uint32_t masked = owner->flags & 0x60;
    if (masked != 0)
        return masked == 0x60;
    if (owner->count > 0)
        return true;
    return !FUN_142295830(owner);
}
}   // namespace f4m_1420b5850

// @f4 0x1420b58c0
namespace f4m_1420b58c0 {
// src: PC_PDB_2019 0x1420b58c0
bool FUN_1420b58c0(int k)
{
    return k == 5;
}
}   // namespace f4m_1420b58c0

// @f4 0x1420b58d0
namespace f4m_1420b58d0 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class Value {
public:
    enum KindType {
        kThunk = 15
    };

    static bool IsThunkFunction(KindType k);
};

// src: PC_PDB_2019 0x1420b58d0
bool Value::IsThunkFunction(KindType k)
{
    return k == kThunk;
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1420b58d0

// @f4 0x1420b58e0
namespace f4m_1420b58e0 {
struct Object;

struct Object
{
    uint8_t pad0[0x88];
    unsigned short m88; // +0x88
};


int FUN_1420b58e0(Object* apArg1)
{
    return apArg1->m88 & 1;
}
}   // namespace f4m_1420b58e0

// @f4 0x1420b58f0
namespace f4m_1420b58f0 {
// src: PC_PDB_2019 0x1420b58f0
// No name is bound to this address in the shared symbol map, so the entry keeps
// its placeholder name.

// The object whose flag word this getter reads.
class FlagHolder
{
private:
    unsigned char unknown_00[0x70]; // 0x00: object state

public:
    unsigned int m_flags; // 0x70
};

// Bit 7 of the object's flag word.
int FUN_1420b58f0(const FlagHolder* pHolder)
{
    return static_cast<int>((static_cast<unsigned __int64>(pHolder->m_flags) >> 7) & 1);
}
}   // namespace f4m_1420b58f0

// @f4 0x1420b5900
namespace f4m_1420b5900 {
// src: PC_PDB_2019 0x1420b5900
//
// Reports whether the track-as-menu flag is set on this interactive object.

namespace Scaleform {
    namespace GFx {
        class InteractiveObject {
        public:
            unsigned char pad_0000[0xB8];
            unsigned long Flags;   // +0xB8

            bool IsTrackAsMenuFlagSet() const;
        };
    }
}

bool Scaleform::GFx::InteractiveObject::IsTrackAsMenuFlagSet() const
{
    return (Flags >> 14) & 1;
}
}   // namespace f4m_1420b5900

// @f4 0x1420b5910
namespace f4m_1420b5910 {
namespace Scaleform { namespace GFx { namespace AS3 {

// AS3 value container: a thirty-two byte tagged union. The tag lives in the low
// five bits of Flags; Bonus carries the auxiliary word (string length, traits
// pointer) and value holds the payload.
class Value
{
public:
    struct Extra
    {
        unsigned long long Aux;
    };

    union VU
    {
        long long  Int64;
        double     Number;
        void*      pObject;
    };

    enum T_Type
    {
        T_Undefined = 0,
        T_Null      = 1,
        T_Int       = 2,
        T_UInt      = 3,
        T_Number    = 4,
        T_String    = 5,
        T_Namespace = 6,
        T_Boolean   = 7,
        T_Object    = 8,
        T_Class     = 9,
        T_FirstObject = 12,
        T_LastObject  = 15
    };

    static const unsigned long TypeMask = 0x1f;

    bool IsTraits() const;

private:
    unsigned long Flags;
    Extra         Bonus;
    VU            value;
};

// src: PC_PDB_2019 0x1420b5910
bool Value::IsTraits() const
{
    unsigned long type = Flags & TypeMask;
    return type >= T_Object && type <= T_Class;
}

} } }
}   // namespace f4m_1420b5910

// @f4 0x1420b5920
namespace f4m_1420b5920 {
bool FUN_1420b5920(uint32_t value)
{
    return value - 8 <= 1;
}
}   // namespace f4m_1420b5920

// @f4 0x1420b5930
namespace f4m_1420b5930 {
namespace Scaleform { namespace GFx { namespace AS3 {
struct TypeInfo
{
    unsigned long Flags;
    unsigned short InstanceSize, ClassMethodNum, ClassMemberNum, InstanceMethodNum, InstanceMemberNum;
    const char* Name;
    const char* PkgName;
    const TypeInfo* Parent;
    const TypeInfo** Implements;
    bool FUN_1420b5930() const;
};
// src: PC_PDB_2019 0x1420b5930
bool TypeInfo::FUN_1420b5930() const
{
    return (!PkgName || *PkgName == 0) && strcmp(Name, "uint") == 0;
}
}}}
}   // namespace f4m_1420b5930

// @f4 0x1420b5970
namespace f4m_1420b5970 {
// src: PC_PDB_2019 0x1420b5970
//
// Scaleform::GFx::AS3::Value::IsUInt
// Value packs its type tag in the low five bits of Flags (offset 0x00).

namespace Scaleform { namespace GFx { namespace AS3 {

class Value
{
    unsigned long   Flags;   // 0x00  value type tag in the low 5 bits
public:
    bool IsUInt() const;
};

bool Value::IsUInt() const
{
    unsigned long type = Flags & 0x1F;
    return type == 2 || type == 3;
}

}}}
}   // namespace f4m_1420b5970

// @f4 0x1420b5980
namespace f4m_1420b5980 {
bool FUN_1420b5980(uint32_t value)
{
    return value - 2 <= 1;
}
}   // namespace f4m_1420b5980

// @f4 0x1420b5990
namespace f4m_1420b5990 {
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
            ClassTraits::Traits* TraitsUint;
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

        bool IsUIntType(const Value& v) const;

        uint64_t         unk00;
        uint64_t         unk08;
        bool             Done;
        void*            Heap;
        const CallFrame& CF;
    };

    // A class object is checked as an Object.
    // src: PC_PDB_2019 0x1420b5990
    bool Tracer::IsUIntType(const Value& v) const
    {
        const Traits* tr = GetValueTraits(v);
        if (tr && tr == GetVM().TraitsClassClass)
            tr = GetVM().TraitsObject;
        return tr == GetVM().TraitsUint->GetInstanceTraits();
    }
} } }
}   // namespace f4m_1420b5990

// @f4 0x1420b5aa0
namespace f4m_1420b5aa0 {
struct FlagsObject_1420b5aa0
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
    uint16_t unk48;
    uint16_t flags;   
};

void* FUN_142124f30(void* object);

bool FUN_1420b5aa0(FlagsObject_1420b5aa0* object)
{
    if ((object->flags & 0x100) != 0)
    {
        if (FUN_142124f30((char*)object + 0x20) != 0)
            return true;
    }
    return false;
}
}   // namespace f4m_1420b5aa0

// @f4 0x1420b5ad0
namespace f4m_1420b5ad0 {
struct UnkObject_1420b5ad0 {
    uint8_t unk00[0x88];
    uint16_t flags;                 
};

uint32_t FUN_1420b5ad0(const UnkObject_1420b5ad0* obj)
{
    return (obj->flags >> 2) & 1;
}
}   // namespace f4m_1420b5ad0

// @f4 0x1420b5ae0
namespace f4m_1420b5ae0 {
struct Object;

struct Object
{
    int m0; // +0x0
};


bool FUN_1420b5ae0(Object* apArg1)
{
    return ((apArg1->m0 & 0xfffffffb) == 0);
}
}   // namespace f4m_1420b5ae0

// @f4 0x1420b5af0
namespace f4m_1420b5af0 {
struct Object_1420b5af0 {
    char pad00[0x70];                     
    uint8_t flags;                        
};

extern "C" void FUN_1420b5bb0(Object_1420b5af0* self, void* arg);
extern "C" void FUN_1420b5b10(Object_1420b5af0* self, void* arg);

void FUN_1420b5af0(Object_1420b5af0* self, Object_1420b5af0* arg)
{
    uint8_t flags = arg->flags;
    uint8_t shifted = (uint8_t)(flags >> 5);
    if (((uint8_t)~shifted & 1) != 0)
        FUN_1420b5bb0(self, arg);
    else
        FUN_1420b5b10(self, arg);
}
}   // namespace f4m_1420b5af0

// @f4 0x1420b5b10
namespace f4m_1420b5b10 {
namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace ClassTraits {
class Traits;
}

// VM layout restricted to the cached-type traits pointers the test reads.
// src: PDB 1.10.155
class VM {
public:
    char pad_000[0x1d0];
    ClassTraits::Traits* TraitsClassClass;    // 0x1d0
    ClassTraits::Traits* TraitsObject;        // 0x1d8
    ClassTraits::Traits* TraitsNamespace;     // 0x1e0
    ClassTraits::Traits* TraitsFunction;      // 0x1e8
    ClassTraits::Traits* TraitsBoolean;       // 0x1f0
    ClassTraits::Traits* TraitsNumber;        // 0x1f8
    ClassTraits::Traits* TraitsInt;           // 0x200
    ClassTraits::Traits* TraitsUint;          // 0x208
    ClassTraits::Traits* TraitsString;        // 0x210
    ClassTraits::Traits* TraitsArray;         // 0x218
    ClassTraits::Traits* TraitsQName;         // 0x220
    char pad_228[0x10];
    ClassTraits::Traits* TraitsVector_int;    // 0x238
    ClassTraits::Traits* TraitsVector_uint;   // 0x240
    ClassTraits::Traits* TraitsVector_Number; // 0x248
    ClassTraits::Traits* TraitsVector_String; // 0x250

    char IsVMCachedType(const ClassTraits::Traits* tr) const;
};

char VM::IsVMCachedType(const ClassTraits::Traits* tr) const
{
    char isCached = 0;
    if (tr == TraitsBoolean
        || tr == TraitsString
        || tr == TraitsInt
        || tr == TraitsUint
        || tr == TraitsNumber
        || tr == TraitsClassClass
        || tr == TraitsObject
        || tr == TraitsNamespace
        || tr == TraitsFunction
        || tr == TraitsArray
        || tr == TraitsVector_int
        || tr == TraitsVector_uint
        || tr == TraitsVector_Number
        || tr == TraitsVector_String)
        return 1;
    isCached = (tr == TraitsQName) ? 1 : isCached;
    return isCached;
}

}
}
}
}   // namespace f4m_1420b5b10

// @f4 0x1420b5bb0
namespace f4m_1420b5bb0 {
// stand-in for the object the fifteen member pointers point to
class Node1420b5bb0
{
public:
    unsigned __int64 unk000;             // 0x000
    unsigned __int64 unk008;             // 0x008
    unsigned __int64 unk010;             // 0x010
    unsigned __int64 unk018;             // 0x018
    unsigned __int64 unk020;             // 0x020
    unsigned __int64 unk028;             // 0x028
    unsigned __int64 unk030;             // 0x030
    unsigned __int64 unk038;             // 0x038
    unsigned __int64 unk040;             // 0x040
    unsigned __int64 unk048;             // 0x048
    unsigned __int64 unk050;             // 0x050
    unsigned __int64 unk058;             // 0x058
    unsigned __int64 unk060;             // 0x060
    unsigned __int64 unk068;             // 0x068
    unsigned __int64 unk070;             // 0x070
    unsigned __int64 unk078;             // 0x078
    unsigned __int64 unk080;             // 0x080
    unsigned __int64 unk088;             // 0x088
    unsigned __int64 unk090;             // 0x090
    unsigned __int64 unk098;             // 0x098
    unsigned __int64 unk0a0;             // 0x0A0
    unsigned __int64 unk0a8;             // 0x0A8
    unsigned __int64 unk0b0;             // 0x0B0
    unsigned __int64 unk0b8;             // 0x0B8
    unsigned __int64 unk0c0;             // 0x0C0
    void* m_fieldC8;                    // 0x0C8
};

// stand-in for the owner of the fifteen member pointers
class Owner1420b5bb0
{
public:
    unsigned __int64 unk000;             // 0x000
    unsigned __int64 unk008;             // 0x008
    unsigned __int64 unk010;             // 0x010
    unsigned __int64 unk018;             // 0x018
    unsigned __int64 unk020;             // 0x020
    unsigned __int64 unk028;             // 0x028
    unsigned __int64 unk030;             // 0x030
    unsigned __int64 unk038;             // 0x038
    unsigned __int64 unk040;             // 0x040
    unsigned __int64 unk048;             // 0x048
    unsigned __int64 unk050;             // 0x050
    unsigned __int64 unk058;             // 0x058
    unsigned __int64 unk060;             // 0x060
    unsigned __int64 unk068;             // 0x068
    unsigned __int64 unk070;             // 0x070
    unsigned __int64 unk078;             // 0x078
    unsigned __int64 unk080;             // 0x080
    unsigned __int64 unk088;             // 0x088
    unsigned __int64 unk090;             // 0x090
    unsigned __int64 unk098;             // 0x098
    unsigned __int64 unk0a0;             // 0x0A0
    unsigned __int64 unk0a8;             // 0x0A8
    unsigned __int64 unk0b0;             // 0x0B0
    unsigned __int64 unk0b8;             // 0x0B8
    unsigned __int64 unk0c0;             // 0x0C0
    unsigned __int64 unk0c8;             // 0x0C8
    unsigned __int64 unk0d0;             // 0x0D0
    unsigned __int64 unk0d8;             // 0x0D8
    unsigned __int64 unk0e0;             // 0x0E0
    unsigned __int64 unk0e8;             // 0x0E8
    unsigned __int64 unk0f0;             // 0x0F0
    unsigned __int64 unk0f8;             // 0x0F8
    unsigned __int64 unk100;             // 0x100
    unsigned __int64 unk108;             // 0x108
    unsigned __int64 unk110;             // 0x110
    unsigned __int64 unk118;             // 0x118
    unsigned __int64 unk120;             // 0x120
    unsigned __int64 unk128;             // 0x128
    unsigned __int64 unk130;             // 0x130
    unsigned __int64 unk138;             // 0x138
    unsigned __int64 unk140;             // 0x140
    unsigned __int64 unk148;             // 0x148
    unsigned __int64 unk150;             // 0x150
    unsigned __int64 unk158;             // 0x158
    unsigned __int64 unk160;             // 0x160
    unsigned __int64 unk168;             // 0x168
    unsigned __int64 unk170;             // 0x170
    unsigned __int64 unk178;             // 0x178
    unsigned __int64 unk180;             // 0x180
    unsigned __int64 unk188;             // 0x188
    unsigned __int64 unk190;             // 0x190
    unsigned __int64 unk198;             // 0x198
    unsigned __int64 unk1a0;             // 0x1A0
    unsigned __int64 unk1a8;             // 0x1A8
    unsigned __int64 unk1b0;             // 0x1B0
    unsigned __int64 unk1b8;             // 0x1B8
    unsigned __int64 unk1c0;             // 0x1C0
    unsigned __int64 unk1c8;             // 0x1C8
    Node1420b5bb0* m1d0;                // 0x1D0
    Node1420b5bb0* m1d8;                // 0x1D8
    Node1420b5bb0* m1e0;                // 0x1E0
    Node1420b5bb0* m1e8;                // 0x1E8
    Node1420b5bb0* m1f0;                // 0x1F0
    Node1420b5bb0* m1f8;                // 0x1F8
    Node1420b5bb0* m200;                // 0x200
    Node1420b5bb0* m208;                // 0x208
    Node1420b5bb0* m210;                // 0x210
    Node1420b5bb0* m218;                // 0x218
    Node1420b5bb0* m220;                // 0x220
    unsigned __int64 unk228;             // 0x228
    unsigned __int64 unk230;             // 0x230
    Node1420b5bb0* m238;                // 0x238
    Node1420b5bb0* m240;                // 0x240
    Node1420b5bb0* m248;                // 0x248
    Node1420b5bb0* m250;                // 0x250
};

// 0x1420b5bb0: true when the node is the C8 field of any of the fifteen member objects
int FUN_1420b5bb0(const Owner1420b5bb0* a_self, const void* a_node)
{
    bool r = false;
    if (a_node == a_self->m1f0->m_fieldC8
        || a_node == a_self->m210->m_fieldC8
        || a_node == a_self->m200->m_fieldC8
        || a_node == a_self->m208->m_fieldC8
        || a_node == a_self->m1f8->m_fieldC8
        || a_node == a_self->m1d0->m_fieldC8
        || a_node == a_self->m1d8->m_fieldC8
        || a_node == a_self->m1e0->m_fieldC8
        || a_node == a_self->m1e8->m_fieldC8
        || a_node == a_self->m218->m_fieldC8
        || a_node == a_self->m238->m_fieldC8
        || a_node == a_self->m240->m_fieldC8
        || a_node == a_self->m248->m_fieldC8
        || a_node == a_self->m250->m_fieldC8)
    {
        r = true;
    }
    if (!r)
    {
        if (a_node == a_self->m220->m_fieldC8)
        {
            r = true;
        }
    }
    int result = r;
    return result & 0xffff;
}
}   // namespace f4m_1420b5bb0

// @f4 0x1420b5ce0
namespace f4m_1420b5ce0 {
// The AS3 Value kind discriminates the payload stored in a Value. Value 7 is the
// vtable-indicator kind (a Value that encodes a VTable pointer rather than a
// normal primitive/object).
// src: PC_PDB_2019 0x1420b5ce0
enum ValueKindType
{
    VKT_Undefined = 0,
    VKT_Null,
    VKT_Boolean,
    VKT_Integer,
    VKT_Number,
    VKT_String,
    VKT_Object,
    VKT_VTableInd
};

bool FUN_1420b5ce0(ValueKindType k)
{
    return k == VKT_VTableInd;
}
}   // namespace f4m_1420b5ce0

// @f4 0x1420b5cf0
namespace f4m_1420b5cf0 {
namespace Scaleform
{
namespace Render
{

// A value is valid when it is a finite float (NaNs fail both comparisons).
inline bool IsValidMatrixValue(float v)
{
    return v >= -FLT_MAX && v <= FLT_MAX;
}

template<typename T>
class Matrix2x4
{
public:
    // True when every element is finite.
    // src: PC_PDB_2019 0x1420b5cf0
    bool IsValid() const
    {
        return IsValidMatrixValue(M[0][0]) && IsValidMatrixValue(M[0][1]) && IsValidMatrixValue(M[0][2]) && IsValidMatrixValue(M[0][3]) &&
               IsValidMatrixValue(M[1][0]) && IsValidMatrixValue(M[1][1]) && IsValidMatrixValue(M[1][2]) && IsValidMatrixValue(M[1][3]);
    }

    T M[2][4];
};

template bool Matrix2x4<float>::IsValid() const;

}
}
}   // namespace f4m_1420b5cf0

// @f4 0x1420b5d80
namespace f4m_1420b5d80 {
namespace Scaleform
{
namespace Render
{

// A value is valid when it is a finite float (NaNs fail both comparisons).
inline bool IsValidMatrixValue(float v)
{
    return v >= -FLT_MAX && v <= FLT_MAX;
}

template<typename T>
class Matrix3x4
{
public:
    // True when every element is finite.
    // src: PC_PDB_2019 0x1420b5d80
    bool IsValid() const
    {
        return IsValidMatrixValue(M[0][0]) && IsValidMatrixValue(M[0][1]) && IsValidMatrixValue(M[0][2]) && IsValidMatrixValue(M[0][3]) &&
               IsValidMatrixValue(M[1][0]) && IsValidMatrixValue(M[1][1]) && IsValidMatrixValue(M[1][2]) && IsValidMatrixValue(M[1][3]) &&
               IsValidMatrixValue(M[2][0]) && IsValidMatrixValue(M[2][1]) && IsValidMatrixValue(M[2][2]) && IsValidMatrixValue(M[2][3]);
    }

    T M[3][4];
};

template bool Matrix3x4<float>::IsValid() const;

}
}
}   // namespace f4m_1420b5d80

// @f4 0x1420b5e70
namespace f4m_1420b5e70 {
struct Object;

struct Object
{
    void* m0; // +0x0
};


bool FUN_1420b5e70(Object* apArg1)
{
    return ((__int64)apArg1->m0 >= 0);
}
}   // namespace f4m_1420b5e70

// @f4 0x1420b5e80
namespace f4m_1420b5e80 {
struct Object;

struct Object
{
    unsigned int m0; // +0x0
};


bool FUN_1420b5e80(Object* apArg1)
{
    return (apArg1->m0 > 0);
}
}   // namespace f4m_1420b5e80

// @f4 0x1420b5e90
namespace f4m_1420b5e90 {
struct Object;

struct Object
{
    unsigned int m0; // +0x0
};


bool FUN_1420b5e90(Object* apArg1)
{
    return (apArg1->m0 > 0);
}
}   // namespace f4m_1420b5e90

// @f4 0x1420b5ea0
namespace f4m_1420b5ea0 {
struct Object;

struct Object
{
    uint8_t pad0[0xc8];
    void* mc8; // +0xc8
};


bool FUN_1420b5ea0(Object* apArg1)
{
    return (apArg1->mc8 != 0);
}
}   // namespace f4m_1420b5ea0

// @f4 0x1420b5eb0
namespace f4m_1420b5eb0 {
namespace Scaleform { namespace GFx { namespace AS3 {

class SlotInfo
{
public:
    enum BindingType
    {
        BT_None      = 0,
        BT_FirstData = 1,
        BT_LastData  = 10,
        BT_FirstCode = 11
    };

    // src: PC_PDB_2019 0x1420b5eb0
    static bool IsValidCodeBT(BindingType bt);
};

bool SlotInfo::IsValidCodeBT(BindingType bt)
{
    return bt == BT_None || bt >= BT_FirstCode;
}

} } }
}   // namespace f4m_1420b5eb0

// @f4 0x1420b5ec0
namespace f4m_1420b5ec0 {
namespace Scaleform { namespace GFx { namespace AS3 {

struct WeakProxy
{
    char pad00[8];
    void* pObject;          // 0x08
};

class Value
{
public:
    enum { kWeakBit = 0x200 };
    bool IsWeakRef() const { return (Flags >> 9) & 1; }
    bool IsValidWeakRef() const;

    unsigned long Flags;
    WeakProxy* pWeak;       // 0x08
    void* VObj;
    void* pad;
};

// src: PC_PDB_2019 0x1420b5ec0
bool Value::IsValidWeakRef() const
{
    bool result = true;
    if (IsWeakRef())
        result = pWeak->pObject != 0;
    return result;
}

}}}
}   // namespace f4m_1420b5ec0

// @f4 0x1420b5ee0
namespace f4m_1420b5ee0 {
struct UnkObject_1420b5ee0 {
    uint8_t unk00[0x6a];
    uint16_t flags;                 
};

uint32_t FUN_1420b5ee0(const UnkObject_1420b5ee0* obj)
{
    return (obj->flags >> 14) & 1;
}
}   // namespace f4m_1420b5ee0

// @f4 0x1420b5ef0
namespace f4m_1420b5ef0 {
namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            class Value
            {
            public:
                bool IsWeakRef() const;

                unsigned long m_flags;  // 0x00
            };

            bool Value::IsWeakRef() const
            {
                return (m_flags >> 9) & 1;
            }
        }
    }
}
}   // namespace f4m_1420b5ef0

// @f4 0x1420b5f00
namespace f4m_1420b5f00 {
struct UnkObject_1420b5f00 {
    uint8_t unk00[0x148];
    uint8_t flags;                  
};

uint32_t FUN_1420b5f00(const UnkObject_1420b5f00* obj)
{
    return (obj->flags >> 3) & 1;
}
}   // namespace f4m_1420b5f00

// @f4 0x1420b5f10
namespace f4m_1420b5f10 {
uint8_t FUN_1420b5f10(int64_t argument1)
{
  return (*(uint8_t *)(*(int64_t *)(argument1 + 0xe0) + 0x148) >> 3) & 1;
}
}   // namespace f4m_1420b5f10

// @f4 0x1420b5f30
namespace f4m_1420b5f30 {
struct Detail_1420b5f30
{
    uint8_t unk00[0x70];        
    uint8_t flags70;            
    uint8_t unk71[0x07];        
    uint32_t kind;              
};

struct Middle_1420b5f30
{
    uint8_t unk00[0x28];        
    Detail_1420b5f30* detail;   
};

struct Outer_1420b5f30
{
    uint32_t flags;             
    uint8_t unk04[0x0c];        
    Middle_1420b5f30* middle;   
};

bool FUN_1420b5f30(Outer_1420b5f30* outer)
{
    uint32_t type = outer->flags & 0x1f;
    if (type < 12 || type > 15)
        goto fail;

    Middle_1420b5f30* middle = outer->middle;
    if (middle == 0)
        goto fail;

    Detail_1420b5f30* detail = middle->detail;
    if (detail->kind != 14)
        goto fail;

    uint8_t inverted = (uint8_t)~(detail->flags70 >> 5);
    if (!(inverted & 1))
        goto fail;

    return true;

fail:
    return false;
}
}   // namespace f4m_1420b5f30

// @f4 0x1420b5f70
namespace f4m_1420b5f70 {
struct Inner_1420b5f70 {
    uint8_t unk00[0x70];
    uint8_t flags;      
    uint8_t unk71[0x07];
    int32_t type;       
};

struct Outer_1420b5f70 {
    uint8_t unk00[0x28];
    Inner_1420b5f70* inner;  
};

bool FUN_1420b5f70(Outer_1420b5f70* obj)
{
    bool result = false;
    if (obj != 0)
    {
        Inner_1420b5f70* inner = obj->inner;
        if (inner->type == 0xe)
        {
            uint8_t shifted = inner->flags >> 5;
            uint8_t inverted = ~shifted;
            if ((inverted & 1) != 0)
                result = true;
        }
    }
    return result;
}
}   // namespace f4m_1420b5f70

// @f4 0x1420b5fa0
namespace f4m_1420b5fa0 {
struct Outer_1420b5fa0
{
    uint32_t flags;          
    uint8_t unk04[0x0c];     
    void* unk10;             
};

struct Inner_1420b5fa0
{
    uint8_t unk00[0x28];     
    void* unk28;             
};

struct Target_1420b5fa0
{
    uint8_t unk00[0x70];     
    uint8_t bitFlags;        
    uint8_t unk71[0x07];     
    uint32_t kind;           
};

bool FUN_1420b5fa0(Outer_1420b5fa0* outer)
{
    uint32_t code = outer->flags & 0x1f;
    if (code < 12 || code > 15)
        goto fail;

    Inner_1420b5fa0* inner = (Inner_1420b5fa0*)outer->unk10;
    if (inner == 0)
        goto fail;

    Target_1420b5fa0* target = (Target_1420b5fa0*)inner->unk28;

    if (target->kind != 0xd)
        goto fail;

    uint8_t bits = target->bitFlags;
    bits >>= 5;
    bits = (uint8_t)~bits;
    if ((bits & 1) == 0)
        goto fail;

    return true;

fail:
    return false;
}
}   // namespace f4m_1420b5fa0

// @f4 0x1420b5fe0
namespace f4m_1420b5fe0 {
struct Inner_1420b5fe0 {
    uint8_t unk00[0x70];
    uint8_t flags;      
    uint8_t unk71[0x07];
    int32_t type;       
};

struct Outer_1420b5fe0 {
    uint8_t unk00[0x28];
    Inner_1420b5fe0* inner;  
};

bool FUN_1420b5fe0(Outer_1420b5fe0* obj)
{
    bool result = false;
    if (obj != 0)
    {
        Inner_1420b5fe0* inner = obj->inner;
        if (inner->type == 0xd)
        {
            uint8_t flags = inner->flags;
            uint8_t shifted = flags >> 5;
            uint8_t inverted = ~shifted;
            if (inverted & 1)
                result = true;
        }
    }
    return result;
}
}   // namespace f4m_1420b5fe0
