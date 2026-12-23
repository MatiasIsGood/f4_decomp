// src/f4staging/f4blk_1420a0000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x1420a6000
namespace f4m_1420a6000 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

void FUN_14210ebf0(void* object);
void FUN_14210ec90(void* object);

struct FillStyleType
{
    uint32_t unknown000;
    uint8_t unknown004[4];
    void* unknown008;
};

struct ShapeData
{
    uint8_t unknown000[0x18];
    FillStyleType* fills;
};

void FUN_1420a6000(const ShapeData* object, uint32_t index, FillStyleType* style)
{
    FillStyleType* source = &object->fills[index - 1];
    style->unknown000 = source->unknown000;
    if (source->unknown008)
        FUN_14210ebf0(source->unknown008);
    if (style->unknown008)
        FUN_14210ec90(style->unknown008);
    style->unknown008 = source->unknown008;
}
}   // namespace f4m_1420a6000

// @f4 0x1420a6050
namespace f4m_1420a6050 {
struct Obj_1420a6050
{
    char pad[32];
    int f;
    int FUN_1420a6050();
};

int Obj_1420a6050::FUN_1420a6050()
{
    return f;
}
}   // namespace f4m_1420a6050

// @f4 0x1420a6060
namespace f4m_1420a6060 {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *FUN_1420a6060();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::FUN_1420a6060()
{
    return form;
}
}   // namespace f4m_1420a6060

// @f4 0x1420a6070
namespace f4m_1420a6070 {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *FUN_1420a6070();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::FUN_1420a6070()
{
    return form;
}
}   // namespace f4m_1420a6070

// @f4 0x1420a6080
namespace f4m_1420a6080 {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *FUN_1420a6080();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::FUN_1420a6080()
{
    return form;
}
}   // namespace f4m_1420a6080

// @f4 0x1420a6090
namespace f4m_1420a6090 {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *FUN_1420a6090();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::FUN_1420a6090()
{
    return form;
}
}   // namespace f4m_1420a6090

// @f4 0x1420a60a0
namespace f4m_1420a60a0 {
struct Object;

struct Object
{
    uint8_t pad0[0x110];
    void* m110; // +0x110
};


void* FUN_1420a60a0(Object* apArg1)
{
    return apArg1->m110;
}
}   // namespace f4m_1420a60a0

// @f4 0x1420a60b0
namespace f4m_1420a60b0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x58];
    void* m58; // +0x58
};

struct Object2
{
    void* m0; // +0x0
};


Object2* FUN_1420a60b0(Object* apArg1, Object2* apArg2)
{
    apArg2->m0 = apArg1->m58;
    return apArg2;
}
}   // namespace f4m_1420a60b0

// @f4 0x1420a60c0
namespace f4m_1420a60c0 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

struct NestedTraits
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual uint32_t unknown030();
};

struct RTraits
{
    uint8_t unknown000[0x90];
    NestedTraits* nestedTraits;
};

uint32_t FUN_1420a60c0(const RTraits* object)
{
    NestedTraits* nestedTraits = object->nestedTraits;
    if (nestedTraits != nullptr)
        return nestedTraits->unknown030();
    return 0x40;
}
}   // namespace f4m_1420a60c0

// @f4 0x1420a60e0
namespace f4m_1420a60e0 {
// src: PC_PDB_2019 0x1420a60e0
namespace Scaleform {
namespace GFx {
namespace AS3 {
class Traits {
public:
    virtual unsigned int GetFixedMemSize() const;
};
}
}
}

unsigned int Scaleform::GFx::AS3::Traits::GetFixedMemSize() const
{
    return *reinterpret_cast<const unsigned int*>(reinterpret_cast<const char*>(this) + 0x68);
}
}   // namespace f4m_1420a60e0

// @f4 0x1420a60f0
namespace f4m_1420a60f0 {
// Return the qword stored at offset 0x60 of the object.
struct SettingHolder {
    uint64_t field00;
    uint64_t field08;
    uint64_t field10;
    uint64_t field18;
    uint64_t field20;
    uint64_t field28;
    uint64_t field30;
    uint64_t field38;
    uint64_t field40;
    uint64_t field48;
    uint64_t field50;
    uint64_t field58;
    uint64_t field60;
};

uint64_t FUN_1420a60f0(SettingHolder* self) {
    return self->field60;
}
}   // namespace f4m_1420a60f0

// @f4 0x1420a6100
namespace f4m_1420a6100 {
namespace Scaleform {
namespace GFx {
class ButtonRecord {
public:
    unsigned char GetFlags() const;
};
}
}

unsigned char Scaleform::GFx::ButtonRecord::GetFlags() const
{
    return *reinterpret_cast<const unsigned char*>(reinterpret_cast<const char*>(this) + 0x54);
}
}   // namespace f4m_1420a6100

// @f4 0x1420a6110
namespace f4m_1420a6110 {
struct Record_1420a6110
{
    unsigned __int64 unk00;
    unsigned short unk08;
    unsigned short value;
};
unsigned short FUN_1420a6110(const Record_1420a6110* record)
{
    return record->value;
}
}   // namespace f4m_1420a6110

// @f4 0x1420a6120
namespace f4m_1420a6120 {
struct HeapRegion_1420a6120;

struct HeapPageLookup_1420a6120 {
    uint8_t unk00[0x28];
    void* slots[1];                    
};

struct HeapRegion_1420a6120 {
    uint8_t unk00[0x20];
    HeapPageLookup_1420a6120* lookup;  
};

struct HeapSlotOwner_1420a6120 {
    uint8_t unk00[0x0a];
    uint16_t value;                    
};

uint16_t FUN_1420a6120(void* block)
{
    uintptr_t address = (uintptr_t)block;
    HeapRegion_1420a6120* region = (HeapRegion_1420a6120*)(address & 0xfffffffffffff000ULL);
    int64_t offset = (int64_t)(address - (uintptr_t)region - 0x38);
    int64_t index = offset / 56;
    HeapSlotOwner_1420a6120* owner = (HeapSlotOwner_1420a6120*)region->lookup->slots[(uint32_t)(index)];
    return owner->value;
}
}   // namespace f4m_1420a6120

// @f4 0x1420a6160
namespace f4m_1420a6160 {
int64_t FUN_1420a6160(int64_t argument1,uint64_t argument2)
{
  return (uint64_t)*(uint8_t *)((argument2 & 0xffffffff) + 0x2f54 + argument1) * 0x60 + 0x2950 + argument1;
}
}   // namespace f4m_1420a6160

// @f4 0x1420a6180
namespace f4m_1420a6180 {
// src: PC_PDB_2019 0x1420a6180

namespace Scaleform
{
    namespace GFx
    {
        // The movie; its per-controller focus group indexes sit at 0x2f54.
        class MovieImpl
        {
        public:
            unsigned int GetFocusGroupIndex(unsigned int controllerIdx) const;

        private:
            uint8_t m_reserved[0x2f54];
            unsigned char FocusGroupIndexes[16];
        };

        // src: PC_PDB_2019 0x1420a6180
        unsigned int MovieImpl::GetFocusGroupIndex(unsigned int controllerIdx) const
        {
            return FocusGroupIndexes[controllerIdx];
        }
    }
}
}   // namespace f4m_1420a6180

// @f4 0x1420a6330
namespace f4m_1420a6330 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace Scaleform
{
namespace GFx
{
class FontManager;

class InteractiveObject
{
public:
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
    virtual Scaleform::GFx::FontManager* unknown218();
};

class DisplayObjectBase
{
public:
    uint8_t unknown000[0x38];
    InteractiveObject* pParent;
};
}
}

Scaleform::GFx::FontManager* FUN_1420a6330(const Scaleform::GFx::DisplayObjectBase* object)
{
    Scaleform::GFx::InteractiveObject* parent = object->pParent;
    if (parent != nullptr)
        return parent->unknown218();
    return nullptr;
}
}   // namespace f4m_1420a6330

// @f4 0x1420a6350
namespace f4m_1420a6350 {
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
};


void FUN_1420a6350(Object* apArg1)
{
    apArg1->m28->vf4();
}
}   // namespace f4m_1420a6350

