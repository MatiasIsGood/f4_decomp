// src/f4staging/f4blk_1420a0000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1420a7000
namespace f4m_1420a7000 {
namespace Scaleform {
namespace GFx {

struct ASStringNode {
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    int unk10;
    int unk14;
    int unk18;
    unsigned int HashFlags;
};

class ASStringNodeHolder {
public:
    ASStringNode* pNode;
};

class ASConstString : public ASStringNodeHolder {
public:
    unsigned int GetHashFlags() const;
};

// src: PC_PDB_2019 0x1420a7000
unsigned int ASConstString::GetHashFlags() const {
    return pNode->HashFlags;
}

} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1420a7000

// @f4 0x1420a7010
namespace f4m_1420a7010 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x18];
    Object2* m18; // +0x18
};

struct Object2
{
    uint8_t pad0[0x20];
    Object3* m20; // +0x20
};

struct Object3
{
    uint8_t pad0[0x10];
    Object4* m10; // +0x10
};

struct Object4
{
    uint8_t pad0[0x40];
    void* m40; // +0x40
};


void* FUN_1420a7010(Object* apArg1)
{
    return apArg1->m18->m20->m10->m40;
}
}   // namespace f4m_1420a7010

// @f4 0x1420a7030
namespace f4m_1420a7030 {
// Accessor for the callback object (RTTI: bnet::Callback<bnet_std::void_t,
// bnet::HttpResponseInfo>, virtual slot 3): returns the pointer held at offset 0x18.
class Unk142596440 {
public:
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* FUN_1420a7030();
};

void* Unk142596440::FUN_1420a7030() {
    return unk18;
}
}   // namespace f4m_1420a7030

// @f4 0x1420a7040
namespace f4m_1420a7040 {
struct Object;

struct Object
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
    virtual void vf15(void*);
};

extern Object* DAT_146577eb0;

void FUN_1420a7040(void* apArg1)
{
    DAT_146577eb0->vf15(apArg1);
}
}   // namespace f4m_1420a7040

// @f4 0x1420a7060
namespace f4m_1420a7060 {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int FUN_1420a7060();
};

int BGSActionData::FUN_1420a7060() {
    return 0;
}
}   // namespace f4m_1420a7060

// @f4 0x1420a7070
namespace f4m_1420a7070 {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int FUN_1420a7070();
};

int BGSActionData::FUN_1420a7070() {
    return 0;
}
}   // namespace f4m_1420a7070

// @f4 0x1420a7080
namespace f4m_1420a7080 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x18];
    Object2* m18; // +0x18
};

struct Object2
{
    uint8_t pad0[0x148];
    Object3* m148; // +0x148
    void* m150; // +0x150
};

struct Object3
{
    void* m0; // +0x0
};


void* FUN_1420a7080(Object* apArg1)
{
    if (apArg1->m18->m150 > 0)
    {
        return apArg1->m18->m148->m0;
    }
    return 0;
}
}   // namespace f4m_1420a7080

// @f4 0x1420a70a0
namespace f4m_1420a70a0 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform { namespace GFx { namespace AS3 {

namespace InstanceTraits { class Traits; }

namespace VM {

struct TraitsHolder {
    uint8_t unknown000[0xc8];
    InstanceTraits::Traits* traits;
};

class Object {
public:
    uint8_t unknown000[0x258];
    TraitsHolder* traitsHolder;
};

} } } }

Scaleform::GFx::AS3::InstanceTraits::Traits& FUN_1420a70a0(const Scaleform::GFx::AS3::VM::Object* object)
{
    return *object->traitsHolder->traits;
}
}   // namespace f4m_1420a70a0

// @f4 0x1420a70b0
namespace f4m_1420a70b0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x218];
    Object2* m218; // +0x218
};

struct Object2
{
    uint8_t pad0[0xc8];
    void* mc8; // +0xc8
};


void* FUN_1420a70b0(Object* apArg1)
{
    return apArg1->m218->mc8;
}
}   // namespace f4m_1420a70b0

// @f4 0x1420a70c0
namespace f4m_1420a70c0 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace InstanceTraits {
class Traits;
}
class VM
{
public:
    InstanceTraits::Traits* GetITraitsDomain() const;
};
}
}
}

struct TraitsHolder
{
    uint8_t unknown000[0xc8];
    Scaleform::GFx::AS3::InstanceTraits::Traits* traits;
};

struct VmHolder
{
    uint8_t unknown000[0x1f0];
    TraitsHolder* holder;
};

Scaleform::GFx::AS3::InstanceTraits::Traits& FUN_1420a70c0(const Scaleform::GFx::AS3::VM* object)
{
    VmHolder* holder = (VmHolder*)object;
    return *holder->holder->traits;
}
}   // namespace f4m_1420a70c0

// @f4 0x1420a70d0
namespace f4m_1420a70d0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x1d0];
    Object2* m1d0; // +0x1d0
};

struct Object2
{
    uint8_t pad0[0xc8];
    void* mc8; // +0xc8
};


void* FUN_1420a70d0(Object* apArg1)
{
    return apArg1->m1d0->mc8;
}
}   // namespace f4m_1420a70d0

// @f4 0x1420a70e0
namespace f4m_1420a70e0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x260];
    Object2* m260; // +0x260
};

struct Object2
{
    uint8_t pad0[0xc8];
    void* mc8; // +0xc8
};


void* FUN_1420a70e0(Object* apArg1)
{
    return apArg1->m260->mc8;
}
}   // namespace f4m_1420a70e0

// @f4 0x1420a70f0
namespace f4m_1420a70f0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x1e8];
    Object2* m1e8; // +0x1e8
};

struct Object2
{
    uint8_t pad0[0xc8];
    void* mc8; // +0xc8
};


void* FUN_1420a70f0(Object* apArg1)
{
    return apArg1->m1e8->mc8;
}
}   // namespace f4m_1420a70f0

// @f4 0x1420a7100
namespace f4m_1420a7100 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x1e0];
    Object2* m1e0; // +0x1e0
};

struct Object2
{
    uint8_t pad0[0xc8];
    void* mc8; // +0xc8
};


void* FUN_1420a7100(Object* apArg1)
{
    return apArg1->m1e0->mc8;
}
}   // namespace f4m_1420a7100

// @f4 0x1420a7110
namespace f4m_1420a7110 {
struct Object;

struct Object
{
    uint8_t pad0[0x268];
    void* m268; // +0x268
};


void* FUN_1420a7110(Object* apArg1)
{
    return apArg1->m268;
}
}   // namespace f4m_1420a7110

// @f4 0x1420a7120
namespace f4m_1420a7120 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x1f8];
    Object2* m1f8; // +0x1f8
};

struct Object2
{
    uint8_t pad0[0xc8];
    void* mc8; // +0xc8
};


void* FUN_1420a7120(Object* apArg1)
{
    return apArg1->m1f8->mc8;
}
}   // namespace f4m_1420a7120

// @f4 0x1420a7130
namespace f4m_1420a7130 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x1d8];
    Object2* m1d8; // +0x1d8
};

struct Object2
{
    uint8_t pad0[0xc8];
    void* mc8; // +0xc8
};


void* FUN_1420a7130(Object* apArg1)
{
    return apArg1->m1d8->mc8;
}
}   // namespace f4m_1420a7130

// @f4 0x1420a7140
namespace f4m_1420a7140 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x200];
    Object2* m200; // +0x200
};

struct Object2
{
    uint8_t pad0[0xc8];
    void* mc8; // +0xc8
};


void* FUN_1420a7140(Object* apArg1)
{
    return apArg1->m200->mc8;
}
}   // namespace f4m_1420a7140

// @f4 0x1420a7150
namespace f4m_1420a7150 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x210];
    Object2* m210; // +0x210
};

struct Object2
{
    uint8_t pad0[0xc8];
    void* mc8; // +0xc8
};


void* FUN_1420a7150(Object* apArg1)
{
    return apArg1->m210->mc8;
}
}   // namespace f4m_1420a7150

