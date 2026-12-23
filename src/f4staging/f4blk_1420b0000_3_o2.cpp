// src/f4staging/f4blk_1420b0000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1420b31a0
namespace f4m_1420b31a0 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

struct Value
{
    uint32_t type;
};

bool FUN_1420b31a0(const Value* object)
{
    int32_t kind = object->type & 0x1f;
    if (kind > 4 && (uint32_t)(kind - 8) > 3)
        return true;
    return false;
}
}   // namespace f4m_1420b31a0

// @f4 0x1420b31c0
namespace f4m_1420b31c0 {
bool FUN_1420b31c0(int argument1)
{
  uint32_t value1;

  if (4 < argument1) {
    value1 = argument1 - 8;
    if (3 < value1) {
      return 1;
    }
  }
  return 0;
}
}   // namespace f4m_1420b31c0

// @f4 0x1420b31e0
namespace f4m_1420b31e0 {
// src: PC_PDB_2019 0x1420b31e0

namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            namespace TR
            {
                // One translated block of the interpreter; its type word sits at 0x14.
                class Block
                {
                public:
                    bool IsCatchBlock() const;

                private:
                    uint8_t m_reserved[0x14];
                    unsigned long Type;
                };

                // src: PC_PDB_2019 0x1420b31e0
                bool Block::IsCatchBlock() const
                {
                    return ((Type >> 2) & 1) != 0;
                }
            }
        }
    }
}
}   // namespace f4m_1420b31e0

// @f4 0x1420b31f0
namespace f4m_1420b31f0 {
namespace Scaleform
{
namespace GFx
{
namespace AS3
{

class AvmSprite
{
public:
    bool IsChildrenCreatedFlagSet() const;
};

enum
{
    ChildrenCreatedFlagMask = 0x04
};

// src: PC_PDB_2019 0x1420b31f0
bool AvmSprite::IsChildrenCreatedFlagSet() const
{
    return (*reinterpret_cast<const unsigned char*>(reinterpret_cast<const char*>(this) + 0x68) & ChildrenCreatedFlagMask) != 0;
}

}
}
}
}   // namespace f4m_1420b31f0

// @f4 0x1420b3200
namespace f4m_1420b3200 {
bool FUN_1420b3200(uint32_t *argument1)
{
  uint64_t value1;

  value1 = (uint64_t)(*argument1 & 0x7c00);
  if (((*argument1 & 0x7c00) == 0x400) ||
     ((*(uint8_t **)(argument1 + 8) != (uint8_t *)0x0 && (value1 = 0, (**(uint8_t **)(argument1 + 8) & 0xf) == 4))
     )) {
    return 1;
  }
  return 0;
}
}   // namespace f4m_1420b3200

// @f4 0x1420b3230
namespace f4m_1420b3230 {
struct Object;

struct Object
{
    int m0; // +0x0
};


bool FUN_1420b3230(Object* apArg1)
{
    return ((apArg1->m0 & 0x1f) == 0xd);
}
}   // namespace f4m_1420b3230

// @f4 0x1420b3240
namespace f4m_1420b3240 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class Value {
public:
    enum KindType {
        kUndefined,
        kNull,
        kBoolean,
        kNumber,
        kString,
        kObject,
        kMovieClip,
        kFunction,
        kNamespace,
        kArray,
        kQName,
        kMethodInfo,
        kClassClosure,
        kClass = 13
    };

    static bool IsClass(KindType k);
};