// @f4 0x1420a6360
namespace f4m_1420a6360 {
extern bool DAT_143866608;

namespace Scaleform {
namespace GFx {
namespace AS3 {
class VMAppDomain;

class VMAbcFile {
public:
    VMAppDomain& GetAppDomain() const
    {
        return **reinterpret_cast<VMAppDomain* const*>(reinterpret_cast<const char*>(this) + 0x30);
    }
};

class CallFrame {
public:
    const VMAbcFile& GetFile() const
    {
        return **reinterpret_cast<VMAbcFile* const*>(reinterpret_cast<const char*>(this) + 0x28);
    }
};
}
}

template <class T, unsigned PageShift, unsigned PagePoolSize, unsigned Stat> class ArrayPagedCC;

template <> class ArrayPagedCC<GFx::AS3::CallFrame, 6, 64, 329> {
    typedef GFx::AS3::CallFrame CallFrame;

public:
    size_t GetSize() const
    {
        return *reinterpret_cast<const size_t*>(reinterpret_cast<const char*>(this) + 0x08);
    }

    const CallFrame& Back() const
    {
        const size_t index = GetSize() - 1;
        const char* const* pages =
            *reinterpret_cast<const char* const* const*>(reinterpret_cast<const char*>(this) + 0x20);
        const size_t framesPerPage = 64;
        const size_t frameSize = 0x88;
        return *reinterpret_cast<const CallFrame*>(pages[index / framesPerPage] +
                                                   index % framesPerPage * frameSize);
    }
};

namespace GFx {
namespace AS3 {
class VM {
    const ArrayPagedCC<CallFrame, 6, 64, 329>& GetCallStack() const
    {
        return *reinterpret_cast<const ArrayPagedCC<CallFrame, 6, 64, 329>*>(
            reinterpret_cast<const char*>(this) + 0xe8);
    }

    VMAppDomain& GetCurrentDomain() const
    {
        return **reinterpret_cast<VMAppDomain* const*>(reinterpret_cast<const char*>(this) + 0x1a0);
    }

public:
    VMAppDomain& GetFrameAppDomain() const;
};

// src: PC_PDB_2019 0x1420a6360
VMAppDomain& VM::GetFrameAppDomain() const
{
    if (GetCallStack().GetSize() != 0 && DAT_143866608)
        return GetCallStack().Back().GetFile().GetAppDomain();
    return GetCurrentDomain();
}
}
}
}
}   // namespace f4m_1420a6360

// @f4 0x1420a63b0
namespace f4m_1420a63b0 {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int FUN_1420a63b0();
};

int BGSActionData::FUN_1420a63b0() {
    return 0;
}
}   // namespace f4m_1420a63b0

// @f4 0x1420a63c0
namespace f4m_1420a63c0 {
// src: PC_PDB_2019 0x1420a63c0

namespace Scaleform
{

class String
{
};

// A reference-counted pointer; only the wrapped pointer is read here.
template <typename T>
class Ptr
{
public:
    T* m_pObject;  // 0x00
};

namespace GFx
{

// The display container the stage forwards to; only the frame-label slot is described.
class DisplayObjContainer
{
public:
    virtual void V000();
    virtual void V001();
    virtual void V002();
    virtual void V003();
    virtual void V004();
    virtual void V005();
    virtual void V006();
    virtual void V007();
    virtual void V008();
    virtual void V009();
    virtual void V010();
    virtual void V011();
    virtual void V012();
    virtual void V013();
    virtual void V014();
    virtual void V015();
    virtual void V016();
    virtual void V017();
    virtual void V018();
    virtual void V019();
    virtual void V020();
    virtual void V021();
    virtual void V022();
    virtual void V023();
    virtual void V024();
    virtual void V025();
    virtual void V026();
    virtual void V027();
    virtual void V028();
    virtual void V029();
    virtual void V030();
    virtual void V031();
    virtual void V032();
    virtual void V033();
    virtual void V034();
    virtual void V035();
    virtual void V036();
    virtual void V037();
    virtual void V038();
    virtual void V039();
    virtual void V040();
    virtual void V041();
    virtual void V042();
    virtual void V043();
    virtual void V044();
    virtual void V045();
    virtual void V046();
    virtual void V047();
    virtual void V048();
    virtual void V049();
    virtual void V050();
    virtual void V051();
    virtual void V052();
    virtual void V053();
    virtual void V054();
    virtual void V055();
    virtual void V056();
    virtual void V057();
    virtual void V058();
    virtual void V059();
    virtual void V060();
    virtual void V061();
    virtual void V062();
    virtual void V063();
    virtual void V064();
    virtual void V065();
    virtual void V066();
    virtual void V067();
    virtual void V068();
    virtual void V069();
    virtual void V070();
    virtual void V071();
    virtual void V072();
    virtual void V073();
    virtual void V074();
    virtual void V075();
    virtual void V076();
    virtual void V077();
    virtual void V078();
    virtual void V079();
    virtual void V080();
    virtual void V081();
    virtual void V082();
    virtual void V083();
    virtual void V084();
    virtual void V085();
    virtual void V086();
    virtual void V087();
    virtual void V088();
    virtual void V089();
    virtual void V090();
    virtual void V091();
    virtual void V092();
    virtual void V093();
    virtual void V094();
    virtual void V095();
    virtual void V096();
    virtual void V097();
    virtual void V098();
    virtual void V099();
    virtual void V100();
    virtual void V101();
    virtual void V102();
    virtual void V103();
    virtual void V104();
    virtual void V105();
    virtual void V106();
    virtual void V107();
    virtual void V108();
    virtual const Scaleform::String* GetFrameLabel(unsigned int fr, unsigned int* pdestfr);  // 0x368
};

namespace AS3
{

class Stage
{
public:
    virtual const Scaleform::String* GetFrameLabel(unsigned int fr, unsigned int* pdestfr) const;

    unsigned char m_unk000[0x108];         // 0x000
    Scaleform::Ptr<DisplayObjContainer> pRoot;  // 0x110
};

const Scaleform::String* Stage::GetFrameLabel(unsigned int fr, unsigned int* pdestfr) const
{
    if (pRoot.m_pObject)
        return pRoot.m_pObject->GetFrameLabel(fr, pdestfr);

    return 0;
}

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform
}   // namespace f4m_1420a63c0

// @f4 0x1420a63e0
namespace f4m_1420a63e0 {
struct Object_1420a63e0
{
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
    virtual void unkb0(void* firstArgument, void* secondArgument);
};

struct Holder_1420a63e0
{
    uint64_t unk00;
    uint64_t unk08;
    Object_1420a63e0* unk10;
};

void FUN_1420a63e0(Holder_1420a63e0* holder, void* firstArgument, void* secondArgument)
{
    Object_1420a63e0* object = holder->unk10;
    uint64_t raw = (uint64_t)object;
    if (object == 0)
        raw = holder->unk08;
    if ((raw & 1) != 0)
        raw -= 1;
    if (raw == 0)
        return;
    Object_1420a63e0* target = object;
    if (target == 0)
        target = (Object_1420a63e0*)holder->unk08;
    if (((uintptr_t)target & 1) != 0)
        target = (Object_1420a63e0*)((uintptr_t)target - 1);
    target->unkb0(firstArgument, secondArgument);
}
}   // namespace f4m_1420a63e0

// @f4 0x1420a6420
namespace f4m_1420a6420 {
// Stand-in for the object whose layout is not yet in the shared headers:
// the only known member is a pointer at offset 0x20.
class Object20
{
public:
    char unk00;
    char unk01;
    char unk02;
    char unk03;
    char unk04;
    char unk05;
    char unk06;
    char unk07;
    char unk08;
    char unk09;
    char unk0A;
    char unk0B;
    char unk0C;
    char unk0D;
    char unk0E;
    char unk0F;
    char unk10;
    char unk11;
    char unk12;
    char unk13;
    char unk14;
    char unk15;
    char unk16;
    char unk17;
    char unk18;
    char unk19;
    char unk1A;
    char unk1B;
    char unk1C;
    char unk1D;
    char unk1E;
    char unk1F;
    void * unk20;

    void * FUN_1420a6420();
};

// FUN_1420a6420: returns the pointer stored at offset 0x20 of the object.
void * Object20::FUN_1420a6420()
{
    return this->unk20;
}
}   // namespace f4m_1420a6420

// @f4 0x1420a6430
namespace f4m_1420a6430 {
// FUN_1420a6430: reads a 32-bit value at the object's first field and
// returns it.
int FUN_1420a6430(int* self)
{
    return *self;
}
}   // namespace f4m_1420a6430

// @f4 0x1420a6700
namespace f4m_1420a6700 {
extern "C" {
void* FUN_142194020(void* pFunctionTraits);
void* FUN_1420cc3a0(void* vm, void* file, const void* multiname);
void* FUN_1420ae460(void* traits);
void* FUN_1420a6440(void* vm, const void* thunk, void* appDomain);
}

namespace Scaleform {
namespace GFx {
namespace AS3 {

namespace Abc {
struct Multiname {
    char unused[16];
};
struct MethodInfo {
    int Reserved;
    int RetTypeInd;
};
struct ConstPool {
    char before[0xb0];
    Multiname* Multinames;
    char between[0x28];
    MethodInfo** Methods;
};
}

struct VMFile {
    char before[0x98];
    Abc::ConstPool* pConstPool;
};

struct VTable {
    void* unused;
    void* Methods;
};

class GASRefCountBase {
public:
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual VMFile& GetFile();
};

class Traits {
public:
    VTable& GetVT() const;
};

struct ThunkInfo {
    char unused[0x48];
};

struct VMAppDomain {
    char unused[8];
};

class Value {
public:
    unsigned int Flags;
    unsigned int reserved;
    void* Bonus;
    union {
        void* pThunk;
        int VInt;
        unsigned int VUInt;
    } v1;
    union {
        Traits* pTraits;
        GASRefCountBase* pObj;
    } v2;
};

struct FunctionObject {
    char before[0x28];
    void* pFunctionTraits;
    char between[0x18];
    const ThunkInfo* pThunk;