// @f4 0x1420a7160
namespace f4m_1420a7160 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x208];
    Object2* m208; // +0x208
};

struct Object2
{
    uint8_t pad0[0xc8];
    void* mc8; // +0xc8
};


void* FUN_1420a7160(Object* apArg1)
{
    return apArg1->m208->mc8;
}
}   // namespace f4m_1420a7160

// @f4 0x1420a7170
namespace f4m_1420a7170 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x248];
    Object2* m248; // +0x248
};

struct Object2
{
    uint8_t pad0[0xc8];
    void* mc8; // +0xc8
};


void* FUN_1420a7170(Object* apArg1)
{
    return apArg1->m248->mc8;
}
}   // namespace f4m_1420a7170

// @f4 0x1420a7180
namespace f4m_1420a7180 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x238];
    Object2* m238; // +0x238
};

struct Object2
{
    uint8_t pad0[0xc8];
    void* mc8; // +0xc8
};


void* FUN_1420a7180(Object* apArg1)
{
    return apArg1->m238->mc8;
}
}   // namespace f4m_1420a7180

// @f4 0x1420a7190
namespace f4m_1420a7190 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x250];
    Object2* m250; // +0x250
};

struct Object2
{
    uint8_t pad0[0xc8];
    void* mc8; // +0xc8
};


void* FUN_1420a7190(Object* apArg1)
{
    return apArg1->m250->mc8;
}
}   // namespace f4m_1420a7190

// @f4 0x1420a71a0
namespace f4m_1420a71a0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x240];
    Object2* m240; // +0x240
};

struct Object2
{
    uint8_t pad0[0xc8];
    void* mc8; // +0xc8
};


void* FUN_1420a71a0(Object* apArg1)
{
    return apArg1->m240->mc8;
}
}   // namespace f4m_1420a71a0

// @f4 0x1420a71b0
namespace f4m_1420a71b0 {
struct Object;

struct Object
{
    uint8_t pad0[0x270];
    void* m270; // +0x270
};


void* FUN_1420a71b0(Object* apArg1)
{
    return apArg1->m270;
}
}   // namespace f4m_1420a71b0

// @f4 0x1420a71c0
namespace f4m_1420a71c0 {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int FUN_1420a71c0();
};

int BGSActionData::FUN_1420a71c0() {
    return 0;
}
}   // namespace f4m_1420a71c0

// @f4 0x1420a71d0
namespace f4m_1420a71d0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x38];
    Object2* m38; // +0x38
};

struct Object2
{
    uint8_t pad0[0xc8];
    void* mc8; // +0xc8
};


void* FUN_1420a71d0(Object* apArg1)
{
    return apArg1->m38->mc8;
}
}   // namespace f4m_1420a71d0

// @f4 0x1420a71e0
namespace f4m_1420a71e0 {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int FUN_1420a71e0();
};

int BGSActionData::FUN_1420a71e0() {
    return 0;
}
}   // namespace f4m_1420a71e0

// @f4 0x1420a71f0
namespace f4m_1420a71f0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x40];
    Object2* m40; // +0x40
};

struct Object2
{
    uint8_t pad0[0xc8];
    void* mc8; // +0xc8
};


void* FUN_1420a71f0(Object* apArg1)
{
    return apArg1->m40->mc8;
}
}   // namespace f4m_1420a71f0

// @f4 0x1420a7200
namespace f4m_1420a7200 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x28];
    int m28; // +0x28
};

struct Object2
{
    int m0; // +0x0
};


Object2* FUN_1420a7200(Object* apArg1, Object2* apArg2)
{
    apArg2->m0 = apArg1->m28;
    return apArg2;
}
}   // namespace f4m_1420a7200

// @f4 0x1420a7210
namespace f4m_1420a7210 {
struct Obj_1420a7210
{
    char pad[104];
    int f;
};

int FUN_1420a7210(Obj_1420a7210* p)
{
    return p->f;
}
}   // namespace f4m_1420a7210

// @f4 0x1420a7220
namespace f4m_1420a7220 {
// src: PC_PDB_2019 0x1420a7220
namespace Scaleform {
namespace GFx {
class ResourceId {
public:
    unsigned int GetIdIndex() const;
};
}
}

unsigned int Scaleform::GFx::ResourceId::GetIdIndex() const
{
    return *reinterpret_cast<const unsigned short*>(reinterpret_cast<const char*>(this));
}
}   // namespace f4m_1420a7220

// @f4 0x1420a7230
namespace f4m_1420a7230 {
// Accessor for the callback object (RTTI: bnet::Callback<bnet_std::void_t,
// bnet::HttpResponseInfo>, virtual slot 3): returns the pointer held at offset 0x18.
class Unk142596440 {
public:
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* FUN_1420a7230();
};

void* Unk142596440::FUN_1420a7230() {
    return unk18;
}
}   // namespace f4m_1420a7230

// @f4 0x1420a7240
namespace f4m_1420a7240 {
struct Object;
struct Object2;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void* vf3(int);
};

struct Object2
{
    void* m0; // +0x0
};


void* FUN_1420a7240(Object* apArg1, Object2* apArg2)
{
    apArg2->m0 = apArg1->vf3(0xe);
    return apArg2;
}
}   // namespace f4m_1420a7240

// @f4 0x1420a7280
namespace f4m_1420a7280 {
// Slot 60 of NiFloatInterpolator (RTTI): always returns true.
int FUN_1420a7280()
{
    return 1;
}
}   // namespace f4m_1420a7280

// @f4 0x1420a7290
namespace f4m_1420a7290 {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int FUN_1420a7290();
};

int BGSActionData::FUN_1420a7290() {
    return 0;
}
}   // namespace f4m_1420a7290

// @f4 0x1420a72a0
namespace f4m_1420a72a0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x28];
    Object2* m28; // +0x28
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
};


void FUN_1420a72a0(Object* apArg1)
{
    apArg1->m28->vf3();
}
}   // namespace f4m_1420a72a0

// @f4 0x1420a72b0
namespace f4m_1420a72b0 {
struct Obj_1420a72b0
{
    char pad[96];
    int f;
};

int FUN_1420a72b0(Obj_1420a72b0* p)
{
    return p->f;
}
}   // namespace f4m_1420a72b0

// @f4 0x1420a72c0
namespace f4m_1420a72c0 {
struct Object;

struct Object
{
    uint8_t pad0[0xd8];
    unsigned char md8; // +0xd8
};


void* FUN_1420a72c0(Object* apArg1)
{
    return &apArg1->md8;
}
}   // namespace f4m_1420a72c0

// @f4 0x1420a72d0
namespace f4m_1420a72d0 {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *FUN_1420a72d0();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::FUN_1420a72d0()
{
    return form;
}
}   // namespace f4m_1420a72d0

// @f4 0x1420a72e0
namespace f4m_1420a72e0 {
struct Record_1420a72e0
{
    unsigned short unk00;
    unsigned short value;
};
unsigned short FUN_1420a72e0(const Record_1420a72e0* record)
{
    return record->value;
}
}   // namespace f4m_1420a72e0

// @f4 0x1420a72f0
namespace f4m_1420a72f0 {
struct Obj_1420a72f0
{
    char pad[4];
    int f;
};

int FUN_1420a72f0(Obj_1420a72f0* p)
{
    return p->f;
}
}   // namespace f4m_1420a72f0

// @f4 0x1420a7300
namespace f4m_1420a7300 {
struct Obj_1420a7300
{
    void* FUN_1420a7300();
};

void* Obj_1420a7300::FUN_1420a7300()
{
    return this;
}
}   // namespace f4m_1420a7300

// @f4 0x1420a7310
namespace f4m_1420a7310 {
struct Object;
struct Object2;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    uint8_t pad0[0xc];
    unsigned short mc; // +0xc
};


int FUN_1420a7310(Object* apArg1)
{
    return apArg1->m0->mc;
}
}   // namespace f4m_1420a7310

// @f4 0x1420a7320
namespace f4m_1420a7320 {
struct Object;
struct Object2;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    uint8_t pad0[0xa];
    unsigned short ma; // +0xa
};