// src: PC_PDB_2019 0x1420b3240
bool Value::IsClass(KindType k) {
    return k == kClass;
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1420b3240

// @f4 0x1420b3250
namespace f4m_1420b3250 {
struct Object_1420b3250 {
    uint8_t flags;          
    uint8_t unk01[0x1f];
    uint8_t* data;          
};

bool FUN_1420b3250(Object_1420b3250* obj)
{
    bool result = (obj->flags & 3) != 0;
    if (!result)
    {
        uint8_t* data = obj->data;
        if (data != 0)
        {
            uint32_t type = data[0] & 0xf;
            result = type == 4 || type == 6;
        }
    }
    return result;
}
}   // namespace f4m_1420b3250

// @f4 0x1420b3280
namespace f4m_1420b3280 {
namespace Scaleform
{
namespace GFx
{
namespace AS3
{

class Traits
{
public:
    bool IsClassTraits() const;
};

enum
{
    IsClassMask = 0x20
};

// src: PC_PDB_2019 0x1420b3280
bool Traits::IsClassTraits() const
{
    return (*reinterpret_cast<const __int64*>(reinterpret_cast<const char*>(this) + 0x70) & IsClassMask) != 0;
}

}
}
}
}   // namespace f4m_1420b3280

// @f4 0x1420b3290
namespace f4m_1420b3290 {
extern "C" int strncmp(const char*, const char*, unsigned __int64);

namespace Scaleform {

class StringDataPtr {
public:
    const char* pStr;
    unsigned __int64 Size;

    bool operator==(const StringDataPtr& other) const {
        if (Size != other.Size) {
            return false;
        }
        if (other.pStr == pStr) {
            return true;
        }
        if (!pStr) {
            return false;
        }
        return strncmp(pStr, other.pStr, Size) == 0;
    }
};

namespace GFx {
namespace AS3 {
namespace Abc {

class StringView {
public:
    const char* pData;
    StringDataPtr ToStringDataPtr() const throw();
};

struct NamespaceInfo_1420b3290 {
    int Kind;            // +0x00
    int pad04;
    void* pad08;
    unsigned __int64 Uri; // +0x10
};

struct Multiname_1420b3290 {
    int NsInd;           // +0x00
    int pad04;
    unsigned int NameInd; // +0x08
    int pad0c;
};

struct ClassInfo_1420b3290 {
    char pad00[0x24];
    int NameInd;         // +0x24
};

struct AbcFile_1420b3290 {
    char pad00[0x68];
    StringView* Strings;            // +0x68
    char pad70[0x10];
    NamespaceInfo_1420b3290* Ns;    // +0x80
    char pad88[0x28];
    Multiname_1420b3290* Multinames; // +0xb0
    char padb8[0x10];
    NamespaceInfo_1420b3290 PublicNs; // +0xc8
    char pade0[0x48];
    ClassInfo_1420b3290** Classes;  // +0x128
};

struct TraitInfo_1420b3290 {
    unsigned char Kind;  // +0x00
    char pad01[0x0b];
    int TypeInd;         // +0x0c
};

}

struct VMAbcFile_1420b3290 {
    char pad00[0x98];
    Abc::AbcFile_1420b3290* pAbcFile; // +0x98
};

struct SlotInfo_1420b3290 {
    char pad00[0x18];
    VMAbcFile_1420b3290* pFile;     // +0x18
    Abc::TraitInfo_1420b3290* pTI;  // +0x20

    bool IsClassType_1420b3290() const;
};

bool SlotInfo_1420b3290::IsClassType_1420b3290() const {
    bool result = false;
    if (pFile && pTI) {
        Abc::AbcFile_1420b3290* abc = pFile->pAbcFile;
        int kind = pTI->Kind & 0xF;
        __int64 mnInd;
        if (kind == 0 || kind == 6) {
            mnInd = pTI->TypeInd;
        } else {
            mnInd = abc->Classes[pTI->TypeInd]->NameInd;
        }
        Abc::Multiname_1420b3290& mn = abc->Multinames[mnInd];
        __int64 nsInd = mn.NsInd;
        Abc::NamespaceInfo_1420b3290* ns = (nsInd == 0) ? &abc->PublicNs : &abc->Ns[nsInd];
        StringDataPtr name = abc->Strings[mn.NameInd].ToStringDataPtr();
        StringDataPtr cls = { "Class", 5 };
        if (name == cls) {
            if ((ns->Kind & ~4) == 0 && ns->Uri == 0) {
                result = true;
            }
        }
    }
    return result;
}

}
}
}
}   // namespace f4m_1420b3290

// @f4 0x1420b3470
namespace f4m_1420b3470 {
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool FUN_1420b3470()
{
    return false;
}
}   // namespace f4m_1420b3470

// @f4 0x1420b3480
namespace f4m_1420b3480 {
// Constant affirmative answer for the interior-cell world location query.
bool FUN_1420b3480()
{
    return true;
}
}   // namespace f4m_1420b3480

// @f4 0x1420b3490
namespace f4m_1420b3490 {
struct UnkObject_1420b3490 {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
    uint32_t flags;   
};

uint32_t FUN_1420b3490(UnkObject_1420b3490* obj)
{
    return (obj->flags >> 27) & 1;
}
}   // namespace f4m_1420b3490

// @f4 0x1420b34a0
namespace f4m_1420b34a0 {
bool FUN_1420b34a0(uint8_t c)
{
    return (uint8_t)(c - 0x30) <= 9;
}
}   // namespace f4m_1420b34a0

// @f4 0x1420b34b0
namespace f4m_1420b34b0 {
namespace Scaleform
{
namespace GFx
{

class DisplayObjectBase
{
public:
    bool IsDisplayObjContainer() const;
};

enum
{
    Flag_DisplayObjContainer = 0x0200
};

// src: PC_PDB_2019 0x1420b34b0
bool DisplayObjectBase::IsDisplayObjContainer() const
{
    return (*reinterpret_cast<const unsigned short*>(reinterpret_cast<const char*>(this) + 0x6a) & Flag_DisplayObjContainer) != 0;
}

}
}
}   // namespace f4m_1420b34b0

// @f4 0x1420b34c0
namespace f4m_1420b34c0 {
namespace Scaleform {
namespace GFx {

namespace AS3 {

struct Traits {
    uint8_t pad0[0x70];
    uint8_t flags;
    uint8_t pad71[0x7];
    uint32_t traitsType;

    bool IsInstanceTraits() const { return ((static_cast<uint8_t>(~(flags >> 5))) & 1) != 0; }
};

struct DisplayObject {
    uint8_t pad0[0x28];
    Traits* pTraits;
    uint8_t pad30[0x30];
    void* pDispObj;
};

} // namespace AS3

class Value {
public:
    class ObjectInterface {
    public:
        bool IsDisplayObjectActive(void* pdata) const;
    };
};

// src: PC_PDB_2019 0x1420b34c0
bool Value::ObjectInterface::IsDisplayObjectActive(void* pdata) const {
    AS3::DisplayObject* obj = static_cast<AS3::DisplayObject*>(pdata);
    AS3::Traits* traits = obj->pTraits;
    if ((traits->traitsType - 0x11u) < 0xcu && traits->IsInstanceTraits()) {
        return obj->pDispObj != nullptr;
    }
    return false;
}

} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1420b34c0

// @f4 0x1420b34f0
namespace f4m_1420b34f0 {
namespace Scaleform {
namespace GFx {

// 8-byte Scaleform string handle used as the key's second field.
struct ASString {
    void* Data;
};

namespace AS3 {
namespace Object {

// Key identifying one dynamic attribute of an AS3 object.
struct DynAttrsKey {
    unsigned long Flags;   // offset 0
    ASString Name;         // offset 8
    bool IsDoNotEnum() const;
};

} // namespace Object
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

// src: PC_PDB_2019 0x1420b34f0
bool Scaleform::GFx::AS3::Object::DynAttrsKey::IsDoNotEnum() const
{
    return (Flags & 1) != 0;
}
}   // namespace f4m_1420b34f0

// @f4 0x1420b3500
namespace f4m_1420b3500 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

namespace Instances { namespace fl { class Namespace; } }
namespace ClassTraits { class Traits; }
class VMAbcFile;
namespace Abc { struct TraitInfo; }

template <class T>
class SPtr
{
    T* ptr;
public:
    SPtr() : ptr(0) {}
};

class SlotInfo
{
public:
    long ReadOnly   : 2;
    long DontEnum   : 2;
    long DontDelete : 2;
    long Internal   : 2;
    long CppBinding : 2;
    long BindType   : 5;
    long ValueInd   : 17;
    long Padding01;
    SPtr<Instances::fl::Namespace const> pNs;
    SPtr<ClassTraits::Traits const> CTraits;
    SPtr<VMAbcFile> File;
    const Abc::TraitInfo* TI;

    bool IsDontEnum() const;
};

// src: PC_PDB_2019 0x1420b3500
bool Scaleform::GFx::AS3::SlotInfo::IsDontEnum() const
{
    return DontEnum != 0;
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1420b3500

// @f4 0x1420b3510
namespace f4m_1420b3510 {
// Reads the second bit of the flag byte at offset 0x41 of the object.
bool FUN_1420b3510(const unsigned char* object)
{
    return (object[0x41] >> 1) & 1;
}
}   // namespace f4m_1420b3510

// @f4 0x1420b3520
namespace f4m_1420b3520 {
namespace Scaleform { namespace GFx { namespace AS3 {

class Traits
{
public:
    char pad[0x70];
    size_t Flags;
    bool IsDynamic() const { return (Flags & 2) != 0; }
};

class Object
{
public:
    bool IsDynamic() const;

    char pad[0x28];
    Traits* pTraits;
};

// src: PC_PDB_2019 0x1420b3520
bool Object::IsDynamic() const
{
    return pTraits->IsDynamic();
}

} } }
}   // namespace f4m_1420b3520

// @f4 0x1420b3540
namespace f4m_1420b3540 {
// The flag word the accessor reads: a 32-bit field at +0x70 of the object.
struct FlagHolder {
    unsigned int m_prefix[28];   // +0x00 .. +0x6F
    unsigned int m_flags;        // +0x70
};

// src: no development-build name is bound to this address
unsigned int FUN_1420b3540(const FlagHolder* self)
{
    unsigned __int64 flags = self->m_flags;
    return (unsigned int)((flags >> 1) & 1);
}
}   // namespace f4m_1420b3540

// @f4 0x1420b3550
namespace f4m_1420b3550 {
// src: PC_PDB_2019 0x1420b3550
//
// Reports whether instances of this class are dynamic objects.

namespace Scaleform {
    namespace GFx {
        namespace AS3 {
            struct TypeInfo {
                unsigned int Flags;   // +0x00
            };

            struct ClassInfo {
                const TypeInfo* Type;   // +0x00

                bool IsDynamicObject() const;
            };
        }
    }
}

bool Scaleform::GFx::AS3::ClassInfo::IsDynamicObject() const
{
    return ((Type->Flags >> 1) & 1) != 0;
}
}   // namespace f4m_1420b3550

// @f4 0x1420b3560
namespace f4m_1420b3560 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

struct TypeInfo
{
    enum { kDynamicObject = 0x2 };

    bool IsDynamicObject() const;

    unsigned long         Flags;
    unsigned short        InstanceSize;
    unsigned short        ClassMethodNum;
    unsigned short        ClassMemberNum;
    unsigned short        InstanceMethodNum;
    unsigned short        InstanceMemberNum;
    const char*           Name;
    const char*           PkgName;
    const TypeInfo*       Parent;
    const TypeInfo**      Implements;
};

// src: PC_PDB_2019 0x1420b3560
// True when the type's flags mark its instances as dynamic objects.
bool TypeInfo::IsDynamicObject() const
{
    return (Flags & kDynamicObject) != 0;
}

}
}
}
}   // namespace f4m_1420b3560

// @f4 0x1420b3570
namespace f4m_1420b3570 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
};


bool FUN_1420b3570(Object* apArg1)
{
    return (apArg1->m8 == 0);
}
}   // namespace f4m_1420b3570

// @f4 0x1420b3580
namespace f4m_1420b3580 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
};


bool FUN_1420b3580(Object* apArg1)
{
    return (apArg1->m8 == 0);
}
}   // namespace f4m_1420b3580

// @f4 0x1420b3590
namespace f4m_1420b3590 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
};


bool FUN_1420b3590(Object* apArg1)
{
    return (apArg1->m8 == 0);
}
}   // namespace f4m_1420b3590

// @f4 0x1420b35a0
namespace f4m_1420b35a0 {
struct UnknownData
{
    uint64_t unknown000;
};

struct Container
{
    UnknownData* data;
};

bool FUN_1420b35a0(const Container* object)
{
    UnknownData* data = object->data;
    if (data != nullptr && data->unknown000 != 0)
        return false;
    return true;
}
}   // namespace f4m_1420b35a0

// @f4 0x1420b35c0
namespace f4m_1420b35c0 {
namespace Scaleform {
template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase {
public:
    struct TableType {
        size_t EntryCount;
        size_t SizeMask;
    };
    bool IsEmpty() const;
    TableType* pTable;
};
}

struct Key;
struct HashF;
struct AltHashF;
struct Alloc;
struct EntryT;

// Scaleform::HashSetBase<...>::IsEmpty (MultinameHash<ClassTraits::Traits*> instantiation)
template <>
bool Scaleform::HashSetBase<Key, HashF, AltHashF, Alloc, EntryT>::IsEmpty() const {
    return pTable == 0 || pTable->EntryCount == 0;
}
}   // namespace f4m_1420b35c0