    const ThunkInfo& GetThunk() const { return *pThunk; }
};

class FunctionTraits {
public:
    char before[0xf8];
    VMFile* pFile;
};

class InstanceTraits {
public:
    char unused[0xd0];
};

class ClassTraits {
public:
    char before[0xc8];
    InstanceTraits* pInstanceTraits;
};

class VM {
public:
    char before[0x1d8];
    ClassTraits* TraitsObject;

    __forceinline InstanceTraits& GetMethodReturnType(const Value& method)
    {
        GASRefCountBase* obj = method.v2.pObj;
        int index = method.v1.VInt;
        VMFile* file = &obj->GetFile();
        Abc::ConstPool* pool = file->pConstPool;
        Abc::MethodInfo* info = pool->Methods[index];
        const Abc::Multiname& name = pool->Multinames[info->RetTypeInd];
        ClassTraits* found = (ClassTraits*)FUN_1420cc3a0(this, file, &name);
        return found ? *found->pInstanceTraits : *TraitsObject->pInstanceTraits;
    }
};

}
}
}

extern "C" void* FUN_1420a6700(void* vm, const void* valuePtr, void* appDomain)
{
    int kind = (int)(((const Scaleform::GFx::AS3::Value*)valuePtr)->Flags & 0x1f);
    Scaleform::GFx::AS3::VMAppDomain* domain = (Scaleform::GFx::AS3::VMAppDomain*)appDomain;
    const Scaleform::GFx::AS3::Value& value = *(const Scaleform::GFx::AS3::Value*)valuePtr;
    Scaleform::GFx::AS3::VM* self = (Scaleform::GFx::AS3::VM*)vm;

    switch (kind) {
    case 14: {
        Scaleform::GFx::AS3::FunctionObject* functionObject =
            (Scaleform::GFx::AS3::FunctionObject*)value.v1.pThunk;
        Scaleform::GFx::AS3::FunctionTraits* function =
            (Scaleform::GFx::AS3::FunctionTraits*)functionObject->pFunctionTraits;
        const Scaleform::GFx::AS3::Abc::Multiname& name =
            *(const Scaleform::GFx::AS3::Abc::Multiname*)FUN_142194020(function);
        function = (Scaleform::GFx::AS3::FunctionTraits*)functionObject->pFunctionTraits;
        Scaleform::GFx::AS3::VMFile* file = function->pFile;
        Scaleform::GFx::AS3::ClassTraits* found =
            (Scaleform::GFx::AS3::ClassTraits*)FUN_1420cc3a0(self, file, &name);
        return found ? found->pInstanceTraits : self->TraitsObject->pInstanceTraits;
    }
    case 7:
    case 17: {
        Scaleform::GFx::AS3::VTable* table =
            (Scaleform::GFx::AS3::VTable*)FUN_1420ae460(value.v2.pTraits);
        const Scaleform::GFx::AS3::Value& method =
            ((const Scaleform::GFx::AS3::Value*)table->Methods)[value.v1.VUInt];
        if ((method.Flags & 0x1f) == 6)
            return &self->GetMethodReturnType(method);
        if (kind != 7 && kind != 17) {
            if ((int)kind & 1)
                return self->TraitsObject->pInstanceTraits;
            else
                return self->TraitsObject->pInstanceTraits;
        }
        return FUN_1420a6440(self, method.v1.pThunk, domain);
    }
    case 6:
        return &self->GetMethodReturnType(value);
    case 5:
    case 16:
        return FUN_1420a6440(self, value.v1.pThunk, domain);
    case 15: {
        Scaleform::GFx::AS3::FunctionObject* functionObject =
            (Scaleform::GFx::AS3::FunctionObject*)value.v1.pThunk;
        return FUN_1420a6440(self, &functionObject->GetThunk(), domain);
    }
    default:
        return self->TraitsObject->pInstanceTraits;
    }
}
}   // namespace f4m_1420a6700

// @f4 0x1420a6850
#pragma push_macro("SF_INLINE")
namespace f4m_1420a6850 {
// Scaleform's SF_INLINE (Kernel/SF_Types.h) is __forceinline under MSVC
#define SF_INLINE __forceinline

// Scaleform::String::InitStruct vftable
extern const void* const DAT_142eaf310[];

namespace Scaleform
{
    typedef unsigned __int64 UPInt;
    typedef long SInt32;
    typedef unsigned long UInt32;

    template <class T>
    class Pickable
    {
    public:
        explicit Pickable(T* p) : pV(p) {}
        T* GetPtr() const { return pV; }
        T* operator->() const { return pV; }

        T* pV;
    };

    template <class C>
    class Ptr
    {
    public:
        C* pObject;
    };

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

    struct ArrayDefaultPolicy
    {
        UPInt Capacity;
    };

    template <class T, int SID>
    struct AllocatorDH
    {
    };

    template <class T>
    inline T* Construct(void* p, const T& source)
    {
        return ::new (p) T(source);
    }

    template <class T, class Allocator, class SizePolicy>
    struct ArrayDataBase
    {
        typedef T ValueType;

        void ResizeNoConstruct(const void* pheapAddr, UPInt newSize);

        T* Data;
        UPInt Size;
        SizePolicy Policy;
    };

    template <class T>
    inline T* Construct(void* p)
    {
        return ::new (p) T();
    }

    template <class T>
    SF_INLINE void ConstructArray(void* p, UPInt count)
    {
        UPInt i;
        T* pdata = (T*)p;
        for (i = 0; i < count; ++i, ++pdata)
            Construct<T>(pdata);
    }

    template <class T, class Allocator, class SizePolicy>
    struct ArrayDataDH : public ArrayDataBase<T, Allocator, SizePolicy>
    {
        SF_INLINE void Resize(UPInt newSize)
        {
            UPInt oldSize = this->Size;
            this->ResizeNoConstruct(pHeap, newSize);
            if (newSize > oldSize)
                ConstructArray<T>(this->Data + oldSize, newSize - oldSize);
        }

        void PushBack(const T& val)
        {
            this->ResizeNoConstruct(pHeap, this->Size + 1);
            Construct(this->Data + this->Size - 1, val);
        }

        MemoryHeap* pHeap;
    };

    template <class ArrayData>
    class ArrayBase
    {
    public:
        typedef typename ArrayData::ValueType ValueType;

        UPInt GetSize() const { return Data.Size; }
        const ValueType& operator[](UPInt index) const { return Data.Data[index]; }
        ValueType& Back() { return Data.Data[Data.Size - 1]; }
        SF_INLINE void PopBack() { Data.Resize(Data.Size - 1); }
        void PushBack(const ValueType& val) { Data.PushBack(val); }
        ValueType Pop();

        ArrayData Data;
    };

    template <class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
    class ArrayDH : public ArrayBase<ArrayDataDH<T, AllocatorDH<T, SID>, SizePolicy> >
    {
    };

    namespace Alg
    {
        template <class T>
        inline T Min(T a, T b) { return (a < b) ? a : b; }
    }

    class MsgFormat;

    class StringDataPtr
    {
    public:
        const char* ToCStr() const { return pStr; }
        UPInt GetSize() const { return Size; }

        const char* pStr;
        UPInt Size;
    };

    class Formatter
    {
    public:
        virtual ~Formatter();
        virtual void vf08();
        virtual void vf10();
        virtual void Convert();

        MsgFormat* pParentFmt;
        bool IsConverted;
    };

    // stand-in without virtuals: the game's InitStruct vftable (DAT_142eaf310) has no symbol-map
    // name, so the dtor stores it by hand.
    class String
    {
    public:
        class InitStruct
        {
        public:
            ~InitStruct() { vfptr = DAT_142eaf310; }

            const void* const* vfptr;
        };
    };

    class NumericBase
    {
    public:
        unsigned int Precision : 5;
        unsigned int Width : 5;
        char PrefixChar : 7;
        char SeparatorChar : 7;
        bool ShowSign : 1;
        bool BigLetters : 1;
        bool BlankPrefix : 1;
        bool AlignLeft : 1;
        bool SharpSign : 1;
        char* ValueStr;
    };