int FUN_1420a7320(Object* apArg1)
{
    return apArg1->m0->ma;
}
}   // namespace f4m_1420a7320

// @f4 0x1420a7330
namespace f4m_1420a7330 {
struct Object;
struct Object2;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    uint8_t pad0[0x4];
    unsigned short m4; // +0x4
};


int FUN_1420a7330(Object* apArg1)
{
    return apArg1->m0->m4;
}
}   // namespace f4m_1420a7330

// @f4 0x1420a7340
namespace f4m_1420a7340 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x28];
    Object2* m28; // +0x28
};

struct Object2
{
    uint8_t pad0[0xc8];
    void* mc8; // +0xc8
};


void* FUN_1420a7340(Object* apArg1)
{
    return apArg1->m28->mc8;
}
}   // namespace f4m_1420a7340

// @f4 0x1420a7350
namespace f4m_1420a7350 {
// An object whose 8-byte field at offset 0x28 is read and returned.
struct Word28Holder
{
    uint64_t unk00; // 000
    uint64_t unk08; // 008
    uint64_t unk10; // 010
    uint64_t unk18; // 018
    uint64_t unk20; // 020
    uint64_t unk28; // 028
};

uint64_t FUN_1420a7350(Word28Holder* object)
{
    return object->unk28;
}
}   // namespace f4m_1420a7350

// @f4 0x1420a7360
namespace f4m_1420a7360 {
// An object whose 8-byte field at offset 0x28 is read and returned.
struct Word28Holder
{
    uint64_t unk00; // 000
    uint64_t unk08; // 008
    uint64_t unk10; // 010
    uint64_t unk18; // 018
    uint64_t unk20; // 020
    uint64_t unk28; // 028
};

uint64_t FUN_1420a7360(Word28Holder* object)
{
    return object->unk28;
}
}   // namespace f4m_1420a7360

// @f4 0x1420a7370
namespace f4m_1420a7370 {
// src: PC_PDB_2019 0x1420a7370 (function name, parameter name)
// src: PDB 1.10.155 (class, struct, union, enumeration, member, method and enumerator names, layouts and template arguments of the stand-in types)
namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            class Traits;
            class Value;
            class VM;
            class VMAbcFile;

            // src: PDB 1.10.155 (class template, member pObject, GetPtr, operator*)
            template <class T>
            class SPtr
            {
            public:
                T* GetPtr() const { return pObject; }
                T& operator*() const { return *pObject; }

                T* pObject;
            };

            namespace InstanceTraits
            {
                // src: PDB 1.10.155 (class)
                class Traits
                {
                public:
                    unsigned char unknown000[0xc8];
                };
            }

            namespace ClassTraits
            {
                // src: PDB 1.10.155 (class, member ITraits, GetInstanceTraits)
                class Traits
                {
                public:
                    InstanceTraits::Traits& GetInstanceTraits() const { return *ITraits; }

                    unsigned char unknown000[0xc8];
                    SPtr<InstanceTraits::Traits> ITraits;
                };

                // src: PDB 1.10.155 (class, base)
                class ClassClass : public Traits
                {
                };
            }

            // src: PDB 1.10.155 (class, members Flags, Bonus and value, the kind enumerators, GetKind, IsNull, GetInstanceTraits,
            // GetClassTraits); the members between are gaps
            class Value
            {
            public:
                enum KindType
                {
                    kUndefined = 0,
                    kBoolean = 1,
                    kInt = 2,
                    kUInt = 3,
                    kNumber = 4,
                    kThunk = 5,
                    kMethodInd = 6,
                    kVTableInd = 7,
                    kInstanceTraits = 8,
                    kClassTraits = 9,
                    kString = 10,
                    kNamespace = 11,
                    kObject = 12,
                    kClass = 13,
                    kFunction = 14,
                    kThunkFunction = 15,
                    kThunkClosure = 16,
                    kVTableIndClosure = 17
                };

                // the kind lives in the low five flag bits (a literal, the PDB lacks the mask enumerator)
                KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }

                static bool IsObject(const KindType k) { return k > kNamespace && k < kThunkClosure; }
                static bool IsString(const KindType k) { return k == kString; }

                bool IsNull() const
                {
                    const KindType k = GetKind();

                    return (IsObject(k) || IsString(k)) && value.VS._1.VObj == 0;
                }

                InstanceTraits::Traits& GetInstanceTraits() const { return *value.VS._1.pITraits; }
                ClassTraits::Traits& GetClassTraits() const { return *value.VS._1.pCTraits; }

                unsigned long Flags;
                void* Bonus;

            private:
                union V1U
                {
                    void* VObj;
                    InstanceTraits::Traits* pITraits;
                    ClassTraits::Traits* pCTraits;
                };

                struct VStruct
                {
                    V1U _1;
                    void* _2;
                };

                union VU
                {
                    double VNumber;
                    VStruct VS;
                };

                VU value;
            };

            // src: PDB 1.10.155 (class, members TraitsClassClass and TraitsNull, GetClassTraitsClassClass, GetITraitsNull,
            // GetInstanceTraits); the members between are gaps
            class VM
            {
            public:
                ClassTraits::ClassClass& GetClassTraitsClassClass() const { return *TraitsClassClass; }
                InstanceTraits::Traits& GetITraitsNull() const { return *TraitsNull; }

                InstanceTraits::Traits& GetInstanceTraits(const Value& v) const;

                unsigned char unknown000[0x1d0];
                SPtr<ClassTraits::ClassClass> TraitsClassClass;
                unsigned char unknown1d8[0x90];
                SPtr<InstanceTraits::Traits> TraitsNull;
                unsigned char unknown270[0x80];
            };

            // src: PDB 1.10.155 (class, the member VM reference; VMFile's reference to its VM is at +0x28)
            class VMAbcFile
            {
            public:
                VM& GetVM() const { return VMRef; }

                unsigned char unknown000[0x28];
                VM& VMRef;
                unsigned char unknown030[0xb8];
            };

            // src: PDB 1.10.155 (class, member pFile, GetFile); the members between are gaps
            class CallFrame
            {
            public:
                VMAbcFile& GetFile() const { return *pFile; }

                unsigned char unknown000[0x28];
                VMAbcFile* pFile;
                unsigned char unknown030[0x58];
            };

            // src: PC_PDB_2019 FUN_1420a7400 (no map name; PDB 1.10.155: VM::GetInstanceTraits(const Value&) const)
            InstanceTraits::Traits& FUN_1420a7400(const VM& vm, const Value& v);

            // src: PDB 1.10.155 (class, base FlashUI and the members before CF as gaps, member CF, GetFile, GetVM,
            // GetClassType, GetNullType, GetInstanceTraits); the members after CF are one gap
            class Tracer
            {
            public:
                VMAbcFile& GetFile() const { return CF.GetFile(); }
                VM& GetVM() const { return GetFile().GetVM(); }
                InstanceTraits::Traits& GetClassType() const { return GetVM().GetClassTraitsClassClass().GetInstanceTraits(); }
                InstanceTraits::Traits& GetNullType() const { return GetVM().GetITraitsNull(); }

                const InstanceTraits::Traits& GetInstanceTraits(const Value& v) const;

                unsigned char unknown000[0x20];
                const CallFrame& CF;
                unsigned char unknown028[0x110];
            };

            // src: PC_PDB_2019 0x1420a7370 (function name, parameter name)
            // written after the Scaleform GFx 4.3 source
            const InstanceTraits::Traits& Tracer::GetInstanceTraits(const Value& v) const
            {
                const InstanceTraits::Traits* found = 0;

                if (v.IsNull())
                {
                    found = &GetNullType();
                }
                else
                {
                    switch (v.GetKind())
                    {
                    case Value::kUndefined:
                        found = &GetClassType();
                        break;
                    case Value::kInstanceTraits:
                        found = &v.GetInstanceTraits();
                        break;
                    case Value::kClassTraits:
                        found = &v.GetClassTraits().GetInstanceTraits();
                        break;
                    default:
                        found = &FUN_1420a7400(GetVM(), v);
                    }
                }

                return *found;
            }
        }
    }
}
}   // namespace f4m_1420a7370