// @f4 0x1420b35e0
namespace f4m_1420b35e0 {
bool FUN_1420b35e0(int64_t *argument1)
{

  argument1 = (int64_t *)*argument1;
  if ((argument1 == (int64_t *)0x0) || (*argument1 == 0)) {
    return (1);
  }
  return 0;
}
}   // namespace f4m_1420b35e0

// @f4 0x1420b3600
namespace f4m_1420b3600 {
struct Object;

struct Object
{
    void* m0; // +0x0
};


bool FUN_1420b3600(Object* apArg1)
{
    return ((unsigned __int64)apArg1->m0 == -2);
}
}   // namespace f4m_1420b3600

// @f4 0x1420b3610
namespace f4m_1420b3610 {
struct Object;

struct Object
{
    void* m0; // +0x0
};


bool FUN_1420b3610(Object* apArg1)
{
    return ((unsigned __int64)apArg1->m0 == -2);
}
}   // namespace f4m_1420b3610

// @f4 0x1420b3620
namespace f4m_1420b3620 {
struct Object;

struct Object
{
    void* m0; // +0x0
};


bool FUN_1420b3620(Object* apArg1)
{
    return ((unsigned __int64)apArg1->m0 == -2);
}
}   // namespace f4m_1420b3620

// @f4 0x1420b3630
namespace f4m_1420b3630 {
struct Object;

struct Object
{
    void* m0; // +0x0
};


bool FUN_1420b3630(Object* apArg1)
{
    return ((unsigned __int64)apArg1->m0 == -2);
}
}   // namespace f4m_1420b3630

// @f4 0x1420b3640
namespace f4m_1420b3640 {
struct Object;

struct Object
{
    void* m0; // +0x0
};


bool FUN_1420b3640(Object* apArg1)
{
    return ((unsigned __int64)apArg1->m0 == -2);
}
}   // namespace f4m_1420b3640

// @f4 0x1420b3650
namespace f4m_1420b3650 {
struct Object;

struct Object
{
    void* m0; // +0x0
};


bool FUN_1420b3650(Object* apArg1)
{
    return ((unsigned __int64)apArg1->m0 == -2);
}
}   // namespace f4m_1420b3650

// @f4 0x1420b3660
namespace f4m_1420b3660 {
struct Object;

struct Object
{
    void* m0; // +0x0
};


bool FUN_1420b3660(Object* apArg1)
{
    return ((unsigned __int64)apArg1->m0 == -2);
}
}   // namespace f4m_1420b3660

// @f4 0x1420b3670
namespace f4m_1420b3670 {
struct Object;

struct Object
{
    void* m0; // +0x0
};


bool FUN_1420b3670(Object* apArg1)
{
    return ((unsigned __int64)apArg1->m0 == -2);
}
}   // namespace f4m_1420b3670

// @f4 0x1420b3680
namespace f4m_1420b3680 {
struct Object;

struct Object
{
    void* m0; // +0x0
};


bool FUN_1420b3680(Object* apArg1)
{
    return ((unsigned __int64)apArg1->m0 == -2);
}
}   // namespace f4m_1420b3680

// @f4 0x1420b3690
namespace f4m_1420b3690 {
struct Object;

struct Object
{
    void* m0; // +0x0
};


bool FUN_1420b3690(Object* apArg1)
{
    return ((unsigned __int64)apArg1->m0 == -2);
}
}   // namespace f4m_1420b3690

// @f4 0x1420b36a0
namespace f4m_1420b36a0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};


bool FUN_1420b36a0(Object* apArg1)
{
    return ((unsigned __int64)apArg1->m0 == -2);
}
}   // namespace f4m_1420b36a0

// @f4 0x1420b36b0
namespace f4m_1420b36b0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};


bool FUN_1420b36b0(Object* apArg1)
{
    return ((unsigned __int64)apArg1->m0 == -2);
}
}   // namespace f4m_1420b36b0

// @f4 0x1420b36c0
namespace f4m_1420b36c0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};


bool FUN_1420b36c0(Object* apArg1)
{
    return ((unsigned __int64)apArg1->m0 == -2);
}
}   // namespace f4m_1420b36c0

// @f4 0x1420b36d0
namespace f4m_1420b36d0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};


bool FUN_1420b36d0(Object* apArg1)
{
    return ((unsigned __int64)apArg1->m0 == -2);
}
}   // namespace f4m_1420b36d0

// @f4 0x1420b36e0
namespace f4m_1420b36e0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};


bool FUN_1420b36e0(Object* apArg1)
{
    return ((unsigned __int64)apArg1->m0 == -2);
}
}   // namespace f4m_1420b36e0

// @f4 0x1420b36f0
namespace f4m_1420b36f0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};


bool FUN_1420b36f0(Object* apArg1)
{
    return ((unsigned __int64)apArg1->m0 == -2);
}
}   // namespace f4m_1420b36f0

// @f4 0x1420b3700
namespace f4m_1420b3700 {
struct Object;

struct Object
{
    void* m0; // +0x0
};


bool FUN_1420b3700(Object* apArg1)
{
    return ((unsigned __int64)apArg1->m0 == -2);
}
}   // namespace f4m_1420b3700

// @f4 0x1420b3710
namespace f4m_1420b3710 {
struct Object;

struct Object
{
    void* m0; // +0x0
};


bool FUN_1420b3710(Object* apArg1)
{
    return ((unsigned __int64)apArg1->m0 == -2);
}
}   // namespace f4m_1420b3710

// @f4 0x1420b3720
namespace f4m_1420b3720 {
struct Object;

struct Object
{
    void* m0; // +0x0
};


bool FUN_1420b3720(Object* apArg1)
{
    return ((unsigned __int64)apArg1->m0 == -2);
}
}   // namespace f4m_1420b3720

// @f4 0x1420b3730
namespace f4m_1420b3730 {
bool FUN_1420b3730(int64_t *argument1)
{

  argument1 = (int64_t *)*argument1;
  if ((argument1 == (int64_t *)0x0) || (*argument1 == 0)) {
    return (1);
  }
  return 0;
}
}   // namespace f4m_1420b3730

// @f4 0x1420b3750
namespace f4m_1420b3750 {
struct Object_1420b3750
{
    float left;    
    float top;     
    float right;   
    float bottom;  
};

bool FUN_1420b3750(const Object_1420b3750* rect)
{
    if (rect->left >= rect->right || rect->top >= rect->bottom)
        return true;
    return false;
}
}   // namespace f4m_1420b3750

// @f4 0x1420b3770
namespace f4m_1420b3770 {
struct Object;
struct Object2;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};


bool FUN_1420b3770(Object* apArg1)
{
    return (apArg1->m0->m20 == 0);
}
}   // namespace f4m_1420b3770

// @f4 0x1420b3780
namespace f4m_1420b3780 {
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool FUN_1420b3780()
{
    return false;
}
}   // namespace f4m_1420b3780

// @f4 0x1420b3790
namespace f4m_1420b3790 {
bool FUN_1420b3790(uint64_t *argument1)
{
  return (*(uint64_t *)(*argument1 & 0xfffffffffffffffc) & 0x7fffffffffffffff) == 0;
}
}   // namespace f4m_1420b3790

// @f4 0x1420b37b0
namespace f4m_1420b37b0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
};


bool FUN_1420b37b0(Object* apArg1)
{
    return (apArg1->m8 == 0);
}
}   // namespace f4m_1420b37b0

// @f4 0x1420b37c0
namespace f4m_1420b37c0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x30];
    Object2* m30; // +0x30
    uint8_t pad38[0x10];
    void* m48; // +0x48
};

struct Object2
{
    void* m0; // +0x0
};


uint8_t FUN_1420b37c0(Object* apArg1)
{
    if (apArg1->m30 != 0)
    {
        if (apArg1->m30->m0 != 0)
        {
            return 0;
        }
    }
    return (apArg1->m48 == 0);
}
}   // namespace f4m_1420b37c0

// @f4 0x1420b37e0
namespace f4m_1420b37e0 {
extern unsigned char DAT_143866608;

int FUN_1420b37e0()
{
    return DAT_143866608;
}
}   // namespace f4m_1420b37e0

// @f4 0x1420b37f0
namespace f4m_1420b37f0 {
struct Record_1420b37f0
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 unk20;
    unsigned char value;
};
unsigned char FUN_1420b37f0(const Record_1420b37f0* record)
{
    return record->value;
}
}   // namespace f4m_1420b37f0