    class LongFormatter : public Formatter, public String::InitStruct, public NumericBase
    {
    public:
        LongFormatter(unsigned long val);
        LongFormatter(long val);

        virtual void Convert();
        UPInt FUN_1421b8720() const;

        void SetBase(unsigned base) { Base = base; }
        void SetBigLetters(bool v) { BigLetters = v; }
        // returns the formatted text; the out-of-line helper has no symbol-map name
        StringDataPtr FUN_1421b8660() const;
        const char* ToCStr() const { return ValueStr; }

        unsigned int Base : 5;
        const bool SignedValue : 1;
        bool IsLongLong : 1;
        const __int64 Value;
        char Buff[29];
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

            void Append(const char* str, UPInt len);

            ~ASString() { pNode->Release(); }

            ASStringNode* pNode;
        };

        class ASStringManager
        {
        public:
            ASStringNode* CreateConstStringNode(const char* pstr, UPInt length, unsigned long stringFlags);
            ASStringNode* CreateStringNode(const char* pstr, UPInt length);
            ASString CreateString(const char* pstr, UPInt length) { return ASString(CreateStringNode(pstr, length)); }
            ASString CreateConstString(const char* pstr, UPInt length, unsigned long stringFlags = 0)
            {
                return ASString(CreateConstStringNode(pstr, length, stringFlags));
            }
            ASString CreateConstString(const char* pstr) { return CreateConstString(pstr, strlen(pstr)); }
        };

        namespace AS3
        {
            class StringManager
            {
            public:
                ASString CreateConstString(const char* pstr) { return pStringManager->CreateConstString(pstr); }
                ASString CreateString(const char* pstr, UPInt length) { return pStringManager->CreateString(pstr, length); }
                const ASString& GetBuiltin(int ind) const { return reinterpret_cast<const ASString&>(Builtins[ind]); }

                ASStringNode* Builtins[65];
                ASStringManager* pStringManager;
            };

            namespace InstanceTraits
            {
                class Traits;
            }

            namespace ClassTraits
            {
                class Function;
            }

            struct ThunkInfo;

            // stand-in: only the fields reached here
            class VM
            {
            public:
                enum ErrorID
                {
                    eInvalidRadixError = 1003,
                    eInvokeOnIncompatibleObjectError = 1004,
                    eOutOfRangeError = 1125,
                    eVectorFixedError = 1126
                };

                class Error
                {
                public:
                    Error(ErrorID id, VM& vm);

                    int ID;
                    ASString Message;
                };

                StringManager& GetStringManager() const { return StringManagerRef; }
                ClassTraits::Function& GetClassTraitsFunction() const;
                void ThrowUninitializedError(const Error& e);
                // ThrowRangeError is folded into this name in the symbol map
                void ThrowSecurityError(const Error& e);

                void* unk00[2];
                StringManager& StringManagerRef;
            };

            class Object;

            struct WeakProxy
            {
                int RefCount;
            };

            struct StrNode
            {
                void* unk00[3];
                unsigned RefCount;
            };

            struct RefCounted
            {
                enum
                {
                    Mask_Flags = 0x70400000
                };

                void AddRef()
                {
                    ++RefCount;
                    RefCount &= ~Mask_Flags;
                }

                void* unk00[4];
                unsigned RefCount;
            };

            class CheckResult
            {
            public:
                CheckResult(bool result) : Result(result) {}
                ~CheckResult() {}
                operator bool() const { return Result; }

                bool Result;
            };

            class Value
            {
            public:
                enum KindType
                {
                    kUndefined = 0,
                    kNumber = 4,
                    kThunk = 5,
                    kVTableIndTraits = 7,
                    kInstanceTraits = 8,
                    kString = 10,
                    kNamespace = 11,
                    kObject = 12,
                    kClass = 13,
                    kFunction = 14,
                    kThunkFunction = 15,
                    kThunkClosure = 16,
                    kVTableIndClosure = 17
                };
                typedef double Number;

                Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value)
                {
                    if (IsRefCounted())
                        AddRef();
                }
                ~Value()
                {
                    if (IsRefCounted())
                    {
                        if (IsWeakRef())
                        {
                            WeakProxy* p = (WeakProxy*)Bonus;
                            if (--p->RefCount == 0)
                                DAT_146577eb0->Free(p);
                        }
                        else
                            ReleaseInternal();
                    }
                }

                Value() : Flags(kUndefined), Bonus(0) {}
                Value(InstanceTraits::Traits& tr) { Bonus = 0; Flags = kInstanceTraits; value.VS.VObj1 = (RefCounted*)&tr; }

                void Assign(const ASString& v);
                __declspec(noalias) void Assign(const Value& other);
                bool IsRefCounted() const { return GetKind() > 9; }
                bool IsWeakRef() const { return (Flags & 0x200) != 0; }
                void SetWith() { Flags |= 0x100; }

            private:
                void AddRef() const
                {
                    if (IsWeakRef())
                    {
                        ++((WeakProxy*)Bonus)->RefCount;
                        return;
                    }
                    switch (GetKind())
                    {
                    case kString:
                        ++value.VStrS.VStr->RefCount;
                        break;
                    case kNamespace:
                    case kObject:
                    case kClass:
                    case kFunction:
                    case kThunkFunction:
                        if (value.VS.VObj1)
                            value.VS.VObj1->AddRef();
                        break;
                    case kThunkClosure:
                    case kVTableIndClosure:
                        if (value.VS.VObj2)
                            value.VS.VObj2->AddRef();
                        break;
                    default:
                        break;
                    }
                }
                void ReleaseWeakRef()
                {
                    WeakProxy* p = (WeakProxy*)Bonus;
                    if (--p->RefCount == 0)
                        DAT_146577eb0->Free(p);
                }
                __declspec(noalias) void ReleaseInternal();

            public:
                KindType GetKind() const { return static_cast<KindType>(Flags & 0x1F); }
                bool IsUndefined() const { return GetKind() == kUndefined; }
                bool IsNumber() const { return GetKind() == kNumber; }
                Number AsNumber() const { return value.VNumber; }
                CheckResult Convert2UInt32(unsigned long& result) const;
                CheckResult Convert2Int32(long& result) const;
                void Pick(Object* v);

                unsigned Flags;
                void* Bonus;
                union
                {
                    unsigned VUInt;
                    void* VPtr;
                    double VNumber;
                    unsigned __int64 VU64[2];
                    struct
                    {
                        RefCounted* VObj1;
                        RefCounted* VObj2;
                    } VS;
                    struct
                    {
                        StrNode* VStr;
                    } VStrS;
                } value;
            };

            class Object
            {
            public:
                void* unk00[5];
                void* pTraits;
            };

            namespace Instances
            {
                namespace fl
                {
                    class Object : public AS3::Object
                    {
                    };
                }

                namespace fl_vec
                {
                    class Vector_String : public fl::Object
                    {
                    };
                }
            }

            namespace InstanceTraits
            {
                namespace fl_vec
                {
                    class Vector_String
                    {
                    public:
                        static Pickable<Instances::fl_vec::Vector_String> MakeInstance(Vector_String& t);
                    };
                }
            }

            class AbsoluteIndex
            {
            public:
                explicit AbsoluteIndex(UPInt ind) : Index(ind) {}
                UPInt Get() const { return Index; }

                UPInt Index;
            };

            namespace ClassTraits
            {
                class Traits
                {
                public:
                    InstanceTraits::Traits& GetInstanceTraits() const { return *ITraits; }

                    char unk00[0xc8];
                    InstanceTraits::Traits* ITraits;
                };
            }

            namespace ClassTraits
            {
                // stand-in: the Function class traits keep the traits of every callable kind
                class Function : public Traits
                {
                public:
                    InstanceTraits::Traits& GetThunkTraits() const { return *ThunkTraits; }
                    InstanceTraits::Traits& GetThunkFunctionTraits() const { return *ThunkFunctionTraits; }
                    InstanceTraits::Traits& GetVTableTraits() const { return *VTableTraits; }

                    InstanceTraits::Traits* ThunkTraits;
                    InstanceTraits::Traits* ThunkFunctionTraits;
                    InstanceTraits::Traits* MethodClosureTraits;
                    InstanceTraits::Traits* VTableTraits;
                };
            }

            // stand-in: only the Function class traits are reached here
            struct VMTraitsTable
            {
                char unk00[0x1e8];
                ClassTraits::Function* TraitsFunction;
            };

            inline ClassTraits::Function& VM::GetClassTraitsFunction() const { return *reinterpret_cast<const VMTraitsTable*>(this)->TraitsFunction; }

            namespace Abc
            {
                namespace Code
                {
                    enum OpCode
                    {
                        op_esc_xattr = 0x72
                    };
                }
            }

            class VMAbcFile
            {
            public:
                VM& GetVM() const { return *pVM; }

                char unk00[0x28];
                VM* pVM;
            };