// @f4 0x1420a73f0
namespace f4m_1420a73f0 {
struct Object;

struct Object
{
    uint8_t pad0[0xc8];
    void* mc8; // +0xc8
};


void* FUN_1420a73f0(Object* apArg1)
{
    return apArg1->mc8;
}
}   // namespace f4m_1420a73f0

// @f4 0x1420a7400
namespace f4m_1420a7400 {
namespace Scaleform {

typedef unsigned __int64 UPInt;
struct ArrayDefaultPolicy { UPInt Capacity; };
class MemoryHeap;

template<class T, int Stat, class Policy>
class ArrayLH_POD
{
public:
    T* Data;
    UPInt Size;
    Policy SizePolicy;
};

template<class T, int Stat, class Policy>
class ArrayLH : public ArrayLH_POD<T, Stat, Policy> {};

template<class T, int Stat, class Policy>
class ArrayDH : public ArrayLH_POD<T, Stat, Policy>
{
    MemoryHeap* pHeap;
};

template<class T, int Stat> struct AllocatorPagedCC {};
template<class T, int Shift, int Increment, int Stat>
class ArrayPagedCC
{
    AllocatorPagedCC<T, Stat> Allocator;
    UPInt Size;
    UPInt NumPages;
    UPInt MaxPages;
    T** Pages;
    T DefaultValue;
};

namespace GFx { namespace AS3 {

class VM;
class Class;
namespace InstanceTraits { class Traits; class Thunk; }

template<class T>
class SPtr
{
public:
    T* GetPtr() const { return pObject; }
    T& operator*() const { return *pObject; }
    T* operator->() const { return pObject; }

    T* pObject;
};

class GASRefCountBase
{
public:
    void* pVtbl;                     // virtual table, slots not used here
    unsigned __int64 uiUnknown08;    // meaning unknown (ref-count base data)
    unsigned __int64 uiUnknown10;    // meaning unknown
    unsigned __int64 uiUnknown18;    // meaning unknown
    unsigned __int64 uiUnknown20;    // meaning unknown
};

class Slots
{
public:
    unsigned __int64 uiUnknown00;    // meaning unknown
    unsigned __int64 uiUnknown08;    // meaning unknown
    unsigned __int64 uiUnknown10;    // meaning unknown
    unsigned __int64 uiUnknown18;    // meaning unknown
    unsigned __int64 uiUnknown20;    // meaning unknown
    unsigned __int64 uiUnknown28;    // meaning unknown
};

class Traits : public GASRefCountBase, public Slots
{
public:
    unsigned __int64 FirstOwnSlotInd;
    unsigned __int64 FixedValueSlotNumber;
    unsigned int MemSize;
    __int64 Flags;
    int TraitsType;
    VM* pVM;
    SPtr<Class> pConstructor;
    SPtr<const Traits> pParent;
    void* pVTable;                   // AutoPtr<VTable>: pointer
    bool bOwnsVTable;                // AutoPtr<VTable>: owner flag (reasoned name)
    void* InitScopeData;             // ArrayDH<Value>: data (reasoned name)
    unsigned __int64 InitScopeSize;  // ArrayDH<Value>: size (reasoned name)
    unsigned __int64 InitScopeCapacity;  // ArrayDH<Value>: capacity (reasoned name)
    void* InitScopeHeap;             // ArrayDH<Value>: heap (reasoned name)
};

class Object : public GASRefCountBase
{
public:
    Traits& GetTraits() const { return *pTraits; }

    SPtr<Traits> pTraits;
};

namespace ClassTraits {

class Traits : public AS3::Traits
{
public:
    InstanceTraits::Traits& GetInstanceTraits() const { return *ITraits; }

    SPtr<InstanceTraits::Traits> ITraits;
};

class Function : public Traits
{
public:
    SPtr<InstanceTraits::Thunk> ThunkTraits;                // read by GetThunkTraits
    SPtr<InstanceTraits::Traits> uiUnknownD8;               // meaning unknown
    SPtr<InstanceTraits::Traits> uiUnknownE0;               // meaning unknown
    SPtr<InstanceTraits::Traits> VTableIndTraits;           // guess: traits of method-slot values
};

} // namespace ClassTraits

namespace InstanceTraits { class Traits : public AS3::Traits {}; class Thunk : public Traits {}; }

class Value
{
public:
    // Reasoned kind names, from the traits each kind maps to.
    enum KindType
    {
        kUndefined = 0,
        kBoolean = 1,
        kInt = 2,
        kUInt = 3,
        kNumber = 4,
        kThunk = 5,
        kVoid = 6,
        kVTableInd = 7,
        kInstanceTraits = 8,
        kClassTraits = 9,
        kString = 10,
        kNamespace = 11,
        kObject = 12,
        kClass = 13,
        kFunction = 14,
        kThunkFunction = 15,
        kThunkClosure = 16,
        kVTableIndClosure = 17
    };

    KindType GetKind() const { return (KindType)(Flags & 0x1f); }
    bool IsObjectKind() const
    {
        KindType kind = GetKind();
        return (kind >= kObject && kind <= kThunkFunction) || kind == kString;
    }
    bool IsNull() const { return IsObjectKind() && value.pObject == 0; }