// @f4 0x1420b3800
namespace f4m_1420b3800 {
struct UnkObject_1420b3800 {
    uint8_t unk00[0xb8];
    uint32_t flags;   
};

bool FUN_1420b3800(UnkObject_1420b3800* obj)
{
    return (obj->flags >> 4) & 1;
}
}   // namespace f4m_1420b3800

// @f4 0x1420b3810
namespace f4m_1420b3810 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace Scaleform {
namespace GFx {
namespace AS3 {

class Slots
{
public:
    uint64_t unknown000;
    uint8_t unknown008[0x10];
    uint64_t unknown018;

    struct CIterator
    {
        uint32_t Ind;
        uint8_t unknown004[4];
        const Slots* Parent;
    };
};

}
}
}

bool FUN_1420b3810(const Scaleform::GFx::AS3::Slots::CIterator* object)
{
    const Scaleform::GFx::AS3::Slots* parent = object->Parent;
    uint32_t index = object->Ind;
    uint64_t end = parent->unknown018 + parent->unknown000;
    return (uint64_t)index >= end;
}
}   // namespace f4m_1420b3810

// @f4 0x1420b3830
namespace f4m_1420b3830 {
struct Inner
{
    uint8_t unknown000[8];
    int64_t unknown008;
};

struct Middle
{
    Inner* inner;
};

struct Outer
{
    Middle* middle;
    int64_t unknown008;
};

bool FUN_1420b3830(Outer* object)
{
    Middle* middle = object->middle;
    return middle == nullptr ||
           middle->inner == nullptr ||
           object->unknown008 > middle->inner->unknown008;
}
}   // namespace f4m_1420b3830

// @f4 0x1420b3850
namespace f4m_1420b3850 {
struct Inner
{
    uint8_t unknown000[8];
    int64_t unknown008;
};

struct Middle
{
    Inner* inner;
};

struct Outer
{
    Middle* middle;
    int64_t unknown008;
};

bool FUN_1420b3850(Outer* object)
{
    Middle* middle = object->middle;
    return middle == nullptr ||
           middle->inner == nullptr ||
           object->unknown008 > middle->inner->unknown008;
}
}   // namespace f4m_1420b3850

// @f4 0x1420b3870
namespace f4m_1420b3870 {
struct Inner
{
    uint8_t unknown000[8];
    int64_t unknown008;
};

struct Middle
{
    Inner* inner;
};

struct Outer
{
    Middle* middle;
    int64_t unknown008;
};

bool FUN_1420b3870(Outer* object)
{
    Middle* middle = object->middle;
    return middle == nullptr ||
           middle->inner == nullptr ||
           object->unknown008 > middle->inner->unknown008;
}
}   // namespace f4m_1420b3870

// @f4 0x1420b3890
namespace f4m_1420b3890 {
struct Inner
{
    uint8_t unknown000[8];
    int64_t unknown008;
};

struct Middle
{
    Inner* inner;
};

struct Outer
{
    Middle* middle;
    int64_t unknown008;
};

bool FUN_1420b3890(Outer* object)
{
    Middle* middle = object->middle;
    return middle == nullptr ||
           middle->inner == nullptr ||
           object->unknown008 > middle->inner->unknown008;
}
}   // namespace f4m_1420b3890

// @f4 0x1420b38b0
namespace f4m_1420b38b0 {
struct Inner
{
    uint8_t unknown000[8];
    int64_t unknown008;
};

struct Middle
{
    Inner* inner;
};

struct Outer
{
    Middle* middle;
    int64_t unknown008;
};

bool FUN_1420b38b0(Outer* object)
{
    Middle* middle = object->middle;
    return middle == nullptr ||
           middle->inner == nullptr ||
           object->unknown008 > middle->inner->unknown008;
}
}   // namespace f4m_1420b38b0

// @f4 0x1420b38d0
namespace f4m_1420b38d0 {
struct Inner
{
    uint8_t unknown000[8];
    int64_t unknown008;
};

struct Middle
{
    Inner* inner;
};

struct Outer
{
    Middle* middle;
    int64_t unknown008;
};

bool FUN_1420b38d0(Outer* object)
{
    Middle* middle = object->middle;
    return middle == nullptr ||
           middle->inner == nullptr ||
           object->unknown008 > middle->inner->unknown008;
}
}   // namespace f4m_1420b38d0

// @f4 0x1420b38f0
namespace f4m_1420b38f0 {
struct Inner
{
    uint8_t unknown000[8];
    int64_t unknown008;
};

struct Middle
{
    Inner* inner;
};

struct Outer
{
    Middle* middle;
    int64_t unknown008;
};

bool FUN_1420b38f0(Outer* object)
{
    Middle* middle = object->middle;
    return middle == nullptr ||
           middle->inner == nullptr ||
           object->unknown008 > middle->inner->unknown008;
}
}   // namespace f4m_1420b38f0

// @f4 0x1420b3910
namespace f4m_1420b3910 {
struct Inner
{
    uint8_t unknown000[8];
    int64_t unknown008;
};

struct Middle
{
    Inner* inner;
};

struct Outer
{
    Middle* middle;
    int64_t unknown008;
};

bool FUN_1420b3910(Outer* object)
{
    Middle* middle = object->middle;
    return middle == nullptr ||
           middle->inner == nullptr ||
           object->unknown008 > middle->inner->unknown008;
}
}   // namespace f4m_1420b3910

// @f4 0x1420b3930
namespace f4m_1420b3930 {
struct Inner
{
    uint8_t unknown000[8];
    int64_t unknown008;
};

struct Middle
{
    Inner* inner;
};

struct Outer
{
    Middle* middle;
    int64_t unknown008;
};

bool FUN_1420b3930(Outer* object)
{
    Middle* middle = object->middle;
    return middle == nullptr ||
           middle->inner == nullptr ||
           object->unknown008 > middle->inner->unknown008;
}
}   // namespace f4m_1420b3930

// @f4 0x1420b3950
namespace f4m_1420b3950 {
struct Inner
{
    uint8_t unknown000[8];
    int64_t unknown008;
};

struct Middle
{
    Inner* inner;
};

struct Outer
{
    Middle* middle;
    int64_t unknown008;
};

bool FUN_1420b3950(Outer* object)
{
    Middle* middle = object->middle;
    return middle == nullptr ||
           middle->inner == nullptr ||
           object->unknown008 > middle->inner->unknown008;
}
}   // namespace f4m_1420b3950

// @f4 0x1420b3970
namespace f4m_1420b3970 {
struct Object;

struct Object
{
    void* m0; // +0x0
};


bool FUN_1420b3970(Object* apArg1)
{
    return ((unsigned __int64)apArg1->m0 == -1);
}
}   // namespace f4m_1420b3970

// @f4 0x1420b3980
namespace f4m_1420b3980 {
struct Object;

struct Object
{
    void* m0; // +0x0
};


bool FUN_1420b3980(Object* apArg1)
{
    return ((unsigned __int64)apArg1->m0 == -1);
}
}   // namespace f4m_1420b3980

// @f4 0x1420b3990
namespace f4m_1420b3990 {
struct Object;

struct Object
{
    void* m0; // +0x0
};


bool FUN_1420b3990(Object* apArg1)
{
    return ((unsigned __int64)apArg1->m0 == -1);
}
}   // namespace f4m_1420b3990

// @f4 0x1420b39a0
namespace f4m_1420b39a0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};


bool FUN_1420b39a0(Object* apArg1)
{
    return ((unsigned __int64)apArg1->m0 == -1);
}
}   // namespace f4m_1420b39a0

// @f4 0x1420b39b0
namespace f4m_1420b39b0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};


bool FUN_1420b39b0(Object* apArg1)
{
    return ((unsigned __int64)apArg1->m0 == -1);
}
}   // namespace f4m_1420b39b0

// @f4 0x1420b39c0
namespace f4m_1420b39c0 {
struct Object;

struct Object
{
    unsigned char m0; // +0x0
};


bool FUN_1420b39c0(Object* apArg1)
{
    return (apArg1->m0 == 0);
}
}   // namespace f4m_1420b39c0

// @f4 0x1420b39d0
namespace f4m_1420b39d0 {
struct Object;

struct Object
{
    uint8_t pad0[0xa8];
    unsigned char ma8; // +0xa8
};


int FUN_1420b39d0(Object* apArg1)
{
    return apArg1->ma8;
}
}   // namespace f4m_1420b39d0

// @f4 0x1420b39e0
namespace f4m_1420b39e0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};