            namespace TR
            {
                class State;

                struct MethodContext
                {
                    char unk00[0x28];
                    VMAbcFile* pFile;
                };
            }

            class Tracer
            {
                friend class TR::State;

            private:
                void PushNewOpCode(Abc::Code::OpCode opcode);

            public:
                void* unk00[4];
                TR::MethodContext* pContext;
            };

            namespace TR
            {
                // stand-in: only the fields reached here
                class State
                {
                public:

                private:
                    InstanceTraits::Traits& GetFunctType(const Value& value) const;

                public:

                    Tracer& GetTracer() const { return *pTracer; }
                    VMAbcFile& GetFile() const { return *GetTracer().pContext->pFile; }
                    VM& GetVM() const { return GetFile().GetVM(); }
                    void ConvertOpTo(InstanceTraits::Traits& tr) { OpStack.Back().Assign(Value(tr)); }

                    Tracer* pTracer;
                    void* unk08[6];
                    ArrayDH<Value, 2, ArrayDefaultPolicy> OpStack;
                };

                // src: PC_PDB_2019 0x1420a6850
                InstanceTraits::Traits& State::GetFunctType(const Value& value) const
                {
                    switch (value.GetKind())
                    {
                    case Value::kThunk:
                        return GetVM().GetClassTraitsFunction().GetThunkTraits();
                    case Value::kVTableIndTraits:
                    case Value::kVTableIndClosure:
                        return GetVM().GetClassTraitsFunction().GetVTableTraits();
                    case Value::kThunkClosure:
                        return GetVM().GetClassTraitsFunction().GetThunkFunctionTraits();
                    default:
                        break;
                    }
                    return GetVM().GetClassTraitsFunction().GetInstanceTraits();
                }
            }
        }
    }
}
}   // namespace f4m_1420a6850
#pragma pop_macro("SF_INLINE")

// @f4 0x1420a6ac0
namespace f4m_1420a6ac0 {
// src: PC_PDB_2019 0x1420a6ac0

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Instances {
namespace fl {

class GlobalObjectScript {
    unsigned char storage[72];
};

} // namespace fl
} // namespace Instances

struct ScopeArray {
    void*              data;
    unsigned __int64   count;
};

struct GlobalTraits {
    unsigned int       kind;
    unsigned char      pad[12];
    void*              global;
};

struct FrameRegisters {
    void*              reserved;
    GlobalTraits*      traits;
};

class CallFrame {
    unsigned char          reserved[0x18];
    FrameRegisters*        pRegisterFile;
    unsigned char          reserved2[0x18];
    ScopeArray*            pSavedScope;
public:
    Instances::fl::GlobalObjectScript* GetGlobalObject() const;
};

Instances::fl::GlobalObjectScript* CallFrame::GetGlobalObject() const
{
    ScopeArray* scope = pSavedScope;
    if (scope->count != 0)
        return (Instances::fl::GlobalObjectScript*)*((void**)((unsigned char*)scope->data + 0x10));

    GlobalTraits* traits = pRegisterFile->traits;
    switch (traits->kind & 0x1fu)
    {
    case 12:
    case 13:
    case 14:
    case 15:
        return (Instances::fl::GlobalObjectScript*)*((void**)((unsigned char*)traits + 0x10));
    default:
        return 0;
    }
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1420a6ac0

// @f4 0x1420a6af0
namespace f4m_1420a6af0 {
// src: PDB 1.10.155 (class, struct, union, enumeration, member, method and enumerator names, layouts and template arguments of the stand-in types)
namespace Scaleform
{
// src: PDB 1.10.155 (class and its first slots)
class MemoryHeap
{
public:
    virtual ~MemoryHeap();
    virtual void CreateArena(size_t, void*) = 0;
    virtual void DestroyArena(size_t) = 0;
    virtual bool ArenaIsEmpty(size_t) = 0;
    virtual MemoryHeap* CreateHeap(const char*, const void*) = 0;
    virtual void SetLimitHandler(void*) = 0;
    virtual void SetLimit(size_t) = 0;
    virtual void AddRef() = 0;
    virtual void Release() = 0;
    virtual void* Alloc(size_t, const void*) = 0;
    virtual void* Alloc(size_t, size_t, const void*) = 0;
    virtual void* Realloc(void*, size_t) = 0;
    virtual void Free(void*) = 0;
};

extern MemoryHeap* DAT_146577eb0;   // Memory::pGlobalHeap (src: PDB 1.10.155)

// src: PDB 1.10.155 (Free)
class Memory
{
public:
    static void Free(void* memory) { DAT_146577eb0->Free(memory); }
};

// src: PDB 1.10.155 (class template and its delete operator)
template <int Tag>
class NewOverrideBase
{
public:
    static void operator delete(void* ptr) { Memory::Free(ptr); }
};

// src: PDB 1.10.155 (struct, member Capacity)
struct ArrayDefaultPolicy
{
    size_t Capacity;
};

// src: PDB 1.10.155 (struct template)
template <class ElemT, int Tag>
struct AllocatorDH
{
};

// src: PDB 1.10.155 (struct template, members Data, Size and Policy)
template <class ElemT, class AllocT, class PolicyT>
struct ArrayDataBase
{
    typedef ElemT ValueType;

    ElemT* Data;
    size_t Size;
    PolicyT Policy;
};

// src: PDB 1.10.155 (struct template, base, member pHeap)
template <class ElemT, class AllocT, class PolicyT>
struct ArrayDataDH : public ArrayDataBase<ElemT, AllocT, PolicyT>
{
    void* pHeap;
};

// src: PDB 1.10.155 (class template, member Data, operator[], IsEmpty)
template <class DataT>
class ArrayBase
{
public:
    typedef typename DataT::ValueType ValueType;

    ValueType& operator[](size_t index) { return Data.Data[index]; }
    const ValueType& operator[](size_t index) const { return Data.Data[index]; }
    bool IsEmpty() const { return Data.Size == 0; }

    DataT Data;
};

// src: PDB 1.10.155 (class template, base)
template <class ElemT, int Tag, class PolicyT>
class ArrayDH : public ArrayBase<ArrayDataDH<ElemT, AllocatorDH<ElemT, Tag>, PolicyT> >
{
};

namespace GFx
{
class ASStringManager;

// src: PDB 1.10.155 (struct, members, AddRef)
struct ASStringNode
{
    void AddRef() { ++RefCount; }

    const char* pData;
    ASStringManager* pManager;
    ASStringNode* pLower;
    unsigned long RefCount;
    unsigned long HashFlags;
    unsigned int Size;
};

namespace AS3
{
template <int Id>
class RefCountCollector;

// src: PDB 1.10.155 (class template, base, member RefCount, the first three virtual slots, Increment, SetState,
// AddRef, the States enumerators); the reference count is the low 22 bits, the state bits are 28 to 30 and the
// to-be-finalized flag is 0x400000 (literals, the PDB lacks the enumerators); the collector links before it are
// one gap
template <int Id>
class RefCountBaseGC : public NewOverrideBase<Id>
{
public:
    enum States
    {
        State_InUse = 0,
        State_InCycle = 1,
        State_Garbage = 2,
        State_Root = 3,
        State_Removed = 4,
        State_TempInUse = 5
    };

    virtual void ForEachChild_GC(RefCountCollector<Id>*, void (*)(RefCountCollector<Id>*, const RefCountBaseGC<Id>**)) const = 0;
    virtual ~RefCountBaseGC();
    virtual void Finalize_GC();

    void AddRef() const
    {
        Increment();
        SetState(State_InUse);
        RefCount &= ~0x400000u;
    }

private:
    void Increment() const { ++RefCount; }
    void SetState(States state) const { RefCount = (RefCount & ~(7u << 28)) | ((static_cast<unsigned long>(state) & 7u) << 28); }

    unsigned char unknown008[0x18];
    mutable unsigned long RefCount;
};

// src: PDB 1.10.155 (class, base)
class GASRefCountBase : public RefCountBaseGC<328>
{
};

// src: PDB 1.10.155 (class, base)
class Object : public GASRefCountBase
{
public:
    unsigned char unknown028[0x20];
};

class Traits;

namespace Instances
{
namespace fl
{
// src: PDB 1.10.155 (class, base)
class Namespace : public GASRefCountBase
{
public:
    unsigned char unknown028[0x40];
};
}
}

// src: PDB 1.10.155 (class, base, members RefCount and pObject, AddRef): the proxy a weak value holds
class WeakProxy : public NewOverrideBase<328>
{
public:
    void AddRef() const { ++RefCount; }

    mutable int RefCount;
    GASRefCountBase* pObject;
};

// src: PDB 1.10.155 (class, member Index, the constructor from a number, Get)
class AbsoluteIndex
{
public:
    explicit AbsoluteIndex(unsigned __int64 v) : Index(v) {}

    unsigned __int64 Get() const { return Index; }

private:
    unsigned __int64 Index;
};

// src: PDB 1.10.155 (class, members Flags, Bonus and value, the constructor, the copy constructor, the kind
// enumerators, GetKind, the reference helpers, AddRef, AddRefInternal)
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

    Value() : Flags(0), Bonus() {}

    // the library declares the copy constructor, AddRef and Release force-inlined
    __forceinline Value(const Value& other)
        : Flags(other.Flags)
        , Bonus(other.Bonus)
        , value(other.value)
    {
        other.AddRef();
    }

    // the kind lives in the low five flag bits (a literal, the PDB lacks the mask enumerator)
    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }

private:
    // src: PDB 1.10.155 (union Extra, member pWeakProxy)
    union Extra
    {
        Extra() : pWeakProxy(0) {}

        WeakProxy* pWeakProxy;
    };

    // src: PDB 1.10.155 (unions V1U and V2U, struct VStruct, union VU)
    union V1U
    {
        ASStringNode* VStr;
        Object* VObj;
        Instances::fl::Namespace* VNs;
    };

    union V2U
    {
        Object* VObj;
        const Traits* pTraits;
    };

    struct VStruct
    {
        V1U _1;
        V2U _2;
    };

    union VU
    {
        VU() {}

        double VNumber;
        VStruct VS;
    };

    // the weak-reference bit is 0x200 (a literal, the PDB lacks the enumerator)
    static bool IsRefCounted(const KindType k) { return k > kClassTraits; }
    bool IsRefCounted() const { return IsRefCounted(GetKind()); }
    bool IsWeakRef() const { return (Flags & 0x200) != 0; }

    void AddRefString() const { value.VS._1.VStr->AddRef(); }
    void AddRefObject() const
    {
        if (value.VS._1.VObj)
            value.VS._1.VObj->AddRef();
    }

    void AddRefClosure() const
    {
        if (value.VS._2.VObj)
            value.VS._2.VObj->AddRef();
    }

    void AddRefInternal() const
    {
        switch (GetKind())
        {
        case kString:
            AddRefString();
            break;
        case kNamespace:
        case kObject:
        case kClass:
        case kFunction:
        case kThunkFunction:
            AddRefObject();
            break;
        case kThunkClosure:
        case kVTableIndClosure:
            AddRefClosure();
            break;
        default:
            break;
        }
    }

    void AddRefWeakRef() const { Bonus.pWeakProxy->AddRef(); }

    __forceinline void AddRef() const
    {
        if (IsRefCounted())
        {
            if (IsWeakRef())
                AddRefWeakRef();
            else
                AddRefInternal();
        }
    }

    unsigned long Flags;
    Extra Bonus;
    VU value;
};

// src: PDB 1.10.155 (class, members up to pSavedScope, GetSavedScope)
class CallFrame
{
public:
    const ArrayDH<Value, 2, ArrayDefaultPolicy>& GetSavedScope() const { return *pSavedScope; }

    unsigned char unknown000[0x38];
    const ArrayDH<Value, 2, ArrayDefaultPolicy>* pSavedScope;
    unsigned char unknown040[0x48];
};

namespace TR
{
class State;
}

// src: PDB 1.10.155 (class, members CF, GetSavedScope, GetGlobalObject)
class Tracer
{
public:
    const ArrayDH<Value, 2, ArrayDefaultPolicy>& GetSavedScope() const { return CF.GetSavedScope(); }

private:
    friend class TR::State;

    Value GetGlobalObject(const TR::State& st) const;

    unsigned char unknown000[0x20];
    const CallFrame& CF;
    unsigned char unknown028[0x110];
};

namespace TR
{
// src: PDB 1.10.155 (members up to Registers, GetRegister)
class State
{
public:
    const Value& GetRegister(AbsoluteIndex index) const { return Registers[index.Get()]; }

    Tracer* pTracer;
    unsigned __int64 BCP;
    unsigned __int64 OpcodeCP;
    ArrayDH<Value, 2, ArrayDefaultPolicy> Registers;
    unsigned char unknown038[0x50];
};
}

// The global object of the traced frame: the first saved scope, else the first register
// src: PC_PDB_2019 0x1420a6af0 (function name)
// written after the Scaleform GFx 4.3 source
Value Tracer::GetGlobalObject(const TR::State& st) const
{
    const ArrayDH<Value, 2, ArrayDefaultPolicy>& savedScope = GetSavedScope();

    if (!savedScope.IsEmpty())
        return savedScope[0];

    return st.GetRegister(AbsoluteIndex(0));
}

}
}
}
}   // namespace f4m_1420a6af0

// @f4 0x1420a6ba0
namespace f4m_1420a6ba0 {
struct AS3Value_1420a6ba0 {
    uint32_t Flags;
    uint8_t pad0[0xc];
    void* VStr;
};

struct ScopeArray_1420a6ba0 {
    AS3Value_1420a6ba0* Data;
    uint64_t Size;
};

struct RegisterFile_1420a6ba0 {
    uint8_t pad0[8];
    AS3Value_1420a6ba0* pRF;
};

struct CallFrame_1420a6ba0 {
    uint8_t pad0[0x18];
    RegisterFile_1420a6ba0* pRegisterFile;
    uint8_t pad1[0x18];
    ScopeArray_1420a6ba0* pSavedScope;
    uint8_t pad2[0x48];
};

struct CountView_1420a6ba0 {
    uint8_t pad0[8];
    uint64_t Count;
    uint8_t pad1[0x48];
};

struct CallStack_1420a6ba0 {
    void* Data;
    uint64_t Size;
    uint8_t pad0[0x10];
    CallFrame_1420a6ba0** Pages;
};

struct VM_1420a6ba0 {
    uint8_t pad0[0xe8];
    union {
        CallStack_1420a6ba0 CallStack_;
        CountView_1420a6ba0 CountView_;
    };
};

void* FUN_1420a6ba0(VM_1420a6ba0* vm)
{
    if (vm->CountView_.Count != 0) {
        CallStack_1420a6ba0* stack = &vm->CallStack_;
        CallFrame_1420a6ba0** pages = stack->Pages;
        uint64_t index = stack->Size - 1;
        CallFrame_1420a6ba0* frame = &pages[index >> 6][index & 0x3f];

        ScopeArray_1420a6ba0* scope = frame->pSavedScope;
        if (scope->Size != 0)
            return scope->Data->VStr;

        RegisterFile_1420a6ba0* regFile = frame->pRegisterFile;
        AS3Value_1420a6ba0* value = regFile->pRF;
        uint32_t type = value->Flags & 0x1f;
        if (type == 12 || type == 13 || type == 14 || type == 15)
            return value->VStr;

        return nullptr;
    }
    return nullptr;
}
}   // namespace f4m_1420a6ba0

// @f4 0x1420a6c10
namespace f4m_1420a6c10 {
struct Object;

struct Object
{
    uint8_t pad0[0x290];
    void* m290; // +0x290
};


void* FUN_1420a6c10(Object* apArg1)
{
    return apArg1->m290;
}
}   // namespace f4m_1420a6c10

// @f4 0x1420a6c20
namespace f4m_1420a6c20 {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int FUN_1420a6c20();
};

int BGSActionData::FUN_1420a6c20() {
    return 0;
}
}   // namespace f4m_1420a6c20