    unsigned long Flags;
    union Extra { void* uiUnknown00; /* meaning unknown */ } Bonus;
    union VU
    {
        void* pString;
        Object* pObject;
        Class* pClass;
        InstanceTraits::Traits* pInstanceTraits;
        ClassTraits::Traits* pClassTraits;
        struct { void* First; void* Second; } ObjectPair;    // two-word payload (sets the union size)
    } value;
};

class Class : public Object
{
public:
    ClassTraits::Traits& GetClassTraits() const { return static_cast<ClassTraits::Traits&>(GetTraits()); }
};

class ValueStack
{
    struct Page;
    Value* Top;
    Value* Base;
    Page* CurrentPage;
    Page* uiUnknown18; // meaning unknown
};

class ValueRegisterFile
{
    struct Page;
    unsigned short Size;
    Value* Registers;
    unsigned uiUnknown10; // meaning unknown
    Page* CurrentPage;
    Page* uiUnknown20; // meaning unknown
};

class VMAbcFile;
class CallFrame
{
    bool uiUnknown00; // meaning unknown
    bool uiUnknown01; // meaning unknown
    UPInt SavedScopeSize;
    UPInt uiUnknown10; // meaning unknown
    ValueRegisterFile* Registers;
    MemoryHeap* Heap;
    VMAbcFile* File;
    int MethodBodyIndex;
    const ArrayDH<Value, 2, ArrayDefaultPolicy>* SavedScope;
    uintptr_t uiUnknown40; // meaning unknown
    ArrayDH<Value, 2, ArrayDefaultPolicy>* ScopeStack;
    Value* SavedTop;
    void* uiUnknown58; // meaning unknown
    Value* SavedBase;
    Value Invoker;
};

class StringManager;
class FlashUI;
class ASRefCountCollector;
class XMLSupport;
class VMAppDomain;
namespace Instances { namespace fl { class Namespace; class GlobalObject; } }

class VM
{
public:
    virtual ~VM();
    InstanceTraits::Traits& GetInstanceTraits(const Value& v) const;

private:
    struct GCGuard { ASRefCountCollector* Collector; };
    bool Initialized;
    bool InDestructor;
    bool LoadingAbcFile;
    StringManager& StringManagerRef;
    GCGuard GC;
    FlashUI& UI;
    int InInitializer;
    MemoryHeap* MHeap;
    SPtr<XMLSupport> XMLSupport_;
    ValueStack OpStack;
    ValueRegisterFile RegisterFile;
    ArrayDH<Value, 2, ArrayDefaultPolicy> ScopeStack;
    bool HandleException;
    Value ExceptionObj;
    ArrayLH<Instances::fl::GlobalObject*, 2, ArrayDefaultPolicy> GlobalObjects;
    ArrayPagedCC<CallFrame, 6, 64, 329> CallStack;
    SPtr<VMAppDomain> SystemDomain;
    SPtr<VMAppDomain> CurrentDomain;
    SPtr<Instances::fl::Namespace> PublicNamespace;
    SPtr<Instances::fl::Namespace> AS3Namespace;
    SPtr<Instances::fl::Namespace> VectorNamespace;
    SPtr<Instances::fl::Namespace> ProxyNamespace;
    SPtr<Instances::fl::Namespace> XMLNamespace;
    // Class traits members are declared with their common base type; only the ones read here matter.
    SPtr<ClassTraits::Traits> TraitsClassClass;
    SPtr<ClassTraits::Traits> TraitsObject;
    SPtr<ClassTraits::Traits> TraitsNamespace;
    SPtr<ClassTraits::Function> TraitsFunction;
    SPtr<ClassTraits::Traits> TraitsBoolean;
    SPtr<ClassTraits::Traits> TraitsNumber;
    SPtr<ClassTraits::Traits> TraitsInt;
    SPtr<ClassTraits::Traits> TraitsUint;
    SPtr<ClassTraits::Traits> TraitsString;
    SPtr<ClassTraits::Traits> TraitsArray;
    SPtr<ClassTraits::Traits> TraitsQName;
    SPtr<ClassTraits::Traits> TraitsCatch;
    SPtr<ClassTraits::Traits> TraitsVector;
    SPtr<ClassTraits::Traits> TraitsVector_int;
    SPtr<ClassTraits::Traits> TraitsVector_uint;
    SPtr<ClassTraits::Traits> TraitsVector_Number;
    SPtr<ClassTraits::Traits> TraitsVector_String;
    SPtr<ClassTraits::Traits> TraitsApplicationDomain;
    SPtr<ClassTraits::Traits> TraitsDomain;
    SPtr<InstanceTraits::Traits> TraitsNull;
    SPtr<InstanceTraits::Traits> TraitsVoid;
};

// src: reasoned name: Tracer::GetInstanceTraits(const Value&) tail-calls it with the VM; it sits
// between ClassTraits::Traits::GetInstanceTraits and ConstPool::GetInt in the name-sorted code.
InstanceTraits::Traits& VM::GetInstanceTraits(const Value& v) const
{
    switch (v.GetKind())
    {
    case Value::kBoolean:
        return TraitsBoolean->GetInstanceTraits();
    case Value::kInt:
        return TraitsInt->GetInstanceTraits();
    case Value::kUInt:
        return TraitsUint->GetInstanceTraits();
    case Value::kNumber:
        return TraitsNumber->GetInstanceTraits();
    case Value::kString:
        if (v.value.pString)
            return TraitsString->GetInstanceTraits();
        return TraitsObject->GetInstanceTraits();
    case Value::kNamespace:
        return TraitsNamespace->GetInstanceTraits();
    case Value::kObject:
    case Value::kFunction:
    case Value::kThunkFunction:
        if (v.IsNull())
            return TraitsObject->GetInstanceTraits();
        return static_cast<InstanceTraits::Traits&>(v.value.pObject->GetTraits());
    case Value::kClass:
        if (v.IsNull())
            return TraitsObject->GetInstanceTraits();
        return v.value.pClass->GetClassTraits().GetInstanceTraits();
    case Value::kThunk:
    case Value::kThunkClosure:
        return *TraitsFunction->ThunkTraits;
    case Value::kVTableInd:
    case Value::kVTableIndClosure:
        return *TraitsFunction->VTableIndTraits;
    case Value::kInstanceTraits:
        return *v.value.pInstanceTraits;
    case Value::kClassTraits:
        if (v.value.pClassTraits->ITraits.GetPtr())
            return v.value.pClassTraits->GetInstanceTraits();
        break;
    default:
        break;
    }
    return *TraitsVoid;
}

}} // namespace GFx::AS3
} // namespace Scaleform
}   // namespace f4m_1420a7400

// @f4 0x1420a7560
namespace f4m_1420a7560 {
// Returns the pointer field at offset 0x10. Name unknown.
struct FUN_1420a7560_Object
{
    void* pField00;  // 00
    void* pField08;  // 08
    void* pField10;  // 10
};

void* FUN_1420a7560(const FUN_1420a7560_Object* apObject)
{
    return apObject->pField10;
}
}   // namespace f4m_1420a7560

// @f4 0x1420a7570
namespace f4m_1420a7570 {
// An object whose 8-byte field at offset 0x28 is read and returned.
struct Word28Holder
{
    uint64_t unk00; // 000
    uint64_t unk08; // 008
    uint64_t unk10; // 010
    uint64_t unk18; // 018
    uint64_t unk20; // 020
    uint64_t unk28; // 028
};

uint64_t FUN_1420a7570(Word28Holder* object)
{
    return object->unk28;
}
}   // namespace f4m_1420a7570

// @f4 0x1420a7580
namespace f4m_1420a7580 {
namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Abc {

// Integer constants of an ABC constant pool, stored as a plain array.
struct ConstIntArray
{
    long*         Data;
    unsigned long Size;
    unsigned long Policy;
};

class ConstPool
{
public:
    long GetInt(unsigned __int64 ind) const;

    unsigned long        DoubleCount;
    const unsigned char* Doubles;
    ConstIntArray        ConstInt;
};

// src: PC_PDB_2019 0x1420a7580
// Returns integer constant number ind of the pool.
long ConstPool::GetInt(unsigned __int64 ind) const
{
    return ConstInt.Data[ind];
}

}
}
}
}
}   // namespace f4m_1420a7580

// @f4 0x1420a7590
namespace f4m_1420a7590 {
// Accessor for the callback object (RTTI: bnet::Callback<bnet_std::void_t,
// bnet::HttpResponseInfo>, virtual slot 3): returns the pointer held at offset 0x18.
class Unk142596440 {
public:
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* FUN_1420a7590();
};

void* Unk142596440::FUN_1420a7590() {
    return unk18;
}
}   // namespace f4m_1420a7590

// @f4 0x1420a75a0
namespace f4m_1420a75a0 {
namespace Scaleform { namespace GFx { namespace AS3 { namespace Abc {
class Instance { public:
 class Interfaces { public: unsigned __int64 info[3]; };
 unsigned __int64 baseCode[4]; unsigned char flags; long name_ind, super_name_ind, protected_namespace_ind;
 Interfaces implemented_interfaces;
 const Interfaces& GetInterfaces() const;
};
// src: PC_PDB_2019 0x1420a75a0
const Instance::Interfaces& Instance::GetInterfaces() const { return implemented_interfaces; }
} } } }
}   // namespace f4m_1420a75a0

// @f4 0x1420a75b0
namespace f4m_1420a75b0 {
struct Object;

struct Object
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    unsigned char m8; // +0x8
};

void FUN_1420a7660(void*, int, void*);

void FUN_1420a75b0(void* apArg1, Object* apArg2)
{
    FUN_1420a7660(apArg1, apArg2->m0, &apArg2->m8);
}
}   // namespace f4m_1420a75b0

// @f4 0x1420a75c0
namespace f4m_1420a75c0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

struct Object3
{
    uint8_t pad0[0x1a8];
    void* m1a8; // +0x1a8
    uint8_t pad1b0[0x30];
    Object4* m1e0; // +0x1e0
};

struct Object4
{
    uint8_t pad0[0xc8];
    void* mc8; // +0xc8
};

extern int DAT_146577d08;
extern int DAT_146577d28;
extern void* DAT_146577d10;
void* FUN_142192a20(void*, int, Object*, void*);
void FUN_142936bcc(void (*)(), int, Object*);
void FUN_142c01110();