struct Object2
{
    uint8_t pad0[0x90];
    unsigned int m90; // +0x90
};


bool FUN_1420b39e0(Object2* apArg1, Object* apArg2)
{
    return (((unsigned int)(apArg2->m8 & 3)) > apArg1->m90);
}
}   // namespace f4m_1420b39e0

// @f4 0x1420b3a00
namespace f4m_1420b3a00 {
// src: PC_PDB_2019 0x1420b3a00
//
// Reports whether the class traits are marked final.

namespace Scaleform {
    namespace GFx {
        namespace AS3 {
            class Traits {
            public:
                unsigned char pad_0000[0x70];
                unsigned __int64 Flags;   // +0x70

                bool IsFinal() const;
            };
        }
    }
}

bool Scaleform::GFx::AS3::Traits::IsFinal() const
{
    return ((Flags >> 6) & 1) != 0;
}
}   // namespace f4m_1420b3a00

// @f4 0x1420b3a10
namespace f4m_1420b3a10 {
struct Inner_1420b3a10 {
    uint32_t flags;  
};

struct Outer_1420b3a10 {
    Inner_1420b3a10* inner;  
};

uint32_t FUN_1420b3a10(Outer_1420b3a10* obj)
{
    return (obj->inner->flags >> 3) & 1;
}
}   // namespace f4m_1420b3a10

// @f4 0x1420b3a20
namespace f4m_1420b3a20 {
struct FlagsObject_1420b3a20 {
    uint32_t flags;  
};

bool FUN_1420b3a20(FlagsObject_1420b3a20* obj)
{
    return (obj->flags >> 3) & 1;
}
}   // namespace f4m_1420b3a20

// @f4 0x1420b3a30
namespace f4m_1420b3a30 {
struct UnkObject_1420b3a30 {
    uint8_t unk00[0x30];
    uint8_t flags;                  
};

uint32_t FUN_1420b3a30(const UnkObject_1420b3a30* obj)
{
    return (obj->flags >> 1) & 1;
}
}   // namespace f4m_1420b3a30

// @f4 0x1420b3a40
namespace f4m_1420b3a40 {
struct Obj;

struct Inner
{
    char pad[0xc8];
    Obj* pTarget;      // 0xc8
};

struct Obj
{
    char pad[0x70];
    uint8_t flags;      // 0x70
};

struct Holder
{
    char pad[0x200];
    Inner* pFirst;      // 0x200
    Inner* pSecond;     // 0x208

    bool FUN_1420b3a40(Obj* p);
};

bool Holder::FUN_1420b3a40(Obj* p)
{
    if ((uint8_t)(~(p->flags >> 5)) & 1)
    {
        bool found = false;
        if (p == pFirst->pTarget)
            found = true;
        else if (p == pSecond->pTarget)
            found = true;
        return found;
    }
    bool match = false;
    if (p == (Obj*)pFirst)
        match = true;
    else if (p == (Obj*)pSecond)
        match = true;
    return match;
}
}   // namespace f4m_1420b3a40

// @f4 0x1420b3aa0
namespace f4m_1420b3aa0 {
struct Owner_1420b3aa0
{
    uint8_t unk000[0x200];   
    void* first;             
    void* second;            
};

bool FUN_1420b3aa0(Owner_1420b3aa0* owner, void* value)
{
    bool result = false;
    if (value == owner->first)
        return true;
    if (value == owner->second)
        result = true;
    return result;
}
}   // namespace f4m_1420b3aa0

// @f4 0x1420b3ad0
namespace f4m_1420b3ad0 {
struct Object_1420b3ad0 {
    uint64_t unk00[0x19];
    void* key;
};

struct Owner_1420b3ad0 {
    uint64_t unk00[0x40];
    Object_1420b3ad0* first;
    Object_1420b3ad0* second;
};

bool FUN_1420b3ad0(Owner_1420b3ad0* owner, void* key)
{
    bool result = false;
    if (key == owner->first->key)
        return true;
    if (key == owner->second->key)
        result = true;
    return result;
}
}   // namespace f4m_1420b3ad0

// @f4 0x1420b3b10
namespace f4m_1420b3b10 {
struct Object;

struct Object
{
    uint8_t pad0[0xd4];
    unsigned short md4; // +0xd4
};


bool FUN_1420b3b10(Object* apArg1, int apArg2)
{
    return ((apArg2 & apArg1->md4) != 0);
}
}   // namespace f4m_1420b3b10

// @f4 0x1420b3b20
namespace f4m_1420b3b20 {
// Constant affirmative answer for the interior-cell world location query.
bool FUN_1420b3b20()
{
    return true;
}
}   // namespace f4m_1420b3b20

// @f4 0x1420b3b24
namespace f4m_1420b3b24 {
struct ThunkPrimaryBase_1420b3b24 {
    virtual ~ThunkPrimaryBase_1420b3b24();
    virtual void FUN_1420b3b20();
    char pad[0x8];
};

struct ThunkSecondaryBase_1420b3b24 {
    virtual void FUN_1420b3b20();
};

class ThunkOwner_1420b3b24 : public ThunkPrimaryBase_1420b3b24, public ThunkSecondaryBase_1420b3b24 {
public:
    // src: REASONED 0x1420b3b24
    virtual void FUN_1420b3b20();
};

template <class T>
void InstantiateVtable_1420b3b24() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_1420b3b24<ThunkOwner_1420b3b24>();
}   // namespace f4m_1420b3b24

// @f4 0x1420b3b30
namespace f4m_1420b3b30 {
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool FUN_1420b3b30()
{
    return false;
}
}   // namespace f4m_1420b3b30

// @f4 0x1420b3b34
namespace f4m_1420b3b34 {
// src: reasoned from the secondary interface adjustment at 0x1420b3b34
namespace Scaleform {
namespace GFx {
namespace AS3 {

struct PrimaryInterface
{
    virtual void FUN_1420b3b30() = 0;
    unsigned long RefCount;
};

struct SecondaryInterface
{
    virtual void FUN_1420b3b30() = 0;
};

// Both interfaces dispatch to the same override.
template <class Interface>
struct InterfaceOwner : PrimaryInterface, Interface
{
    InterfaceOwner() {}
    virtual void FUN_1420b3b30();
};

template InterfaceOwner<SecondaryInterface>::InterfaceOwner();

}
}
}
}   // namespace f4m_1420b3b34

// @f4 0x1420b3b40
namespace f4m_1420b3b40 {
// src: Scaleform GFx 4.3.28 public source (GPL-3), Src/GFx/AS3/AS3_AvmSprite.cpp (IsFocusEnabled).
// Vtable slots from the game's own calls: ActsAsButton is slot 12 ([vptr+0x60]), IsTabable slot 21 ([vptr+0xa8]).

struct AvmSprite {
    char pad_0x28[0x28];            // vptr sits at +0x0, so 0x28 more puts the flags at +0x30
    unsigned char Flags30;          // +0x30, bit 0 = button mode (the game's `test byte [rcx+0x30], 1`)

    virtual bool v00();
    virtual bool v01();
    virtual bool v02();
    virtual bool v03();
    virtual bool v04();
    virtual bool v05();
    virtual bool v06();
    virtual bool v07();
    virtual bool v08();
    virtual bool v09();
    virtual bool v10();
    virtual bool v11();
    virtual bool ActsAsButton() const;      // slot 12
    virtual bool v13();
    virtual bool v14();
    virtual bool v15();
    virtual bool v16();
    virtual bool v17();
    virtual bool v18();
    virtual bool v19();
    virtual bool v20();
    virtual bool IsTabable() const;         // slot 21

    bool IsButtonMode() const { return (Flags30 & 1) != 0; }

    bool IsFocusEnabled(int fmt) const;
};

bool AvmSprite::IsFocusEnabled(int fmt) const
{
    switch (fmt)
    {
    case 3:  return true;                       // GFx_FocusMovedByAS
    case 1:  return IsButtonMode() || IsTabable();   // GFx_FocusMovedByMouse
    default: ;
    }
    return ActsAsButton();
}
}   // namespace f4m_1420b3b40