// @f4 0x1420a6c30
namespace f4m_1420a6c30 {
struct Object;

struct Object
{
    uint8_t pad0[0xd0];
    unsigned char md0; // +0xd0
};


void* FUN_1420a6c30(Object* apArg1)
{
    return &apArg1->md0;
}
}   // namespace f4m_1420a6c30

// @f4 0x1420a6c40
namespace f4m_1420a6c40 {
// Fixed result: always reports four.
int FUN_1420a6c40()
{
    return 4;
}
}   // namespace f4m_1420a6c40

// @f4 0x1420a6c50
namespace f4m_1420a6c50 {
// Fixed result: always reports four.
int FUN_1420a6c50()
{
    return 4;
}
}   // namespace f4m_1420a6c50

// @f4 0x1420a6c60
namespace f4m_1420a6c60 {
struct Obj_1420a6c60
{
    int f;
    __int64 FUN_1420a6c60();
};

__int64 Obj_1420a6c60::FUN_1420a6c60()
{
    return f;
}
}   // namespace f4m_1420a6c60

// @f4 0x1420a6c70
namespace f4m_1420a6c70 {
int64_t FUN_1420a6c70(int64_t argument1)
{
  int64_t value1;
  int64_t value2;
  int64_t value3;

  value2 = 0x1505;
  value3 = 4;
  do {
    value1 = value3 + -1;
    value3 = value3 + -1;
    value2 = value2 * 0x1003f + (uint64_t)*(uint8_t *)(value1 + argument1);
  } while (value3 != 0);
  return value2;
}
}   // namespace f4m_1420a6c70