void* FUN_1420a75c0(Object3* apArg1, int apArg2, Object* apArg3)
{
    if (apArg3->m0->m20 == 0 && apArg2 == 0)
    {
        return apArg1->m1a8;
    }
    void* value3 = apArg1->m1e0->mc8;
    if ((DAT_146577d28 & 1) == 0)
    {
        void* value = apArg1->m1e0->mc8;
        DAT_146577d28 = DAT_146577d28 | 1;
        DAT_146577d08 = 0;
        DAT_146577d10 = 0;
        FUN_142936bcc(FUN_142c01110, apArg2, apArg3);
        value3 = value;
    }
    return FUN_142192a20(value3, apArg2, apArg3, &DAT_146577d08);
}
}   // namespace f4m_1420a75c0

// @f4 0x1420a7660
namespace f4m_1420a7660 {
struct ASStringNode
{
    char m_padding[0x18];
    int m_refCount;
    char m_padding2[4];
    int m_flags;
};

struct StringDataPtr
{
    const char* m_data;
    unsigned __int64 m_length;
};

struct Namespace
{
    char m_padding[0x10];
};

struct TraitsManager
{
    char m_padding[0x10];
};

struct VM
{
    char m_padding[0x10];
    void* m_stringManagerHolder;
    char m_padding2[0x1a8 - 0x18];
    Namespace* m_defaultNamespace;
    char m_padding3[0x1e0 - 0x1b0];
    TraitsManager* m_traitsHolder;
};

extern "C" ASStringNode* FUN_1421ac390(void* manager, const char* text, unsigned __int64 length);
extern "C" Namespace& FUN_142192a20(TraitsManager* traits, int kind, ASStringNode** node, void* fallback);
extern "C" void FUN_1421aca00(ASStringNode* node);
extern "C" void FUN_142936bcc(const void* fn);
extern "C" char DAT_142c01110;

extern "C" unsigned int DAT_146577d28;
extern "C" unsigned int DAT_146577d08;
extern "C" unsigned __int64 DAT_146577d10;

static inline void retainNode(ASStringNode* node)
{
    ++node->m_refCount;
}

static inline bool nodeHasFlags(ASStringNode* node)
{
    return node->m_flags != 0;
}

static inline void releaseNode(ASStringNode* node)
{
    if (--node->m_refCount == 0)
        FUN_1421aca00(node);
}

// src: PC_PDB_2019 0x1420a7660
Namespace& FUN_1420a7660(VM* self, int kind, const StringDataPtr& text)
{
    void* manager = *(void**)((char*)self->m_stringManagerHolder + 0x208);
    ASStringNode* node = FUN_1421ac390(manager, text.m_data, text.m_length);
    ASStringNode** slot = &node;
    retainNode(*slot);
    Namespace* result;
    if (nodeHasFlags(node) || kind != 0)
    {
        TraitsManager* traits = *(TraitsManager**)((char*)self->m_traitsHolder + 0xc8);
        if (!(DAT_146577d28 & 1))
        {
            DAT_146577d28 |= 1;
            DAT_146577d08 = 0;
            DAT_146577d10 = 0;
            FUN_142936bcc(&DAT_142c01110);
        }
        result = &FUN_142192a20(traits, kind, slot, &DAT_146577d08);
    }
    else
    {
        result = self->m_defaultNamespace;
    }
    releaseNode(node);
    return *result;
}
}   // namespace f4m_1420a7660

// @f4 0x1420a7720
namespace f4m_1420a7720 {
extern "C" int atexit(void (*func)());

namespace Scaleform
{
namespace GFx
{
struct ASStringNode
{
    char pad00[0x18];
    int RefCount;
    char pad1c[4];
    int Flags;
};

struct ASStringManager
{
    char pad00[0x208];
    ASStringManager* StringManager;
};

namespace AS3
{
namespace Abc
{
enum class NamespaceKind : int
{
    Namespace = 8,
    PackageNamespace = 16,
    PackageInternalNs = 24,
    ProtectedNamespace = 32,
    ExplicitNamespace = 40,
    StaticProtectedNs = 48,
    PrivateNs = 56
};
}

namespace Instances
{
namespace fl
{
class Namespace
{
};
}
}

namespace InstanceTraits
{
namespace fl
{
class Namespace
{
};
}
}

class VMAppDomain
{
 public:
    char pad00[0xc8];
    InstanceTraits::fl::Namespace* TraitsNamespace;
};

class VM
{
 public:
    char pad00[0x10];
    ASStringManager* StringManagerRef;
    char pad18[0x190];
    Instances::fl::Namespace* PublicNamespace;
    char pad1b0[0x30];
    VMAppDomain* CurrentDomain;

    Instances::fl::Namespace& GetInternedNamespace(Abc::NamespaceKind kind, const char* name) const;
};
}
}
}

extern const char DAT_142c4bb83[];
extern int DAT_146577d28;
extern int DAT_146577d08;
extern uint64_t DAT_146577d10;
extern "C" void FUN_142c01110();
extern "C" Scaleform::GFx::ASStringNode* FUN_1421abf60(Scaleform::GFx::ASStringManager* manager, const char* text);
extern "C" void FUN_1421aca00(Scaleform::GFx::ASStringNode* node);
extern "C" Scaleform::GFx::AS3::Instances::fl::Namespace& FUN_142192a20(Scaleform::GFx::AS3::InstanceTraits::fl::Namespace* traits, Scaleform::GFx::AS3::Abc::NamespaceKind kind, Scaleform::GFx::ASStringNode** node, int* value);

// src: PC_PDB_2019 0x1420a7720
Scaleform::GFx::AS3::Instances::fl::Namespace& Scaleform::GFx::AS3::VM::GetInternedNamespace(Scaleform::GFx::AS3::Abc::NamespaceKind kind, const char* name) const
{
    ASStringManager* stringManager = StringManagerRef->StringManager;
    int kindValue = static_cast<int>(kind);
    VM* self = const_cast<VM*>(this);
    ASStringNode* node = FUN_1421abf60(stringManager, name ? name : DAT_142c4bb83);
    ASStringNode** nodeSlot = &node;
    ++node->RefCount;

    Instances::fl::Namespace* result;
    if (node->Flags != 0 || kindValue != 0)
    {
        VMAppDomain* domain = self->CurrentDomain;
        InstanceTraits::fl::Namespace* traits = domain->TraitsNamespace;
        int flags = DAT_146577d28;
        if (!(flags & 1))
        {
            DAT_146577d28 = flags | 1;
            DAT_146577d08 = 0;
            DAT_146577d10 = 0;
            atexit(FUN_142c01110);
        }
        result = &FUN_142192a20(traits, kind, nodeSlot, &DAT_146577d08);
        self = const_cast<VM*>(this);
    }
    else
    {
        result = self->PublicNamespace;
    }

    ASStringNode* cleanupNode = *nodeSlot;
    if (--cleanupNode->RefCount == 0)
        FUN_1421aca00(cleanupNode);
    return *result;
}
}   // namespace f4m_1420a7720

// @f4 0x1420a77e0
namespace f4m_1420a77e0 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

namespace Abc {
struct Multiname
{
    int Ind;
    int NextIndex;
    int NameIndex;
    unsigned int Kind;
};
}

namespace Instances {
namespace fl {
class Namespace
{
public:
    char pad0[0x20];
    unsigned int refCount;
    char pad1[0x48];

    void FUN_1420c6790();  // src: PC_PDB_2019 0x1420c6790
};
}
}

struct SPtrNamespace
{
    Instances::fl::Namespace* ptr;
};

struct NodeRef
{
    const void* key;
    SPtrNamespace* value;
};

struct HashNamespaceSet
{
    SPtrNamespace* FUN_14209fe30(unsigned __int64 ind, int idx);  // src: PC_PDB_2019 0x14209fe30
    void FUN_142056c30(void* p, const NodeRef& ref, unsigned __int64 hash);  // src: PC_PDB_2019 0x142056c30
};

struct VMFile
{
    virtual void vf0() = 0;
    virtual void vf1() = 0;
    virtual void vf2() = 0;
    virtual void vf3() = 0;
    virtual void vf4() = 0;
    virtual SPtrNamespace* createNamespace(void* out, const Abc::Multiname& mn) = 0;