// @f4 0x1420b3b84
namespace f4m_1420b3b84 {
namespace Scaleform {
namespace GFx {
enum FocusMovedType { FMT_None = 0 };
namespace AS3 {

struct AvmSpritePrimaryBase_1420b3b84 {
    virtual ~AvmSpritePrimaryBase_1420b3b84();
    virtual bool IsFocusEnabled(Scaleform::GFx::FocusMovedType fmt) const;
    char pad[0x8];
};

struct AvmSpriteSecondaryBase_1420b3b84 {
    virtual bool IsFocusEnabled(Scaleform::GFx::FocusMovedType fmt) const;
};

class AvmSprite : public AvmSpritePrimaryBase_1420b3b84, public AvmSpriteSecondaryBase_1420b3b84 {
public:
    // src: RTTI 0x1420b3b84
    virtual bool IsFocusEnabled(Scaleform::GFx::FocusMovedType fmt) const;
};

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

template <class T>
void InstantiateVtable_1420b3b84() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_1420b3b84<Scaleform::GFx::AS3::AvmSprite>();
}   // namespace f4m_1420b3b84

// @f4 0x1420b3b90
namespace f4m_1420b3b90 {
// src: PC_PDB_2019 0x1420b3b90
// The focus query forwards to AvmSprite through a secondary base.
namespace Scaleform {
namespace GFx {
enum FocusMovedType : int;

namespace AS3 {
// src: reasoned from the base adjustment and the focus query
struct SpriteBinding
{
    virtual bool IsFocusEnabled(FocusMovedType movedType) const = 0;
    void* displayObject;
    void* scriptObject;
};

struct FocusInterface
{
    virtual bool IsFocusEnabled(FocusMovedType movedType) const = 0;
};

class AvmSprite : public SpriteBinding, public FocusInterface
{
public:
    template <class T>
    AvmSprite(T* display, void* script)
    {
        displayObject = display;
        scriptObject = script;
    }
    virtual bool IsFocusEnabled(FocusMovedType movedType) const;
};

// Instantiate the binding constructor to emit the secondary focus override.
template AvmSprite::AvmSprite(void*, void*);
}
}
}
}   // namespace f4m_1420b3b90

// @f4 0x1420b3ba0
namespace f4m_1420b3ba0 {
extern uint64_t FUN_142295830(uint64_t);

bool FUN_1420b3ba0(int64_t argument1,int argument2)
{
  char value1;

  if (argument2 == 2) {
    value1 = (char)FUN_142295830((uint64_t)(*(uint64_t *)(argument1 + -0x20)));
    return value1 == '\0';
  }
  return true;
}
}   // namespace f4m_1420b3ba0

// @f4 0x1420b3bc4
namespace f4m_1420b3bc4 {
namespace Scaleform {
namespace GFx {
enum FocusMovedType { FMT_None = 0 };
namespace AS3 {

struct AvmTextFieldPrimaryBase_1420b3bc4 {
    virtual ~AvmTextFieldPrimaryBase_1420b3bc4();
    virtual bool IsFocusEnabled(Scaleform::GFx::FocusMovedType fmt) const;
    char pad[0x8];
};

struct AvmTextFieldSecondaryBase_1420b3bc4 {
    virtual bool IsFocusEnabled(Scaleform::GFx::FocusMovedType fmt) const;
};

class AvmTextField : public AvmTextFieldPrimaryBase_1420b3bc4, public AvmTextFieldSecondaryBase_1420b3bc4 {
public:
    // src: RTTI 0x1420b3bc4
    virtual bool IsFocusEnabled(Scaleform::GFx::FocusMovedType fmt) const;
};

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

template <class T>
void InstantiateVtable_1420b3bc4() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_1420b3bc4<Scaleform::GFx::AS3::AvmTextField>();
}   // namespace f4m_1420b3bc4

// @f4 0x1420b3bd0
namespace f4m_1420b3bd0 {
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool FUN_1420b3bd0()
{
    return false;
}
}   // namespace f4m_1420b3bd0

// @f4 0x1420b3be0
namespace f4m_1420b3be0 {
namespace Scaleform
{
namespace Render
{
namespace Text
{

class TextFormat
{
public:
    bool IsFontHandleSet() const;
};

enum
{
    PresentFontHandle = 0x0800
};

// src: PC_PDB_2019 0x1420b3be0
bool TextFormat::IsFontHandleSet() const
{
    return (*reinterpret_cast<const unsigned short*>(reinterpret_cast<const char*>(this) + 0x4a) & PresentFontHandle) != 0;
}

}
}
}
}   // namespace f4m_1420b3be0

// @f4 0x1420b3bf0
namespace f4m_1420b3bf0 {
// A property reference resolves when its value carries a type tag and the
// tagged pointer in the reference is neither a null nor a sentinel value.
// src: PC_PDB_2019 0x1420b3bf0
namespace Scaleform { namespace GFx { namespace AS3 {

class SlotInfo;
class Object;

class Value
{
public:
	uint32_t Type;      // 0x00
	uint32_t Pad04;     // 0x04
	uint64_t Data08;    // 0x08
	uint64_t Data10;    // 0x10
	uint64_t Data18;    // 0x18
};

class PropRef
{
public:
	union
	{
		const SlotInfo* pSI;      // 0x00
		Value*          pValue;   // 0x00
		Object*         pObject;  // 0x00
	};
	uint64_t SlotIndex;           // 0x08
	Value    This;                // 0x10

	bool IsFound() const;
};

bool PropRef::IsFound() const
{
	return (This.Type & 0x1f) != 0
		&& (!((uint8_t)(uintptr_t)pSI & 1) || ((uintptr_t)pSI & ~(uintptr_t)1) != 0)
		&& (!((uint8_t)((uintptr_t)pSI >> 1) & 1) || ((uintptr_t)pSI & ~(uintptr_t)2) != 0);
}

}}}
}   // namespace f4m_1420b3bf0

// @f4 0x1420b3c20
namespace f4m_1420b3c20 {
struct Object;

struct Object
{
    int m0; // +0x0
};


bool FUN_1420b3c20(Object* apArg1)
{
    return ((apArg1->m0 & 0x1f) == 0xe);
}
}   // namespace f4m_1420b3c20

// @f4 0x1420b3c30
namespace f4m_1420b3c30 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class Value {
public:
    enum KindType {
        K_Undefined = 0,
        K_Null,
        K_Boolean,
        K_Integer,
        K_Number,
        K_String,
        K_Object,
        K_MovieClip,
        K_Function = 14
    };

    static bool IsFunction(KindType k);
};

// src: PC_PDB_2019 0x1420b3c30
bool Value::IsFunction(KindType k)
{
    return k == K_Function;
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1420b3c30

// @f4 0x1420b3c40
namespace f4m_1420b3c40 {
// src: PC_PDB_2019 0x1420b3c40
// The helper has no name in the development build's symbols; it tests the
// five-bit kind stored in the first word of the argument.

extern "C" bool FUN_1420b3c40(const int* value)
{
    return (*value & 0x1F) > 0x0A;
}
}   // namespace f4m_1420b3c40

// @f4 0x1420b3c50
namespace f4m_1420b3c50 {
bool FUN_1420b3c50(const uint32_t* value)
{
    int field = (int)(*value << 17) >> 27;
    return field == 12 || field == 14;
}
}   // namespace f4m_1420b3c50

// @f4 0x1420b3c70
namespace f4m_1420b3c70 {
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool FUN_1420b3c70()
{
    return false;
}
}   // namespace f4m_1420b3c70

// @f4 0x1420b3c80
namespace f4m_1420b3c80 {
struct UnkObject_1420b3c80 {
    uint8_t unk00[0xfc];
    uint32_t flags;   
};

uint32_t FUN_1420b3c80(UnkObject_1420b3c80* obj)
{
    return (obj->flags >> 1) & 1;
}
}   // namespace f4m_1420b3c80

// @f4 0x1420b3c90
namespace f4m_1420b3c90 {
struct UnkObject_1420b3c90 {
    uint8_t unk00[0x94];
    uint8_t flags;                  
};

uint32_t FUN_1420b3c90(const UnkObject_1420b3c90* obj)
{
    return (obj->flags >> 2) & 1;
}
}   // namespace f4m_1420b3c90

// @f4 0x1420b3ca0
namespace f4m_1420b3ca0 {
struct Object;

struct Object
{
    uint8_t pad0[0x28];
    int m28; // +0x28
};


bool FUN_1420b3ca0(Object* apArg1)
{
    return (apArg1->m28 > 0);
}
}   // namespace f4m_1420b3ca0

// @f4 0x1420b3cb0
namespace f4m_1420b3cb0 {
struct Object;

struct Object
{
    uint8_t pad0[0x23];
    unsigned char m23; // +0x23
};


int FUN_1420b3cb0(Object* apArg1)
{
    return apArg1->m23 & 1;
}
}   // namespace f4m_1420b3cb0

// @f4 0x1420b3cc0
namespace f4m_1420b3cc0 {
struct Holder {
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    int unk10;
    int unk14;
    int unk18;
    int unk1C;
    int unk20;
};

unsigned int FUN_1420b3cc0(Holder* p) { return (unsigned int)p->unk20 >> 31; }
}   // namespace f4m_1420b3cc0

// @f4 0x1420b3cd0
namespace f4m_1420b3cd0 {
bool FUN_1420b3cd0(int64_t argument1,uint32_t argument2)
{
  return ((*(uint32_t *)(argument1 + 0x20) >> 0x1c) & 7) == argument2;
}
}   // namespace f4m_1420b3cd0

// @f4 0x1420b3cf0
namespace f4m_1420b3cf0 {
namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace TR {

class State;

// Stand-in for the TR::Block class (size 48). The two leading pointers are
// the embedded ListNode<Block> links at offset 0; the 1-bit IsInitialized
// flag lives in the dword at offset 16.
class Block {
public:
    Block* pPrev;                            // +0x00
    Block* pNext;                            // +0x08
    unsigned long IsInitialized : 1;         // +0x10
    unsigned long : 31;
    unsigned long Type;                      // +0x14
    State* pState;                           // +0x18
    unsigned __int64 From;                   // +0x20
    unsigned __int64 CurOpStackSize;         // +0x28

    bool IsInitializedBlock() const;
};

} // namespace TR
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

// src: PC_PDB_2019 0x1420b3cf0
bool Scaleform::GFx::AS3::TR::Block::IsInitializedBlock() const
{
    return IsInitialized != 0;
}
}   // namespace f4m_1420b3cf0

// @f4 0x1420b3d00
namespace f4m_1420b3d00 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};


bool FUN_1420b3d00(Object* apArg1)
{
    return (apArg1->m8 != 0);
}
}   // namespace f4m_1420b3d00

// @f4 0x1420b3d10
namespace f4m_1420b3d10 {
// src: PC_PDB_2019 0x1420b3d10
//
// Reports whether the instance-based-name flag is set on this display object.

namespace Scaleform {
    namespace GFx {
        class DisplayObject {
        public:
            unsigned char pad_0000[0x88];
            unsigned short Flags;   // +0x88