// @f4 0x1420a6ca0
namespace f4m_1420a6ca0 {
// A string node caches its hash in the 32-bit field at offset 0x1c.
struct ASStringNode
{
    unsigned char reserved[0x1c];
    unsigned int hash;
};

// A hash node holds the key whose cached hash it reports.
struct HashNode
{
    ASStringNode* key;
};

// src: PC_PDB_2019 0x1420a6ca0
unsigned __int64 FUN_1420a6ca0(const HashNode* node)
{
    return node->key->hash;
}
}   // namespace f4m_1420a6ca0

// @f4 0x1420a6cb0
namespace f4m_1420a6cb0 {
int64_t FUN_1420a6cb0(int64_t argument1)
{
  int64_t value1;
  int64_t value2;
  int64_t value3;

  value2 = 0x1505;
  value3 = 8;
  do {
    value1 = value3 + -1;
    value3 = value3 + -1;
    value2 = value2 * 0x1003f + (uint64_t)*(uint8_t *)(value1 + argument1);
  } while (value3 != 0);
  return value2;
}
}   // namespace f4m_1420a6cb0

// @f4 0x1420a6ce0
namespace f4m_1420a6ce0 {
struct Obj_1420a6ce0
{
    void* f;
    void* FUN_1420a6ce0();
};

void* Obj_1420a6ce0::FUN_1420a6ce0()
{
    return f;
}
}   // namespace f4m_1420a6ce0

// @f4 0x1420a6cf0
namespace f4m_1420a6cf0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x8];
    Object2* m8; // +0x8
};

struct Object2
{
    uint8_t pad0[0x1c];
    int m1c; // +0x1c
};


int FUN_1420a6cf0(Object* apArg1)
{
    return apArg1->m8->m1c & 0xffffff;
}
}   // namespace f4m_1420a6cf0

// @f4 0x1420a6d00
namespace f4m_1420a6d00 {
int64_t FUN_1420a6d00(int64_t argument1)
{
  int64_t value1;
  int64_t value2;
  int64_t value3;

  value2 = 0x1505;
  value3 = 0x10;
  do {
    value1 = value3 + -1;
    value3 = value3 + -1;
    value2 = value2 * 0x1003f + (uint64_t)*(uint8_t *)(value1 + argument1);
  } while (value3 != 0);
  return value2;
}
}   // namespace f4m_1420a6d00

// @f4 0x1420a6d30
namespace f4m_1420a6d30 {
struct Object;
struct Entry;
struct Node;
struct Item;

struct Object
{
    Item* unknown000;
    Entry* unknown008;
};

struct Entry
{
    uint8_t unknown000[0x28];
    int64_t unknown028;
    uint8_t unknown030[0x8];
    Node* unknown038;
};

struct Node
{
    uint8_t unknown000[0x1c];
    uint32_t unknown01c;
};

struct Item
{
    uint8_t unknown000[0x1c];
    uint32_t unknown01c;
};

uint64_t FUN_1420a6d30(Object* object)
{
    return (uint64_t)(((uint32_t)((object->unknown008->unknown028 << 0x3c) >> 0x3c) ^ ((object->unknown008->unknown038->unknown01c & 0xffffff) << 2)) ^ (object->unknown000->unknown01c & 0xffffff));
}
}   // namespace f4m_1420a6d30

// @f4 0x1420a6d70
namespace f4m_1420a6d70 {
struct Object;
struct Entry;
struct Node;
struct Item;

struct Object
{
    Item* unknown000;
    Entry* unknown008;
};

struct Entry
{
    uint8_t unknown000[0x28];
    int64_t unknown028;
    uint8_t unknown030[0x8];
    Node* unknown038;
};

struct Node
{
    uint8_t unknown000[0x1c];
    uint32_t unknown01c;
};

struct Item
{
    uint8_t unknown000[0x1c];
    uint32_t unknown01c;
};

uint64_t FUN_1420a6d70(Object* object)
{
    return (uint64_t)(((uint32_t)((object->unknown008->unknown028 << 0x3c) >> 0x3c) ^ ((object->unknown008->unknown038->unknown01c & 0xffffff) << 2)) ^ (object->unknown000->unknown01c & 0xffffff));
}
}   // namespace f4m_1420a6d70

// @f4 0x1420a6db0
namespace f4m_1420a6db0 {
namespace Scaleform {
namespace GFx {

// String payload referenced by an ASString; the cached hash lives at offset 0x1c.
struct ASStringData {
    unsigned char reserved[0x1c];
    unsigned int hash;
};

class ASString {
public:
    ASStringData* data_;
};

struct ASStringHashFunctor {};

namespace AS3 {

class Value {
    unsigned char reserved[32];
};

} // namespace AS3
} // namespace GFx

template <class Key, class ValueType, class HashFunctor>
class HashNode {
public:
    Key First;
    ValueType Second;

    unsigned __int64 GetHash() const;
};

} // namespace Scaleform

// src: PC_PDB_2019 0x1420a6db0
unsigned __int64 Scaleform::HashNode<
    Scaleform::GFx::ASString,
    Scaleform::GFx::AS3::Value,
    Scaleform::GFx::ASStringHashFunctor>::GetHash() const
{
    return static_cast<unsigned __int64>(First.data_->hash);
}
}   // namespace f4m_1420a6db0

// @f4 0x1420a6dc0
namespace f4m_1420a6dc0 {
// A key object caches its hash in a 32-bit field at offset 0x1c.
struct HashKey
{
    unsigned char unk00[0x1c];
    unsigned int hash;
};

struct HashNode
{
    const HashKey* key;
};

unsigned __int64 FUN_1420a6dc0(const HashNode* node)
{
    return node->key->hash;
}
}   // namespace f4m_1420a6dc0

// @f4 0x1420a6dd0
namespace f4m_1420a6dd0 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class Value {
    char mData[24];
};

} // namespace AS3

class ASString {
public:
    struct Data {
        char mPadding[0x1c];
        unsigned int hash;
    };

    Data* mpData;
};

struct ASStringHashFunctor {
};

} // namespace GFx

template <class Key, class Value, class Functor>
class HashNode {
public:
    GFx::ASString First;
    GFx::AS3::Value Second;

    unsigned __int64 FUN_1420a6dd0() const;
};

// src: PC_PDB_2019 0x1420a6dd0
unsigned __int64 HashNode<GFx::ASString, GFx::AS3::Value, GFx::ASStringHashFunctor>::FUN_1420a6dd0() const
{
    return First.mpData->hash;
}

} // namespace Scaleform
}   // namespace f4m_1420a6dd0

// @f4 0x1420a6de0
namespace f4m_1420a6de0 {
int64_t FUN_1420a6de0(int64_t argument1)
{
  int64_t value1;
  int64_t value2;
  int64_t value3;

  value2 = 0x1505;
  value3 = 4;
  do {
    value1 = value3 + -1;
    value3 = value3 + -1;
    value2 = value2 * 0x1003f + (uint64_t)*(uint8_t *)(value1 + argument1);
  } while (value3 != 0);
  return value2;
}
}   // namespace f4m_1420a6de0

// @f4 0x1420a6e10
namespace f4m_1420a6e10 {
struct Object;
struct Object2;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    uint8_t pad0[0x1c];
    int m1c; // +0x1c
};


int FUN_1420a6e10(Object* apArg1)
{
    return apArg1->m0->m1c & 0xffffff;
}
}   // namespace f4m_1420a6e10

// @f4 0x1420a6e20
namespace f4m_1420a6e20 {
uint32_t FUN_1420a6e20(int64_t argument1)
{
  return ((*(uint32_t *)(*(int64_t *)(argument1 + 0x38) + 0x1c) & 0xffffff) << 2) ^
         (uint32_t)((*(int64_t *)(argument1 + 0x28) << 0x3c) >> 0x3c);
}
}   // namespace f4m_1420a6e20

// @f4 0x1420a6e40
namespace f4m_1420a6e40 {
// src: PC_PDB_2019 0x1420a6e40
namespace Scaleform {
namespace GFx { class DisplayObject; }

struct ArrayDefaultPolicy {};
template <class T> class WeakPtr;
template <class T, int N, class P> class ArrayLH;
template <class T> class AutoPtr;
template <class T> class IdentityHash {};

template <class K, class V, class H>
class HashNode {
public:
    struct NodeRef {
        const K* pFirst;
        const V* pSecond;
        unsigned __int64 GetHash() const;
    };
};
}

unsigned __int64 Scaleform::HashNode<
    int,
    Scaleform::AutoPtr<Scaleform::ArrayLH<Scaleform::WeakPtr<Scaleform::GFx::DisplayObject>, 2, Scaleform::ArrayDefaultPolicy> >,
    Scaleform::IdentityHash<int>
>::NodeRef::GetHash() const {
    return (unsigned __int64)*pFirst;
}
}   // namespace f4m_1420a6e40