    char pad[0x30];
    HashNamespaceSet IntNamespaces;

    Instances::fl::Namespace& GetInternedNamespace(const Abc::Multiname& mn);
};

// src: PC_PDB_2019 0x1420a77e0
Instances::fl::Namespace& VMFile::GetInternedNamespace(const Abc::Multiname& mn)
{
    SPtrNamespace* found = 0;
    switch (mn.Kind & 3)
    {
    case 0:
    case 1:
        found = IntNamespaces.FUN_14209fe30(mn.Ind, mn.NextIndex);
        break;
    default:
        break;
    }
    if (!found)
    {
        void* out;
        SPtrNamespace ns = *createNamespace(&out, mn);
        HashNamespaceSet* ints = &IntNamespaces;

        struct Key
        {
            __int64 ind;
            __int64 idx;
        } key = { (__int64)mn.Ind, (__int64)mn.NextIndex };

        NodeRef ref = { &key, &ns };

        unsigned __int64 hash = 0x1505;
        int i = 16;
        while (i)
        {
            --i;
            hash = hash * 0x1003f + ((const unsigned char*)&key)[i];
        }

        ints->FUN_142056c30(ints, ref, hash);

        Instances::fl::Namespace* p = ns.ptr;
        if (p)
        {
            if ((((unsigned __int64)p) & 1) == 0)
            {
                unsigned int count = p->refCount;
                if ((count & 0x3fffff) != 0)
                {
                    p->refCount = count - 1;
                    p->FUN_1420c6790();
                }
            }
        }

        switch (mn.Kind & 3)
        {
        case 0:
        case 1:
            found = IntNamespaces.FUN_14209fe30(mn.Ind, mn.NextIndex);
            break;
        default:
            found = 0;
            break;
        }
    }
    return *found->ptr;
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1420a77e0

// @f4 0x1420a7be0
namespace f4m_1420a7be0 {
struct Object;

struct Object
{
    uint8_t pad0[0x50];
    unsigned char m50; // +0x50
};

void FUN_142127090(void*, void*);

void* FUN_1420a7be0(Object* apArg1, void* apArg2)
{
    FUN_142127090(apArg2, &apArg1->m50);
    return apArg2;
}
}   // namespace f4m_1420a7be0

// @f4 0x1420a7c00
namespace f4m_1420a7c00 {
void FUN_142127120(void*, void*);

void* FUN_1420a7c00(void* apArg1, void* apArg2)
{
    FUN_142127120(apArg2, apArg2);
    return apArg2;
}
}   // namespace f4m_1420a7c00

// @f4 0x1420a7cd0
namespace f4m_1420a7cd0 {
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool FUN_1420a7cd0()
{
    return false;
}
}   // namespace f4m_1420a7cd0

// @f4 0x1420a7ce0
namespace f4m_1420a7ce0 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

struct VirtualObject
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();
    virtual void unknown0a8();
    virtual void unknown0b0();
    virtual void unknown0b8();
    virtual void unknown0c0();
    virtual void unknown0c8();
    virtual void unknown0d0();
    virtual void unknown0d8();
    virtual void unknown0e0();
    virtual void unknown0e8();
    virtual void unknown0f0();
    virtual void unknown0f8();
    virtual void unknown100();
    virtual void unknown108();
    virtual void unknown110();
    virtual void unknown118();
    virtual void unknown120();
    virtual void unknown128();
    virtual void unknown130();
    virtual void unknown138();
    virtual void unknown140();
    virtual void unknown148();
    virtual void unknown150();
    virtual void unknown158();
    virtual void unknown160();
    virtual void unknown168();
    virtual void unknown170();
    virtual void unknown178();
    virtual void unknown180();
    virtual void unknown188();
    virtual void unknown190();
    virtual void unknown198();
    virtual void unknown1a0();
    virtual void unknown1a8();
    virtual void unknown1b0();
    virtual void unknown1b8();
    virtual void unknown1c0();
    virtual void unknown1c8();
    virtual void unknown1d0();
    virtual void unknown1d8();
    virtual void unknown1e0();
    virtual void unknown1e8();
    virtual void unknown1f0();
    virtual void unknown1f8();
    virtual void unknown200();
    virtual void unknown208();
    virtual void unknown210();
    virtual void unknown218();
    virtual void unknown220();
    virtual void unknown228();
    virtual void unknown230();
    virtual void unknown238();
    virtual void unknown240();
    virtual void unknown248();
    virtual void unknown250();
    virtual void unknown258();
    virtual void unknown260();
    virtual void unknown268();
    virtual void unknown270();
    virtual void unknown278();
    virtual void unknown280();
    virtual void unknown288();
    virtual void unknown290();
    virtual void unknown298();
    virtual void unknown2a0();
    virtual void unknown2a8();
    virtual void unknown2b0();
    virtual void unknown2b8();
    virtual void unknown2c0();
    virtual void unknown2c8();
    virtual void unknown2d0();
    virtual void unknown2d8();
    virtual void unknown2e0();
    virtual void unknown2e8();
    virtual void unknown2f0();
    virtual void unknown2f8();
    virtual void unknown300();
    virtual void unknown308();
    virtual void unknown310();
    virtual void unknown318();
    virtual void unknown320();
    virtual void unknown328();
    virtual void unknown330();
    virtual void unknown338();
    virtual void unknown340();
    virtual void unknown348();
    virtual void unknown350();
    virtual void unknown358();
    virtual bool unknown360(char const*, unsigned int*, bool);
};

struct Stage
{
    uint8_t unknown000[0x110];
    VirtualObject* object;
};

bool FUN_1420a7ce0(Stage* stage, char const* label, unsigned int* frame, bool check)
{
    VirtualObject* object = stage->object;
    if (object != nullptr)
        return object->unknown360(label, frame, check);
    return false;
}
}   // namespace f4m_1420a7ce0

// @f4 0x1420a7d00
namespace f4m_1420a7d00 {
struct Obj_1420a7d00
{
    __int64 f;
};

__int64 FUN_1420a7d00(Obj_1420a7d00* p)
{
    return p->f;
}
}   // namespace f4m_1420a7d00

// @f4 0x1420a7d10
namespace f4m_1420a7d10 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x38];
    int m38; // +0x38
    int m3c; // +0x3c
};

struct Object2
{
    int m0; // +0x0
    int m4; // +0x4
};


Object2* FUN_1420a7d10(Object* apArg1, Object2* apArg2)
{
    apArg2->m0 = apArg1->m38;
    apArg2->m4 = apArg1->m3c;
    return apArg2;
}
}   // namespace f4m_1420a7d10

// @f4 0x1420a7d20
namespace f4m_1420a7d20 {
struct Obj_1420a7d20
{
    char pad[72];
    int f;
};

int FUN_1420a7d20(Obj_1420a7d20* p)
{
    return p->f;
}
}   // namespace f4m_1420a7d20

// @f4 0x1420a7d30
namespace f4m_1420a7d30 {
// src: PC_PDB_2019 0x1420a7d30
namespace Scaleform {
namespace GFx {
class AvmSpriteBase {
public:
    virtual int GetLevel() const;
};
}
}

int Scaleform::GFx::AvmSpriteBase::GetLevel() const
{
    return -1;
}
}   // namespace f4m_1420a7d30

// @f4 0x1420a7d40
namespace f4m_1420a7d40 {
namespace Scaleform {
class MemoryHeap {
public:
    unsigned __int64 GetLimit() const;
};
}

unsigned __int64 Scaleform::MemoryHeap::GetLimit() const
{
    return *reinterpret_cast<const unsigned __int64*>(reinterpret_cast<const char*>(this) + 0x60);
}
}   // namespace f4m_1420a7d40

// @f4 0x1420a7d50
namespace f4m_1420a7d50 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x38];
    Object2* m38; // +0x38
};

struct Object2
{
    uint8_t pad0[0x28];
    int m28; // +0x28
};


int FUN_1420a7d50(Object* apArg1)
{
    return apArg1->m38->m28;
}
}   // namespace f4m_1420a7d50