            bool IsInstanceBasedNameFlagSet() const;
        };
    }
}

bool Scaleform::GFx::DisplayObject::IsInstanceBasedNameFlagSet() const
{
    return (Flags >> 1) & 1;
}
}   // namespace f4m_1420b3d10

// @f4 0x1420b3d20
namespace f4m_1420b3d20 {
namespace Scaleform {

class StringDataPtr {
public:
    const char* pString;
    unsigned __int64 Length;
};

namespace GFx { namespace AS3 {

class VMAppDomain;

class RefCount {
public:
    int count;
};

class IRelease {
public:
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void f6();
    virtual void f7();
    virtual void f8();
    virtual void f9();
    virtual void f10();
    virtual void f11();
    virtual void Release(RefCount*);
};
extern "C" {
    extern void* DAT_146577eb0;
    void FUN_1420c6890(void*);
}

class Value {
public:
    unsigned int Flags;
    unsigned int pad04;
    unsigned __int64 Bonus;
    union VU {
        int SInt;
        unsigned int UInt;
        void* Ptr;
        unsigned __int64 q[2];
    } value;

    __forceinline void AddRef() {}
    __forceinline void Release()
    {
        unsigned int flags = Flags;
        if ((int)(flags & 0x1f) > 9) {
            unsigned int shifted = flags >> 9;
            bool isRef = (shifted & 1) != 0;
            if (isRef) {
                RefCount* ref = reinterpret_cast<RefCount*>(Bonus);
                if (--ref->count == 0)
                    reinterpret_cast<IRelease*>(DAT_146577eb0)->Release(ref);
                unsigned __int64 z = 0;
                unsigned int oldFlags = Flags;
                unsigned int newFlags = oldFlags & 0xfffffde0;
                Bonus = z;
                value.Ptr = reinterpret_cast<void*>(z);
                Flags = newFlags;
                value.q[1] = z;
            } else {
                FUN_1420c6890(this);
            }
        }
    }
};

template <class T> class SPtr;

template <unsigned int N> class RefCountBaseGC {
public:
    void* vtbl_;
    char pad_[0x20 - 8];
    unsigned int refCount_;
private:
    friend class SPtr<RefCountBaseGC<N> >;
    void ReleaseInternal() const throw();
};

class VM;

template <class T> class SPtr {
public:
    T* pObject;
    ~SPtr() throw() {
        T* p = pObject;
        if (!p) return;
        if ((size_t)p & 1) return;
        if (p->refCount_ & 0x3fffff) {
            --p->refCount_;
            p->ReleaseInternal();
        }
    }
};

class Multiname {
public:
    unsigned int Kind;
    unsigned int pad04;
    SPtr<RefCountBaseGC<328> > Obj;
    Value Name;
    Multiname(const VM&, const StringDataPtr&) throw();
    ~Multiname() throw() {}
};

namespace ClassTraits {
class Traits {
public:
    bool IsOfType(const Traits&) const;
};
}

class VM {
public:
    char pad0[0x1a0];
    VMAppDomain* pAppDomain;
    const ClassTraits::Traits* Resolve2ClassTraits(const Multiname&, VMAppDomain&);
};

class TraitsHolder {
public:
    char pad0[0x28];
    ClassTraits::Traits* pTraits;
};

class Object {
public:
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void f6();
    virtual void f7();
    virtual void f8();
    virtual void f9();
    virtual void EnsureTraits();
    char pad0[0x80];
    TraitsHolder* pTraits;
};
struct VMContainer {
    char pad0[0x48];
    VM* pVM;
};

struct MovieRoot {
    char pad0[0x18];
    VMContainer* pVMContainer;
};

struct ObjectData {
    char pad0[0x28];
    Object* pObject;
};

} } }

namespace Scaleform { namespace GFx { namespace Value {

class ObjectInterface {
public:
    void* pBase;
    Scaleform::GFx::AS3::MovieRoot* pMovieRoot;
    bool IsInstanceOf(void* pdata, char const* className) const throw();
};

// src: PC_PDB_2019 0x1420b3d20
bool ObjectInterface::IsInstanceOf(void* pdata, char const* className) const throw()
{
    Scaleform::GFx::AS3::MovieRoot* root = pMovieRoot;
    Scaleform::GFx::AS3::VMContainer* container = root->pVMContainer;
    Scaleform::StringDataPtr name;
    name.pString = className;
    Scaleform::GFx::AS3::VM* vm = container->pVM;
    name.Length = className ? strlen(className) : 0;
    Scaleform::GFx::AS3::Multiname mn(*vm, name);
    const Scaleform::GFx::AS3::ClassTraits::Traits* found =
        vm->Resolve2ClassTraits(mn, *vm->pAppDomain);
    bool result;
    if (!found) goto zero_result;
    {
        Scaleform::GFx::AS3::ObjectData* data =
            reinterpret_cast<Scaleform::GFx::AS3::ObjectData*>(pdata);
        Scaleform::GFx::AS3::Object* object = data->pObject;
        if (!object->pTraits) object->EnsureTraits();
        if (!object->pTraits->pTraits->IsOfType(*found)) goto zero_result;
        result = true;
        goto result_done;
    }
zero_result:
    result = false;
result_done:
    mn.Name.Release();
    return result;
}

} } }
}   // namespace f4m_1420b3d20

// @f4 0x1420b3e70
namespace f4m_1420b3e70 {
// src: PC_PDB_2019 0x1420b3e70
// An AS3 type is an int when it lives in the default package and its name is "int".

namespace Scaleform
{
namespace GFx
{
namespace AS3
{

extern const char DAT_142c4c124[];

struct TypeInfo
{
	unsigned long Flags;                // 0x00
	unsigned short InstanceSize;        // 0x04
	unsigned short ClassMethodNum;      // 0x06
	unsigned short ClassMemberNum;      // 0x08
	unsigned short InstanceMethodNum;   // 0x0a
	unsigned short InstanceMemberNum;   // 0x0c
	const char* Name;                   // 0x10
	const char* PkgName;                // 0x18
	const TypeInfo* Parent;             // 0x20
	const TypeInfo** Implements;        // 0x28