// @f4 0x1420a6e50
namespace f4m_1420a6e50 {
// src: PC_PDB_2019 0x1420a6e50

namespace Scaleform
{

namespace GFx
{
namespace AS3
{

class GASRefCountBase;
class WeakProxy;

}   // namespace AS3
}   // namespace GFx

template<class T>
class FixedSizeHash
{
};

inline unsigned __int64 BernsteinHashCIS(const unsigned char *pdata, unsigned __int64 size, unsigned __int64 seed)
{
    unsigned __int64 hash = seed;

    while (size)
    {
        --size;
        hash = hash * 0x1003f + pdata[size];
    }
    return hash;
}

template<class Key, class Value, class HashFunctor>
class HashNode
{
public:
    class NodeRef
    {
    public:
        unsigned __int64 GetHash() const;

    private:
        const unsigned char *m_pKey;   // 0x00
    };
};

unsigned __int64 HashNode<GFx::AS3::GASRefCountBase *, GFx::AS3::WeakProxy *,
                          FixedSizeHash<GFx::AS3::GASRefCountBase *> >::NodeRef::GetHash() const
{
    return BernsteinHashCIS(m_pKey, 4, 0x1505);
}

}   // namespace Scaleform
}   // namespace f4m_1420a6e50

// @f4 0x1420a6e80
namespace f4m_1420a6e80 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    Object3* m0; // +0x0
};

struct Object3
{
    uint8_t pad0[0x1c];
    int m1c; // +0x1c
};


int FUN_1420a6e80(Object* apArg1)
{
    return apArg1->m0->m0->m1c;
}
}   // namespace f4m_1420a6e80

// @f4 0x1420a6e90
namespace f4m_1420a6e90 {
namespace Scaleform
{
    template <class T> class FixedSizeHash;

    namespace GFx
    {
        namespace AS3
        {
            class GASRefCountBase;
            class WeakProxy;
        }
    }

    // Hash table node holding a key, its value and the hash policy. The reference
    // wrapper exposes the hash of the referenced key.
    template <class Key, class Value, class Hash>
    class HashNode
    {
    public:
        class NodeRef
        {
        public:
            Key pKey;

            unsigned __int64 FUN_1420a6e90() const;
        };
    };

    template <class Key, class Value, class Hash>
    unsigned __int64 HashNode<Key, Value, Hash>::NodeRef::FUN_1420a6e90() const
    {
        size_t n = 8;
        unsigned __int64 h = 0x1505;
        do
        {
            --n;
            h = h * 0x1003f + reinterpret_cast<const unsigned char*>(pKey)[n];
        } while (n != 0);
        return h;
    }

    // src: PC_PDB_2019 0x1420a6e90
    template unsigned __int64 HashNode<GFx::AS3::GASRefCountBase*, GFx::AS3::WeakProxy*, FixedSizeHash<GFx::AS3::GASRefCountBase*> >::NodeRef::FUN_1420a6e90() const;
}
}   // namespace f4m_1420a6e90

// @f4 0x1420a6ec0
namespace f4m_1420a6ec0 {
// Object whose first pointer-sized field is handed back.
struct Unk1428aee00Inner {
    void* unk00;
};

// Holder whose first field points at the inner object.
struct Unk1428aee00Holder {
    Unk1428aee00Inner* unk00;
};

// Returns the first pointer-sized field of the held object.
void* FUN_1420a6ec0(Unk1428aee00Holder* holder) {
    return holder->unk00->unk00;
}
}   // namespace f4m_1420a6ec0

// @f4 0x1420a6ed0
namespace f4m_1420a6ed0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    uint8_t pad0[0x8];
    Object3* m8; // +0x8
};

struct Object3
{
    uint8_t pad0[0x1c];
    int m1c; // +0x1c
};


int FUN_1420a6ed0(Object* apArg1)
{
    return apArg1->m0->m8->m1c & 0xffffff;
}
}   // namespace f4m_1420a6ed0

// @f4 0x1420a6ee0
namespace f4m_1420a6ee0 {
struct NodeRef
{
    const uint8_t* pKey;

    uint64_t FUN_1420a6ee0() const;
};

uint64_t NodeRef::FUN_1420a6ee0() const
{
    uint64_t i = 0x10;
    uint64_t hash = 0x1505;

    while (i != 0)
    {
        hash = hash * 0x1003f + pKey[--i];
    }

    return hash;
}
}   // namespace f4m_1420a6ee0

// @f4 0x1420a6f10
namespace f4m_1420a6f10 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

struct RefNode
{
    uint8_t unknown000[0x1c];
    uint32_t unknown01c : 24;
};

struct Traits
{
    uint8_t unknown000[0x28];
    int64_t unknown028 : 4;
    uint8_t unknown030[0x8];
    RefNode* unknown038;
};

struct Key
{
    RefNode* unknown000;
    Traits* unknown008;
};

struct NodeRef
{
    const Key* pFirst;
    Traits* const* pSecond;
};

uint64_t FUN_1420a6f10(const NodeRef* object)
{
    const Key* key = object->pFirst;
    Traits* traits = key->unknown008;
    uint64_t hash = (uint64_t)(uint32_t)((int64_t)(traits->unknown028 << 0x3c) >> 0x3c)
                  ^ (uint64_t)((traits->unknown038->unknown01c & 0xffffffu) << 2);
    const RefNode* firstNode = key->unknown000;
    hash ^= (uint64_t)(firstNode->unknown01c & 0xffffffu);
    return hash;
}
}   // namespace f4m_1420a6f10

// @f4 0x1420a6f50
namespace f4m_1420a6f50 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

struct RefNode
{
    uint8_t unknown000[0x1c];
    uint32_t unknown01c : 24;
};

struct Traits
{
    uint8_t unknown000[0x28];
    int64_t unknown028 : 4;
    uint8_t unknown030[0x8];
    RefNode* unknown038;
};

struct Key
{
    RefNode* unknown000;
    Traits* unknown008;
};

struct NodeRef
{
    const Key* pFirst;
    Traits* const* pSecond;
};

uint64_t FUN_1420a6f50(const NodeRef* object)
{
    const Key* key = object->pFirst;
    Traits* traits = key->unknown008;
    uint64_t hash = (uint64_t)(uint32_t)((int64_t)(traits->unknown028 << 0x3c) >> 0x3c)
                  ^ (uint64_t)((traits->unknown038->unknown01c & 0xffffffu) << 2);
    const RefNode* firstNode = key->unknown000;
    hash ^= (uint64_t)(firstNode->unknown01c & 0xffffffu);
    return hash;
}
}   // namespace f4m_1420a6f50

// @f4 0x1420a6f90
namespace f4m_1420a6f90 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    Object3* m0; // +0x0
};

struct Object3
{
    uint8_t pad0[0x1c];
    int m1c; // +0x1c
};


int FUN_1420a6f90(Object* apArg1)
{
    return apArg1->m0->m0->m1c;
}
}   // namespace f4m_1420a6f90

// @f4 0x1420a6fa0
namespace f4m_1420a6fa0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    Object3* m0; // +0x0
};

struct Object3
{
    uint8_t pad0[0x1c];
    int m1c; // +0x1c
};


int FUN_1420a6fa0(Object* apArg1)
{
    return apArg1->m0->m0->m1c;
}
}   // namespace f4m_1420a6fa0

// @f4 0x1420a6fb0
namespace f4m_1420a6fb0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    Object3* m0; // +0x0
};

struct Object3
{
    uint8_t pad0[0x1c];
    int m1c; // +0x1c
};


int FUN_1420a6fb0(Object* apArg1)
{
    return apArg1->m0->m0->m1c;
}
}   // namespace f4m_1420a6fb0

// @f4 0x1420a6fc0
namespace f4m_1420a6fc0 {
struct StringStub
{
    const char* m_data;
};

// src: reasoned name — djb2-style hash over the four bytes of a string field.
unsigned __int64 FUN_1420a6fc0(const StringStub& str)
{
    unsigned __int64 length = 4;
    unsigned __int64 hash = 0x1505;
    const char* data = str.m_data;
    do
    {
        --length;
        unsigned char ch = data[length];
        hash = hash * 0x1003f + ch;
    } while (length);
    return hash;
}
}   // namespace f4m_1420a6fc0

// @f4 0x1420a6ff0
namespace f4m_1420a6ff0 {
struct Object;

struct Object
{
    uint8_t pad0[0x1c];
    int m1c; // +0x1c
};


int FUN_1420a6ff0(Object* apArg1)
{
    return apArg1->m1c & 0xffffff;
}
}   // namespace f4m_1420a6ff0