// @f4 0x1420a7d60
namespace f4m_1420a7d60 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x48];
    Object2* m48; // +0x48
};

struct Object2
{
    uint8_t pad0[0x28];
    void* m28; // +0x28
};


void* FUN_1420a7d60(Object* apArg1)
{
    return apArg1->m48->m28;
}
}   // namespace f4m_1420a7d60

// @f4 0x1420a7d70
namespace f4m_1420a7d70 {
// Slot 60 of NiFloatInterpolator (RTTI): always returns true.
int FUN_1420a7d70()
{
    return 1;
}
}   // namespace f4m_1420a7d70

// @f4 0x1420a7d80
namespace f4m_1420a7d80 {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int FUN_1420a7d80();
};

int BGSActionData::FUN_1420a7d80() {
    return 0;
}
}   // namespace f4m_1420a7d80

// @f4 0x1420a7d90
namespace f4m_1420a7d90 {
// Slot 60 of NiFloatInterpolator (RTTI): always returns true.
int FUN_1420a7d90()
{
    return 1;
}
}   // namespace f4m_1420a7d90

// @f4 0x1420a7da0
namespace f4m_1420a7da0 {
namespace Scaleform { namespace GFx { class ASString; } }
namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Instances {
namespace fl {
class QName {
public:
    class Scaleform::GFx::ASString const & GetLocalName() const;
};
}
}
}
}
}

class Scaleform::GFx::ASString const & Scaleform::GFx::AS3::Instances::fl::QName::GetLocalName() const
{
    return *reinterpret_cast<class Scaleform::GFx::ASString const*>(reinterpret_cast<const char*>(this) + 0x40);
}
}   // namespace f4m_1420a7da0

// @f4 0x1420a7db0
namespace f4m_1420a7db0 {
struct Log;

struct LogState
{
    uint8_t pad0[0x20];
    Log* pLog;
};

struct LoadStates
{
    uint8_t pad0[0x18];
    LogState* pLog;

    Log* FUN_1420a7db0() const;
};

Log* FUN_1421afab0();

Log* LoadStates::FUN_1420a7db0() const
{
    if (pLog != 0)
    {
        if (pLog->pLog != 0)
        {
            return pLog->pLog;
        }
        return FUN_1421afab0();
    }
    return 0;
}
}   // namespace f4m_1420a7db0

// @f4 0x1420a7dd0
namespace f4m_1420a7dd0 {
// src: PC_PDB_2019 0x1420a7dd0
//
// Scaleform::GFx::LogState::GetLog: the log the state holds, or what the log
// base hands back when nothing has been cached yet.

namespace Scaleform
{
	class Log;

	namespace GFx
	{
		class LogState;

		// The log a state falls back to while it has none of its own.
		Log* FUN_1421afab0(const LogState* a_pState);

		// A reference-counted pointer to an engine object.
		template <class T>
		class Ptr
		{
		public:
			operator T*() const
			{
				return m_pObject;
			}

			T* m_pObject;
		};

		class LogState
		{
		public:
			Log* GetLog() const;

			char     m_pad[0x20];   // the state header and the log base
			Ptr<Log> pLog;          // +0x20
		};
	}
}

Scaleform::Log* Scaleform::GFx::LogState::GetLog() const
{
	if (pLog)
		return pLog;
	return FUN_1421afab0(this);
}
}   // namespace f4m_1420a7dd0

// @f4 0x1420a7de0
namespace f4m_1420a7de0 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct MovieRoot;
struct Object2;
struct Object3;

struct MovieRoot
{
    void* GetLog() const;
    uint8_t pad0[0x10];
    Object2* m10; // +0x10
};

struct Object2
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

struct Object3
{
    void* m0; // +0x0
};

void* FUN_14210ec90(void*);
Object3* FUN_142129fc0(void*, void*);

// src: PC_PDB_2019 0x1420a7de0
void* MovieRoot::GetLog() const
{
    void* tmp;
    Object3* result = (Object3*)(FUN_142129fc0(&this->m10->m10, &tmp));
    void* value4 = result->m0;
    if (tmp != 0)
    {
        void* value2 = result->m0;
        FUN_14210ec90(tmp);
        value4 = value2;
    }
    return value4;
}
}   // namespace f4m_1420a7de0

// @f4 0x1420a7e30
namespace f4m_1420a7e30 {
extern "C" void FUN_14210ec90(void* self);
extern "C" void* FUN_14212a020(void* bag, void** out);

struct RefCountVImpl { void Release() { FUN_14210ec90(this); } };
struct LogState { void* data; };

struct StateBag {
    void* GetLogState(RefCountVImpl** out) { return FUN_14212a020(this, (void**)out); }
};

// The context at MovieRoot+0x10 contains the state bag at +0x10.
struct RootContext {
    void* unk00;
    void* unk08;
    StateBag bag;
};

struct MovieRoot {
    void* unk00;
    void* unk08;
    RootContext* ctx;
};

// Returns the log state held by the movie root's state bag.
LogState* FUN_1420a7e30(MovieRoot* self)
{
    RefCountVImpl* holder;
    StateBag* bag = &self->ctx->bag;
    LogState** result = (LogState**)bag->GetLogState(&holder);
    LogState* state = *result;
    if (holder) holder->Release();
    return state;
}
}   // namespace f4m_1420a7e30

// @f4 0x1420a7eb0
namespace f4m_1420a7eb0 {
// The scale applied to the translation column of a 3D matrix value.
extern const float DAT_142c54428;

namespace Scaleform
{
namespace Render
{
template <class T> struct Matrix3x4Data
{
    T M[3][4];
};

template <class T> struct Matrix3x4 : Matrix3x4Data<T>
{
};
} // namespace Render

namespace GFx
{
class Value
{
public:
    class ObjectInterface;
};

// src: reasoned - the matrix source behind a value, called through its vtable
struct MatrixProvider;
struct MatrixProviderVtbl
{
    void* unknown00[4];
    const Render::Matrix3x4<float>* (*GetMatrix)(const MatrixProvider* pthis);
};

struct MatrixProvider
{
    const MatrixProviderVtbl* pVtbl;
};

// src: reasoned - the AS3 object a value refers to, as far as this query reads it
struct AS3ValueObject
{
    unsigned char unknown00[0x70];
    unsigned char Flags;          // +0x70
    unsigned char unknown71[7];
    int Type;                     // +0x78
};

// src: reasoned - the object pointers carried by a value's payload
struct ValueData
{
    unsigned char unknown00[0x28];
    AS3ValueObject* pObject;      // +0x28
    unsigned char unknown30[0x30];
    MatrixProvider* pSource;      // +0x60
};

class Value::ObjectInterface
{
public:
    // src: PC_PDB_2019 0x1420a7eb0
    bool GetMatrix3D(void* pdata, Render::Matrix3x4<float>* pmat) const;
};

bool Value::ObjectInterface::GetMatrix3D(void* pdata, Render::Matrix3x4<float>* pmat) const
{
    const ValueData* pvalue = static_cast<const ValueData*>(pdata);
    const AS3ValueObject* pobject = pvalue->pObject;

    bool is3D = (pobject->Flags & 0x20) == 0;
    if ((unsigned int)(pobject->Type - 17) >= 0xC || !is3D)
        return false;

    const MatrixProvider* psource = pvalue->pSource;
    const Render::Matrix3x4<float>* psrc = psource->pVtbl->GetMatrix(psource);

    const float scale = DAT_142c54428;
    Render::Matrix3x4<float> result = *psrc;
    result.M[0][3] = result.M[0][3] * scale;
    result.M[1][3] = result.M[1][3] * scale;
    result.M[2][3] = result.M[2][3] * scale;
    *pmat = result;
    return true;
}
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1420a7eb0

// @f4 0x1420a7ff0
namespace f4m_1420a7ff0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x28];
    Object2* m28; // +0x28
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
};


void FUN_1420a7ff0(Object* apArg1)
{
    apArg1->m28->vf14();
}
}   // namespace f4m_1420a7ff0