	bool IsInt() const;
};

bool TypeInfo::IsInt() const
{
	if (PkgName != 0 && PkgName[0] != 0)
		return false;

	unsigned __int64 index = 0;
	do
	{
		char c = Name[index];
		index++;
		if (c != DAT_142c4c124[index - 1])
			return false;
	} while (index != 4);

	return true;
}

}
}
}
}   // namespace f4m_1420b3e70

// @f4 0x1420b3eb0
namespace f4m_1420b3eb0 {
// Scaleform::GFx::AS3::Value: a 32-byte tagged value. The low five bits of Flags hold its kind.
namespace Scaleform { namespace GFx { namespace AS3 {

class Value
{
public:
    enum Type
    {
        VT_Undefined = 0,
        VT_Null      = 1,
        VT_Int       = 2,
        VT_UInt      = 3
    };

    static const unsigned TypeMask = 0x1F;

    unsigned long   Flags;
    unsigned long   Unused;
    unsigned __int64 Bonus;
    unsigned __int64 ValueLo;
    unsigned __int64 ValueHi;

    Type GetType() const { return (Type)(Flags & TypeMask); }

    bool IsInt() const;
};

// src: PC_PDB_2019 0x1420b3eb0
bool Value::IsInt() const
{
    Type kind = GetType();
    return kind >= VT_Int && kind <= VT_UInt;
}

}}}
}   // namespace f4m_1420b3eb0

// @f4 0x1420b3ec0
namespace f4m_1420b3ec0 {
bool FUN_1420b3ec0(uint32_t value)
{
    return value - 2 <= 1;
}
}   // namespace f4m_1420b3ec0

// @f4 0x1420b3ed0
namespace f4m_1420b3ed0 {
struct UnkObject_1420b3ed0 {
    uint8_t unk00[0x6a];
    uint16_t flags;                 
};

uint32_t FUN_1420b3ed0(const UnkObject_1420b3ed0* obj)
{
    return (obj->flags >> 7) & 1;
}
}   // namespace f4m_1420b3ed0

// @f4 0x1420b3ee0
namespace f4m_1420b3ee0 {
namespace Scaleform { namespace GFx { namespace AS3 {

class Traits {
    __int64 unk00;
    __int64 unk08;
    __int64 unk10;
    __int64 unk18;
    __int64 unk20;
    __int64 unk28;
    __int64 unk30;
    __int64 unk38;
    __int64 unk40;
    __int64 unk48;
    __int64 unk50;
    __int64 unk58;
    __int64 unk60;
    __int64 unk68;
    unsigned __int64 Flags;
public:
    bool IsInterface() const;
};

// src: PC_PDB_2019 0x1420b3ee0
bool Traits::IsInterface() const {
    return ((Flags >> 2) & 1) != 0;
}

} } }
}   // namespace f4m_1420b3ee0

// @f4 0x1420b3ef0
namespace f4m_1420b3ef0 {
// src: PC_PDB_2019 0x1420b3ef0
// Scaleform::GFx::AS3::TypeInfo::IsInterface
// Reports whether the interface flag is set in the type's flags.

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
    struct TypeInfo
    {
        unsigned long Flags;               // 0x00
        unsigned short InstanceSize;       // 0x04
        unsigned short ClassMethodNum;     // 0x06
        unsigned short ClassMemberNum;     // 0x08
        unsigned short InstanceMethodNum;  // 0x0a
        unsigned short InstanceMemberNum;  // 0x0c
        const char* Name;                  // 0x10
        const char* PkgName;               // 0x18
        const TypeInfo* Parent;            // 0x20
        const TypeInfo** Implements;       // 0x28

        bool IsInterface() const;
    };
}
}
}

bool Scaleform::GFx::AS3::TypeInfo::IsInterface() const
{
    return (Flags >> 4) & 1;
}
}   // namespace f4m_1420b3ef0

// @f4 0x1420b3f00
namespace f4m_1420b3f00 {
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool FUN_1420b3f00()
{
    return false;
}
}   // namespace f4m_1420b3f00

// @f4 0x1420b3f10
namespace f4m_1420b3f10 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x18];
    Object2* m18; // +0x18
};

struct Object2
{
    uint8_t pad0[0x38];
    void* m38; // +0x38
};


bool FUN_1420b3f10(Object* apArg1)
{
    return (apArg1->m18->m38 == 0);
}
}   // namespace f4m_1420b3f10

// @f4 0x1420b3f20
namespace f4m_1420b3f20 {
namespace Scaleform {

namespace GFx {
namespace AS3 {

struct AvmSpritePrimaryBase_1420b3f20 {
    virtual ~AvmSpritePrimaryBase_1420b3f20();
    virtual bool IsLevelMovie() const;
    char pad[0x48];
};

struct AvmSpriteSecondaryBase_1420b3f20 {
    virtual bool IsLevelMovie() const;
};

class AvmSprite : public AvmSpritePrimaryBase_1420b3f20, public AvmSpriteSecondaryBase_1420b3f20 {
public:
    // src: RTTI 0x1420b3f20
    virtual bool IsLevelMovie() const;
};

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

template <class T>
void InstantiateVtable_1420b3f20() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_1420b3f20<Scaleform::GFx::AS3::AvmSprite>();
}   // namespace f4m_1420b3f20

// @f4 0x1420b3f30
namespace f4m_1420b3f30 {
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool FUN_1420b3f30()
{
    return false;
}
}   // namespace f4m_1420b3f30

// @f4 0x1420b3f40
namespace f4m_1420b3f40 {
// Constant affirmative answer for the interior-cell world location query.
bool FUN_1420b3f40()
{
    return true;
}
}   // namespace f4m_1420b3f40

// @f4 0x1420b3f50
namespace f4m_1420b3f50 {
struct UnkObject_1420b3f50 {
    uint8_t unk00[0x94];
    uint8_t flags;                  
};

uint32_t FUN_1420b3f50(const UnkObject_1420b3f50* obj)
{
    return (obj->flags >> 3) & 1;
}
}   // namespace f4m_1420b3f50

// @f4 0x1420b3f60
namespace f4m_1420b3f60 {
struct UnkObject_1420b3f60 {
    uint8_t unk00[0xb8];   
    uint32_t flags;        
};

uint32_t FUN_1420b3f60(UnkObject_1420b3f60* obj)
{
    return (obj->flags >> 22) & 1;
}
}   // namespace f4m_1420b3f60

// @f4 0x1420b3f70
namespace f4m_1420b3f70 {
// src: PC_PDB_2019 0x1420b3f70

namespace Scaleform
{
    namespace Render
    {
        class TreeNode
        {
        public:
            // The render-tree node data; its flag word sits at 0xa.
            class NodeData
            {
            public:
                bool IsMaskNode() const;

            private:
                uint8_t m_reserved[0xa];
                unsigned short Flags;
            };
        };

        // src: PC_PDB_2019 0x1420b3f70
        bool TreeNode::NodeData::IsMaskNode() const
        {
            return ((Flags >> 5) & 1) != 0;
        }
    }
}
}   // namespace f4m_1420b3f70

// @f4 0x1420b3f80
namespace f4m_1420b3f80 {
struct Node_1420b3f80;

struct ChunkHeader_1420b3f80
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    struct ChunkTable_1420b3f80* table;
};

struct ChunkTable_1420b3f80
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    Node_1420b3f80* slots[1];
};

struct Node_1420b3f80
{
    uint16_t unk00;
    uint16_t unk02;
    uint16_t unk04;
    uint16_t unk06;
    uint16_t unk08;
    uint16_t flags0a;
};

bool FUN_1420b3f80(Node_1420b3f80* node)
{
    uintptr_t address = (uintptr_t)node;
    ChunkHeader_1420b3f80* chunk = (ChunkHeader_1420b3f80*)(address & 0xfffffffffffff000);
    int64_t offset = (int64_t)(address - (uintptr_t)chunk - 0x38);
    int64_t index = offset / 56;
    Node_1420b3f80* entry = chunk->table->slots[(uint32_t)index];
    return ((entry->flags0a >> 5) & 1) != 0;
}
}   // namespace f4m_1420b3f80

// @f4 0x1420b3fd0
namespace f4m_1420b3fd0 {
bool FUN_1420b3fd0(void* apArg1)
{
    return ((unsigned __int64)apArg1 == -1);
}
}   // namespace f4m_1420b3fd0

// @f4 0x1420b3fe0
namespace f4m_1420b3fe0 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

class SlotInfo
{
public:
    uint32_t flags;
    bool IsMethod() const;
};

bool FUN_1420b3fe0(const SlotInfo* object)
{
    return (object->flags & 0x7c00) == 0x2c00;
}
}   // namespace f4m_1420b3fe0
