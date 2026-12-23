// src/f4staging/f4blk_1420d0000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <type_traits>

// @f4 0x1420d8010
namespace f4m_1420d8010 {
// src: PC_PDB_2019 0x1420d8010
namespace Scaleform { namespace GFx { namespace AS3 {

template <int Stat> class RefCountBaseGC
{
public:
    void Release() const
    {
        if ((RefCount & 0x3FFFFF) != 0)
        {
            --RefCount;
            ReleaseInternal();
        }
    }
private:
    void ReleaseInternal() const;
public:
    char pad[0x20];
    mutable unsigned int RefCount; // 0x20
};

template <class T> class SPtr
{
public:
    T* GetPtr() const
    {
        if ((unsigned __int64)pObject & 1)
            return (T*)((unsigned __int64)pObject - 1);
        return pObject;
    }
    SPtr& SetPtr(T* p);
    void SetNull()
    {
        if (pObject)
        {
            if ((unsigned __int64)pObject & 1)
                pObject = (T*)((unsigned __int64)pObject - 1);
            else
                pObject->Release();
            pObject = 0;
        }
    }
    T* pObject;
};

namespace Instances { namespace fl_display { class DisplayObject : public RefCountBaseGC<328> {}; } }

class AvmDisplayObj
{
public:
    enum AS3ObjPtrType { ObjPtr_Raw = 0, ObjPtr_SPtr = 1 };
    void* vtbl;
    SPtr<Instances::fl_display::DisplayObject> pAS3Obj;    // +0x08
    Instances::fl_display::DisplayObject* pAS3RawPtr;      // +0x10

    Instances::fl_display::DisplayObject* GetAS3Obj() const
    {
        Instances::fl_display::DisplayObject* p = pAS3RawPtr;
        if (!p)
            p = pAS3Obj.pObject;
        if ((unsigned __int64)p & 1)
            p = (Instances::fl_display::DisplayObject*)((unsigned __int64)p - 1);
        return p;
    }
    void SwitchAS3ObjPtrType(AS3ObjPtrType t);
};

void AvmDisplayObj::SwitchAS3ObjPtrType(AS3ObjPtrType t)
{
    if (t == ObjPtr_SPtr)
    {
        pAS3Obj.SetPtr(GetAS3Obj());
        pAS3RawPtr = 0;
    }
    else
    {
        pAS3RawPtr = GetAS3Obj();
        pAS3Obj.SetNull();
    }
}

} } }
}   // namespace f4m_1420d8010

// @f4 0x1420d80b0
namespace f4m_1420d80b0 {
struct OwnerData_1420d80b0 {
    uint8_t unk00[0x2c];
    int32_t unk2c;
    uint8_t unk30[0x3a];
    uint16_t flags;
};

struct Context_1420d80b0 {
    uint8_t unk00[0x30];
    OwnerData_1420d80b0* owner;
};

int FUN_142273f00(int value);
void FUN_1420d8100(void* target, int value);

void FUN_1420d80b0(Context_1420d80b0* context, int value)
{
    OwnerData_1420d80b0* owner = *(OwnerData_1420d80b0**)((uint8_t*)context - 0x30);
    uint16_t flags = owner->flags;

    if (((uint8_t)(flags >> 4) & 1) != 0)
        return;
    if ((flags & 0x1000) != 0)
        return;
    if (owner->unk2c < -1)
        return;

    int result = FUN_142273f00(value);
    FUN_1420d8100((uint8_t*)context - 0x48, result);
}
}   // namespace f4m_1420d80b0

// @f4 0x1420d83a0
namespace f4m_1420d83a0 {
void FUN_14213ddd0(void* self);

void FUN_1420d83a0(void* self, int flag)
{
    if (flag == 0)
        FUN_14213ddd0(self);
}
}   // namespace f4m_1420d83a0

// @f4 0x1420d83b0
namespace f4m_1420d83b0 {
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
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
};


void FUN_1420d83b0(Object* apArg1)
{
    apArg1->m28->vf24();
}
}   // namespace f4m_1420d83b0

// @f4 0x1420d83c0
namespace f4m_1420d83c0 {
struct Object;

struct Object
{
    uint8_t pad0[0xa8];
    unsigned char ma8; // +0xa8
    uint8_t pada9[0x7];
    unsigned char mb0; // +0xb0
};

void FUN_142080fd0(void*);

void FUN_1420d83c0(Object* apArg1)
{
    apArg1->ma8 = 1;
    FUN_142080fd0(&apArg1->mb0);
}
}   // namespace f4m_1420d83c0

// @f4 0x1420d83e0
namespace f4m_1420d83e0 {
extern unsigned char DAT_142ebc770[];
void FUN_1420d8400(void*, void*, void*);

void FUN_1420d83e0(void* apArg1, void* apArg2)
{
    FUN_1420d8400(apArg1, apArg2, DAT_142ebc770);
}
}   // namespace f4m_1420d83e0

// @f4 0x1420d83f0
namespace f4m_1420d83f0 {
extern unsigned char DAT_142ebdf10[];
void FUN_1420d8400(void*, void*, void*);

void FUN_1420d83f0(void* apArg1, void* apArg2)
{
    FUN_1420d8400(apArg1, apArg2, DAT_142ebdf10);
}
}   // namespace f4m_1420d83f0

// @f4 0x1420d8750
namespace f4m_1420d8750 {
extern unsigned char DAT_142ebd580[];
void FUN_1420d8400(void*, void*, void*);

void FUN_1420d8750(void* apArg1, void* apArg2)
{
    FUN_1420d8400(apArg1, apArg2, DAT_142ebd580);
}
}   // namespace f4m_1420d8750

// @f4 0x1420d8760
namespace f4m_1420d8760 {
extern unsigned char DAT_142ee6470[];
void FUN_1420d8400(void*, void*, void*);

void FUN_1420d8760(void* apArg1, void* apArg2)
{
    FUN_1420d8400(apArg1, apArg2, DAT_142ee6470);
}
}   // namespace f4m_1420d8760

// @f4 0x1420d8770
namespace f4m_1420d8770 {
namespace Scaleform {
namespace GFx {

struct ASStringNode
{
    void ReleaseNode() throw();
    char pad[0x18];
    int RefCount;       // 0x18
};

namespace AS3 {

struct TypeInfo;
extern const TypeInfo DAT_142ebe2d0;

class VM
{
public:
    enum ErrorID { eMergeTypeError = 0x42c };

    class Error
    {
    public:
        Error(ErrorID id, VM& vm) throw();
        ~Error() throw() { ASStringNode* node = Message; if (--node->RefCount == 0) node->ReleaseNode(); }
        ErrorID Id;                 // 0x00
        ASStringNode* Message;      // 0x08
    };

private:
    friend class Tracer;
    void ThrowErrorInternal(const Error& err, const TypeInfo& type) throw();
};

struct VMHolder
{
    char pad[0x28];
    VM* vm;                         // 0x28
};

struct CallFrame
{
    char pad[0x28];
    VMHolder* holder;               // 0x28
};

class Traits;

class Tracer
{
public:
    void ThrowMergeTypeError(const Traits& to_tr, const Traits& from_tr) const;

    char pad00[0x20];
    const CallFrame* CF;            // 0x20 (reference member)
};

void Tracer::ThrowMergeTypeError(const Traits& to_tr, const Traits& from_tr) const
{
    VM& vm = *CF->holder->vm;
    vm.ThrowErrorInternal(VM::Error(VM::eMergeTypeError, vm), DAT_142ebe2d0);
}

}
}
}
}   // namespace f4m_1420d8770

// @f4 0x1420d87c0
namespace f4m_1420d87c0 {
extern unsigned char DAT_142ebd7c0[];
void FUN_1420d8400(void*, void*, void*);

void FUN_1420d87c0(void* apArg1, void* apArg2)
{
    FUN_1420d8400(apArg1, apArg2, DAT_142ebd7c0);
}
}   // namespace f4m_1420d87c0

// @f4 0x1420d87d0
namespace f4m_1420d87d0 {
extern unsigned char DAT_142ebdb48[];
void FUN_1420d8400(void*, void*, void*);

void FUN_1420d87d0(void* apArg1, void* apArg2)
{
    FUN_1420d8400(apArg1, apArg2, DAT_142ebdb48);
}
}   // namespace f4m_1420d87d0

// @f4 0x1420d87e0
namespace f4m_1420d87e0 {
extern unsigned char DAT_142ebdba8[];
void FUN_1420d8400(void*, void*, void*);

void FUN_1420d87e0(void* apArg1, void* apArg2)
{
    FUN_1420d8400(apArg1, apArg2, DAT_142ebdba8);
}
}   // namespace f4m_1420d87e0

// @f4 0x1420d87f0
namespace f4m_1420d87f0 {
extern unsigned char DAT_142ebdd90[];
void FUN_1420d8400(void*, void*, void*);

void FUN_1420d87f0(void* apArg1, void* apArg2)
{
    FUN_1420d8400(apArg1, apArg2, DAT_142ebdd90);
}
}   // namespace f4m_1420d87f0

// @f4 0x1420d8800
namespace f4m_1420d8800 {
extern unsigned char DAT_142ebdf70[];
void FUN_1420d8400(void*, void*, void*);

void FUN_1420d8800(void* apArg1, void* apArg2)
{
    FUN_1420d8400(apArg1, apArg2, DAT_142ebdf70);
}
}   // namespace f4m_1420d8800

// @f4 0x1420d8810
namespace f4m_1420d8810 {
extern unsigned char DAT_142ebe150[];
void FUN_1420d8400(void*, void*, void*);

void FUN_1420d8810(void* apArg1, void* apArg2)
{
    FUN_1420d8400(apArg1, apArg2, DAT_142ebe150);
}
}   // namespace f4m_1420d8810

// @f4 0x1420d8820
namespace f4m_1420d8820 {
extern unsigned char DAT_142ebc678[];
void FUN_1420d8400(void*, void*, void*);

void FUN_1420d8820(void* apArg1, void* apArg2)
{
    FUN_1420d8400(apArg1, apArg2, DAT_142ebc678);
}
}   // namespace f4m_1420d8820

// @f4 0x1420d8830
namespace f4m_1420d8830 {
extern unsigned char DAT_142ebe2d0[];
void FUN_1420d8400(void*, void*, void*);

void FUN_1420d8830(void* apArg1, void* apArg2)
{
    FUN_1420d8400(apArg1, apArg2, DAT_142ebe2d0);
}
}   // namespace f4m_1420d8830

// @f4 0x1420d8840
namespace f4m_1420d8840 {
// Accessor for the callback object (RTTI: bnet::Callback<bnet_std::void_t,
// bnet::HttpResponseInfo>, virtual slot 3): returns the pointer held at offset 0x18.
class Unk142596440 {
public:
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* FUN_1420d8840();
};

void* Unk142596440::FUN_1420d8840() {
    return unk18;
}
}   // namespace f4m_1420d8840

// @f4 0x1420d8850
namespace f4m_1420d8850 {
struct Object;

struct Object
{
    uint8_t pad0[0x48];
    unsigned char m48; // +0x48
};


void* FUN_1420d8850(Object* apArg1)
{
    if (apArg1 != 0)
    {
        return &apArg1->m48;
    }
    return 0;
}
}   // namespace f4m_1420d8850

// @f4 0x1420d8880
namespace f4m_1420d8880 {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int FUN_1420d8880();
};

int BGSActionData::FUN_1420d8880() {
    return 0;
}
}   // namespace f4m_1420d8880

// @f4 0x1420d8890
namespace f4m_1420d8890 {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int FUN_1420d8890();
};

int BGSActionData::FUN_1420d8890() {
    return 0;
}
}   // namespace f4m_1420d8890

// @f4 0x1420d88b0
namespace f4m_1420d88b0 {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int FUN_1420d88b0();
};

int BGSActionData::FUN_1420d88b0() {
    return 0;
}
}   // namespace f4m_1420d88b0

// @f4 0x1420d88c0
namespace f4m_1420d88c0 {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int FUN_1420d88c0();
};

int BGSActionData::FUN_1420d88c0() {
    return 0;
}
}   // namespace f4m_1420d88c0

// @f4 0x1420d88f0
namespace f4m_1420d88f0 {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int FUN_1420d88f0();
};

int BGSActionData::FUN_1420d88f0() {
    return 0;
}
}   // namespace f4m_1420d88f0

// @f4 0x1420d8910
namespace f4m_1420d8910 {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int FUN_1420d8910();
};

int BGSActionData::FUN_1420d8910() {
    return 0;
}
}   // namespace f4m_1420d8910

// @f4 0x1420d8930
namespace f4m_1420d8930 {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int FUN_1420d8930();
};

int BGSActionData::FUN_1420d8930() {
    return 0;
}
}   // namespace f4m_1420d8930

// @f4 0x1420d8940
namespace f4m_1420d8940 {
struct Object;

struct Object
{
    uint8_t pad0[0x48];
    unsigned char m48; // +0x48
};


void* FUN_1420d8940(Object* apArg1)
{
    if (apArg1 != 0)
    {
        return &apArg1->m48;
    }
    return 0;
}
}   // namespace f4m_1420d8940

// @f4 0x1420d8950
namespace f4m_1420d8950 {
struct ThunkPrimaryBase_1420d8950 {
    virtual ~ThunkPrimaryBase_1420d8950();
    virtual void FUN_1420d8940();
    char pad[0x30];
};

struct ThunkSecondaryBase_1420d8950 {
    virtual void FUN_1420d8940();
};

class ThunkOwner_1420d8950 : public ThunkPrimaryBase_1420d8950, public ThunkSecondaryBase_1420d8950 {
public:
    // src: REASONED 0x1420d8950
    virtual void FUN_1420d8940();
};

template <class T>
void InstantiateVtable_1420d8950() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_1420d8950<ThunkOwner_1420d8950>();
}   // namespace f4m_1420d8950

// @f4 0x1420d895c
namespace f4m_1420d895c {
struct ThunkPrimaryBase_1420d895c {
    virtual ~ThunkPrimaryBase_1420d895c();
    virtual void FUN_1420d8940();
    char pad[0x40];
};

struct ThunkSecondaryBase_1420d895c {
    virtual void FUN_1420d8940();
};

class ThunkOwner_1420d895c : public ThunkPrimaryBase_1420d895c, public ThunkSecondaryBase_1420d895c {
public:
    // src: REASONED 0x1420d895c
    virtual void FUN_1420d8940();
};

template <class T>
void InstantiateVtable_1420d895c() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_1420d895c<ThunkOwner_1420d895c>();
}   // namespace f4m_1420d895c

// @f4 0x1420d8970
namespace f4m_1420d8970 {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int FUN_1420d8970();
};

int BGSActionData::FUN_1420d8970() {
    return 0;
}
}   // namespace f4m_1420d8970

// @f4 0x1420d8974
namespace f4m_1420d8974 {
struct ThunkPrimaryBase_1420d8974 {
    virtual ~ThunkPrimaryBase_1420d8974();
    virtual void FUN_1420d8970();
    char pad[0x30];
};

struct ThunkSecondaryBase_1420d8974 {
    virtual void FUN_1420d8970();
};

class ThunkOwner_1420d8974 : public ThunkPrimaryBase_1420d8974, public ThunkSecondaryBase_1420d8974 {
public:
    // src: REASONED 0x1420d8974
    virtual void FUN_1420d8970();
};

template <class T>
void InstantiateVtable_1420d8974() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_1420d8974<ThunkOwner_1420d8974>();
}   // namespace f4m_1420d8974

// @f4 0x1420d8980
namespace f4m_1420d8980 {
struct Object;

struct Object
{
    uint8_t pad0[0x48];
    unsigned char m48; // +0x48
};


void* FUN_1420d8980(Object* apArg1)
{
    if (apArg1 != 0)
    {
        return &apArg1->m48;
    }
    return 0;
}
}   // namespace f4m_1420d8980

// @f4 0x1420d8990
namespace f4m_1420d8990 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

// src: reasoned from the shared conversion virtual and secondary base displacement.
struct AvmObject;
struct DisplayObject;
struct ScriptObject;

struct DisplayBinding
{
    virtual AvmObject* FUN_1420d8980() = 0;

    DisplayObject* displayObject;
    ScriptObject* scriptObject;
    void* movieRoot;
    void* applicationDomain;
    void* eventHandlers;
    void* scriptClass;
};

struct AvmInterface
{
    virtual AvmObject* FUN_1420d8980() = 0;
};

template <class Interface>
struct AvmBinding : DisplayBinding, Interface
{
    AvmBinding() {}
    virtual AvmObject* FUN_1420d8980();
};

template AvmBinding<AvmInterface>::AvmBinding();

}
}
}
}   // namespace f4m_1420d8990

// @f4 0x1420d899c
namespace f4m_1420d899c {
struct ThunkPrimaryBase_1420d899c {
    virtual ~ThunkPrimaryBase_1420d899c();
    virtual void FUN_1420d8980();
    char pad[0x40];
};

struct ThunkSecondaryBase_1420d899c {
    virtual void FUN_1420d8980();
};

class ThunkOwner_1420d899c : public ThunkPrimaryBase_1420d899c, public ThunkSecondaryBase_1420d899c {
public:
    // src: REASONED 0x1420d899c
    virtual void FUN_1420d8980();
};

template <class T>
void InstantiateVtable_1420d899c() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_1420d899c<ThunkOwner_1420d899c>();
}   // namespace f4m_1420d899c

// @f4 0x1420d89a8
namespace f4m_1420d89a8 {
struct ThunkPrimaryBase_1420d89a8 {
    virtual ~ThunkPrimaryBase_1420d89a8();
    virtual void FUN_1420d8980();
    char pad[0x48];
};

struct ThunkSecondaryBase_1420d89a8 {
    virtual void FUN_1420d8980();
};

class ThunkOwner_1420d89a8 : public ThunkPrimaryBase_1420d89a8, public ThunkSecondaryBase_1420d89a8 {
public:
    // src: REASONED 0x1420d89a8
    virtual void FUN_1420d8980();
};

template <class T>
void InstantiateVtable_1420d89a8() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_1420d89a8<ThunkOwner_1420d89a8>();
}   // namespace f4m_1420d89a8

// @f4 0x1420d89c0
namespace f4m_1420d89c0 {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int FUN_1420d89c0();
};

int BGSActionData::FUN_1420d89c0() {
    return 0;
}
}   // namespace f4m_1420d89c0

// @f4 0x1420d89c4
namespace f4m_1420d89c4 {
namespace Scaleform {
namespace GFx {
class DisplayObject;
class AvmDisplayObjBase;

namespace AS3 {
// src: PC_PDB_2019 0x1420d89c4 (AS3 unit only)
// src: reasoned from the adjacent display object conversions and secondary base offset.
class AvmDisplayObj
{
public:
    virtual AvmDisplayObjBase* FUN_1420d89c0() = 0;

    DisplayObject* displayObject;
    class MovieRoot* root;
    class VMAppDomain* appDomain;
    class Object* asObject;
    const char* className;
    unsigned flags;
};

class AvmDisplayInterface
{
public:
    virtual AvmDisplayObjBase* FUN_1420d89c0() = 0;
};

template <class Interface>
class AvmDisplayAdapter : public AvmDisplayObj, public Interface
{
public:
    AvmDisplayAdapter() {}
    virtual AvmDisplayObjBase* FUN_1420d89c0();
};

template AvmDisplayAdapter<AvmDisplayInterface>::AvmDisplayAdapter();
}
}
}
}   // namespace f4m_1420d89c4

// @f4 0x1420d89d0
namespace f4m_1420d89d0 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

// src: reasoned from the secondary base adjustment and shared virtual entry.
// Only the extent of the primary object's state is known.
class PrimaryObject
{
public:
    virtual void FUN_1420d89c0() = 0;

private:
    std::aligned_storage<0x48 - sizeof(void*), 8>::type state;
};

class SecondaryInterface
{
public:
    virtual void FUN_1420d89c0() = 0;
};

template <class Base>
class InterfaceImplementation : public Base, public SecondaryInterface
{
public:
    InterfaceImplementation() {}
    virtual void FUN_1420d89c0() override;
};

// The secondary virtual entry forwards to the primary implementation.
template InterfaceImplementation<PrimaryObject>::InterfaceImplementation();

}
}
}
}   // namespace f4m_1420d89d0

// @f4 0x1420d89e0
namespace f4m_1420d89e0 {
struct Object_1420d89e0
{
    uint8_t unk00[0x6d];   
    uint8_t count;         
};

void* FUN_1420d89e0(Object_1420d89e0* object)
{
    if (object == 0)
        return 0;

    uint64_t offset = object->count;
    return (uint8_t*)object + offset * 4;
}
}   // namespace f4m_1420d89e0

// @f4 0x1420d8a00
namespace f4m_1420d8a00 {
// src: PC_PDB_2019 0x1420d8a00

namespace Scaleform {
namespace GFx {

class InteractiveObject;

namespace AS3 {

class AvmInteractiveObj;

// Interface object attached to a display object; the fifth virtual slot
// hands back the AS3 wrapper bound to it.
class AvmDisplayObjBase
{
public:
    virtual void* GetInterface0();
    virtual void* GetInterface1();
    virtual void* GetInterface2();
    virtual void* GetInterface3();
    virtual void* GetInterface4();
    virtual void* GetInterface5();
};

} // namespace AS3

class DisplayObject
{
public:
    unsigned long long unk00;
    unsigned long long unk08;
    unsigned long long unk10;
    unsigned long long unk18;
    unsigned long long unk20;
    unsigned long long unk28;
    unsigned long long unk30;
    unsigned long long unk38;
    unsigned long long unk40;
    unsigned long long unk48;
    unsigned long long unk50;
    unsigned long long unk58;
    unsigned long long unk60;
    unsigned char unk68;
    unsigned char unk69;
    unsigned char unk6a;
    unsigned char unk6b;
    unsigned char unk6c;
    unsigned char AvmObjIndex;  // 0x6d: which interface slot is bound
};

class InteractiveObject : public DisplayObject
{
public:
    unsigned long long unk90;
    unsigned long long unk98;
    unsigned long long unka0;
    unsigned long long unka8;
    unsigned long long unkb0;
    unsigned long long unkb8;
    unsigned long long unkc0;
    unsigned long long unkc8;
    unsigned long long unkd0;
};

namespace AS3 {

AvmInteractiveObj* ToAvmInteractiveObj(InteractiveObject* po)
{
    if (!po)
        return 0;

    // The interface object lives inside the display object's interface table.
    AvmDisplayObjBase* pbase =
        (AvmDisplayObjBase*)((char*)po + (unsigned long long)po->AvmObjIndex * 4);
    void* pobj = pbase->GetInterface5();

    // Its wrapper starts 0x48 bytes into the object handed back.
    return pobj ? (AvmInteractiveObj*)((char*)pobj - 0x48) : 0;
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1420d8a00

// @f4 0x1420d8a30
namespace f4m_1420d8a30 {
// src: PC_PDB_2019 0x1420d8a30

namespace Scaleform {
namespace GFx {

namespace AS3 {

class AvmInteractiveObjBase;

// AVM side of a display object.
class AvmDisplayObjBase
{
public:
    virtual ~AvmDisplayObjBase();
    // Interface base of the interactive part, or null when there is none.
    virtual AvmInteractiveObjBase* GetInteractiveObjBase();

private:
    unsigned char m_pad[0x38 - 0x08];
};

// The display object base, only the AVM link is used here.
class DisplayObjectBase
{
public:
    AvmDisplayObjBase* GetAvmObj() const
    {
        return (AvmDisplayObjBase*)((unsigned int*)this + AvmObjOffset);
    }

private:
    unsigned char m_pad[0x6c];
    unsigned char AVMFlags;     // 0x6c
    unsigned char AvmObjOffset; // 0x6d
};

class InteractiveObject : public DisplayObjectBase
{
};

class AvmInteractiveObjBase
{
public:
    virtual ~AvmInteractiveObjBase();
};

class AvmInteractiveObj : public AvmDisplayObjBase,
                          public AvmInteractiveObjBase
{
public:
    unsigned char MouseOverCnt; // 0x40
    unsigned char Flags;        // 0x41
};

AvmInteractiveObj* ToAvmInteractiveObj(InteractiveObject* po)
{
    if (po)
    {
        AvmInteractiveObjBase* pbase = po->GetAvmObj()->GetInteractiveObjBase();
        if (pbase)
            return static_cast<AvmInteractiveObj*>(pbase);
    }
    return 0;
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1420d8a30

// @f4 0x1420d8a60
namespace f4m_1420d8a60 {
struct Object;

struct Object
{
    uint8_t pad0[0x38];
    unsigned char m38; // +0x38
};


void* FUN_1420d8a60(Object* apArg1)
{
    if (apArg1 != 0)
    {
        return &apArg1->m38;
    }
    return 0;
}
}   // namespace f4m_1420d8a60

// @f4 0x1420d8a70
namespace f4m_1420d8a70 {
struct ThunkPrimaryBase_1420d8a70 {
    virtual ~ThunkPrimaryBase_1420d8a70();
    virtual void FUN_1420d8a60();
    char pad[0x30];
};

struct ThunkSecondaryBase_1420d8a70 {
    virtual void FUN_1420d8a60();
};

class ThunkOwner_1420d8a70 : public ThunkPrimaryBase_1420d8a70, public ThunkSecondaryBase_1420d8a70 {
public:
    // src: REASONED 0x1420d8a70
    virtual void FUN_1420d8a60();
};

template <class T>
void InstantiateVtable_1420d8a70() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_1420d8a70<ThunkOwner_1420d8a70>();
}   // namespace f4m_1420d8a70

// @f4 0x1420d8a7c
namespace f4m_1420d8a7c {
namespace Scaleform {
namespace GFx {
namespace AS3 {

// src: reasoned from the adjacent AVM conversion methods and secondary base adjustment
class AvmPrimaryBase
{
public:
    virtual void* FUN_1420d8a60() = 0;

    void* displayObject;
    void* scriptObject;
    void* appDomain;
    void* className;
    void* movieRoot;
    void* parent;
    void* eventHandlers;
    uintptr_t flags;
};

class AvmSecondaryBase
{
public:
    virtual void* FUN_1420d8a60() = 0;
};

template <class Primary, class Secondary>
class AvmAdapter : public Primary, public Secondary
{
public:
    AvmAdapter() {}
    virtual void* FUN_1420d8a60();
};

template AvmAdapter<AvmPrimaryBase, AvmSecondaryBase>::AvmAdapter();

}
}
}
}   // namespace f4m_1420d8a7c

// @f4 0x1420d8a90
namespace f4m_1420d8a90 {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int FUN_1420d8a90();
};

int BGSActionData::FUN_1420d8a90() {
    return 0;
}
}   // namespace f4m_1420d8a90

// @f4 0x1420d8aa0
namespace f4m_1420d8aa0 {
struct Object;

struct Object
{
    uint8_t pad0[0x38];
    unsigned char m38; // +0x38
};


void* FUN_1420d8aa0(Object* apArg1)
{
    if (apArg1 != 0)
    {
        return &apArg1->m38;
    }
    return 0;
}
}   // namespace f4m_1420d8aa0

// @f4 0x1420d8ab0
namespace f4m_1420d8ab0 {
namespace Scaleform {
namespace GFx {
class AvmSpriteBase;
namespace AS3 {

struct AvmSpritePrimaryBase_1420d8ab0 {
    virtual ~AvmSpritePrimaryBase_1420d8ab0();
    virtual Scaleform::GFx::AvmSpriteBase* ToAvmSpriteBase();
    char pad[0x30];
};

struct AvmSpriteSecondaryBase_1420d8ab0 {
    virtual Scaleform::GFx::AvmSpriteBase* ToAvmSpriteBase();
};

class AvmSprite : public AvmSpritePrimaryBase_1420d8ab0, public AvmSpriteSecondaryBase_1420d8ab0 {
public:
    // src: RTTI 0x1420d8ab0
    virtual Scaleform::GFx::AvmSpriteBase* ToAvmSpriteBase();
};

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

template <class T>
void InstantiateVtable_1420d8ab0() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_1420d8ab0<Scaleform::GFx::AS3::AvmSprite>();
}   // namespace f4m_1420d8ab0

// @f4 0x1420d8abc
namespace f4m_1420d8abc {
namespace Scaleform {
namespace GFx {
class InteractiveObject {};
class Sprite : public InteractiveObject {};

class AvmSpriteBase
{
public:
    virtual AvmSpriteBase* ToAvmSpriteBase() = 0;
};

namespace AS3 {
class AvmInteractiveObj
{
public:
    explicit AvmInteractiveObj(InteractiveObject* po);
    virtual AvmSpriteBase* ToAvmSpriteBase();

private:
    // src: reasoned layout of the primary display object and its script state
    InteractiveObject* pDispObj;
    class MovieRoot* pMovieRoot;
    class ASVM* pVM;
    class Object* pAS3Obj;
    class Class* pClass;
    class AppDomain* pAppDomain;
    class StringNode* pClassName;
    class EventHandlers* pHandlers;
};

static_assert(sizeof(AvmInteractiveObj) == 72, "Secondary sprite interface offset");

// src: PC_PDB_2019 0x1420d8abc
// The same override serves both the interactive object and the sprite interface.
class AvmSprite : public AvmInteractiveObj, public AvmSpriteBase
{
public:
    explicit AvmSprite(Sprite* po);
    virtual AvmSpriteBase* ToAvmSpriteBase() override;
};

// src: PC_PDB_2019 0x14205ed20
AvmSprite::AvmSprite(Sprite* po) : AvmInteractiveObj(po)
{
}
}
}
}
}   // namespace f4m_1420d8abc

// @f4 0x1420d8ad0
namespace f4m_1420d8ad0 {
struct Object;

struct Object
{
    uint8_t pad0[0x38];
    unsigned char m38; // +0x38
};


void* FUN_1420d8ad0(Object* apArg1)
{
    if (apArg1 != 0)
    {
        return &apArg1->m38;
    }
    return 0;
}
}   // namespace f4m_1420d8ad0

// @f4 0x1420d8ae0
namespace f4m_1420d8ae0 {
namespace Scaleform {
namespace GFx {
class AvmInteractiveObjBase;
namespace AS3 {

struct AvmButtonPrimaryBase_1420d8ae0 {
    virtual ~AvmButtonPrimaryBase_1420d8ae0();
    virtual Scaleform::GFx::AvmInteractiveObjBase* ToAvmInteractiveObjBase();
    char pad[0x30];
};

struct AvmButtonSecondaryBase_1420d8ae0 {
    virtual Scaleform::GFx::AvmInteractiveObjBase* ToAvmInteractiveObjBase();
};

class AvmButton : public AvmButtonPrimaryBase_1420d8ae0, public AvmButtonSecondaryBase_1420d8ae0 {
public:
    // src: RTTI 0x1420d8ae0
    virtual Scaleform::GFx::AvmInteractiveObjBase* ToAvmInteractiveObjBase();
};

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

template <class T>
void InstantiateVtable_1420d8ae0() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_1420d8ae0<Scaleform::GFx::AS3::AvmButton>();
}   // namespace f4m_1420d8ae0

// @f4 0x1420d8af0
namespace f4m_1420d8af0 {
struct Object;

struct Object
{
    uint8_t pad0[0x38];
    unsigned char m38; // +0x38
};


void* FUN_1420d8af0(Object* apArg1)
{
    if (apArg1 != 0)
    {
        return &apArg1->m38;
    }
    return 0;
}
}   // namespace f4m_1420d8af0

// @f4 0x1420d8b00
namespace f4m_1420d8b00 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

// src: reasoned from the two virtual interfaces and the secondary base offset
struct AvmObjectInterface
{
    virtual void* FUN_1420d8af0() = 0;
    void* displayObject;
    void* movie;
    void* scriptObject;
    void* applicationDomain;
    void* parent;
    void* eventHandlers;
};

struct AvmInteractiveInterface
{
    virtual void* FUN_1420d8af0() = 0;
};

// The secondary interface forwards to the same override as the primary one.
template <class Interface>
struct AvmObjectImpl : AvmObjectInterface, Interface
{
    AvmObjectImpl() {}
    virtual void* FUN_1420d8af0();
};

template AvmObjectImpl<AvmInteractiveInterface>::AvmObjectImpl();

}
}
}
}   // namespace f4m_1420d8b00

// @f4 0x1420d8b0c
namespace f4m_1420d8b0c {
struct ThunkPrimaryBase_1420d8b0c {
    virtual ~ThunkPrimaryBase_1420d8b0c();
    virtual void FUN_1420d8af0();
    char pad[0x40];
};

struct ThunkSecondaryBase_1420d8b0c {
    virtual void FUN_1420d8af0();
};

class ThunkOwner_1420d8b0c : public ThunkPrimaryBase_1420d8b0c, public ThunkSecondaryBase_1420d8b0c {
public:
    // src: REASONED 0x1420d8b0c
    virtual void FUN_1420d8af0();
};

template <class T>
void InstantiateVtable_1420d8b0c() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_1420d8b0c<ThunkOwner_1420d8b0c>();
}   // namespace f4m_1420d8b0c

// @f4 0x1420d8b18
namespace f4m_1420d8b18 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

// src: PC_PDB_2019 0x1420d8b18
// The neighbouring AVM conversions and the adjustment identify a secondary
// interface. Only the extent of the primary object is known here.
struct AvmPrimary
{
    virtual void* FUN_1420d8af0() = 0;
    std::aligned_storage<0x50 - sizeof(void*), 8>::type displayState;
};

struct AvmInterface
{
    virtual void* FUN_1420d8af0() = 0;
};

// src: reasoned from the shared override on both interfaces.
// Q14: Instantiate the constructor to emit the secondary virtual entry.
template <class Interface>
struct AvmImplementation : AvmPrimary, Interface
{
    AvmImplementation() {}
    virtual void* FUN_1420d8af0();
};

template AvmImplementation<AvmInterface>::AvmImplementation();

}
}
}
}   // namespace f4m_1420d8b18

// @f4 0x1420d8b30
namespace f4m_1420d8b30 {
struct Object;

struct Object
{
    uint8_t pad0[0x38];
    unsigned char m38; // +0x38
};


void* FUN_1420d8b30(Object* apArg1)
{
    if (apArg1 != 0)
    {
        return &apArg1->m38;
    }
    return 0;
}
}   // namespace f4m_1420d8b30

// @f4 0x1420d8b40
namespace f4m_1420d8b40 {
namespace Scaleform {
namespace GFx {

class AvmInteractiveObjBase;
class DisplayObject;

class AvmSpriteBase {
public:
    virtual AvmInteractiveObjBase* ToAvmInteractiveObjBase() = 0;
};

namespace AS3 {

class VMAppDomain;
class MovieRoot;

// src: reasoned layout of the primary display container base.
class AvmDisplayObjContainer {
public:
    virtual AvmInteractiveObjBase* ToAvmInteractiveObjBase() = 0;

    DisplayObject* displayObject;
    void* scriptObject;
    void* collectibleObject;
    const char* className;
    VMAppDomain* appDomain;
    MovieRoot* movieRoot;
};

// src: PC_PDB_2019 0x1420d8b40
// The secondary AvmSpriteBase interface shares the display container override.
class AvmSprite : public AvmDisplayObjContainer, public AvmSpriteBase {
public:
    template <class T>
    explicit AvmSprite(T* po) { displayObject = po; }
    virtual AvmInteractiveObjBase* ToAvmInteractiveObjBase();
};

template AvmSprite::AvmSprite(DisplayObject* po);

}
}
}
}   // namespace f4m_1420d8b40

// @f4 0x1420d8b4c
namespace f4m_1420d8b4c {
namespace Scaleform {
namespace GFx {
class AvmInteractiveObjBase;
namespace AS3 {

struct AvmSpritePrimaryBase_1420d8b4c {
    virtual ~AvmSpritePrimaryBase_1420d8b4c();
    virtual Scaleform::GFx::AvmInteractiveObjBase* ToAvmInteractiveObjBase();
    char pad[0x40];
};

struct AvmSpriteSecondaryBase_1420d8b4c {
    virtual Scaleform::GFx::AvmInteractiveObjBase* ToAvmInteractiveObjBase();
};

class AvmSprite : public AvmSpritePrimaryBase_1420d8b4c, public AvmSpriteSecondaryBase_1420d8b4c {
public:
    // src: RTTI 0x1420d8b4c
    virtual Scaleform::GFx::AvmInteractiveObjBase* ToAvmInteractiveObjBase();
};

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

template <class T>
void InstantiateVtable_1420d8b4c() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_1420d8b4c<Scaleform::GFx::AS3::AvmSprite>();
}   // namespace f4m_1420d8b4c

// @f4 0x1420d8b60
namespace f4m_1420d8b60 {
// The Scaleform display-object and AS3 sprite types are not in the shared headers yet (the pack carries no include/
// for them), so the parts this unit touches are declared here. Everything else stays opaque.

namespace Scaleform
{
namespace GFx
{
// A display object that carries an AS3 sprite slot number in its header.
class InteractiveObject
{
public:
    uint8_t m_displayObject[0x6d];   // 0x00: the DisplayObject part of the object
    uint8_t m_avmSlot;               // 0x6d: the slot of this object's AS3 sprite
};

namespace AS3
{
class AvmSprite;

// One entry of the AS3 sprite table.
struct AvmSlot
{
    uint32_t m_value;   // 0x00
};

AvmSprite* ToAvmSprite(InteractiveObject* po);
}
}
}

// src: PC_PDB_2019 0x1420d8b60
Scaleform::GFx::AS3::AvmSprite* Scaleform::GFx::AS3::ToAvmSprite(Scaleform::GFx::InteractiveObject* po)
{
    return reinterpret_cast<AvmSprite*>(reinterpret_cast<AvmSlot*>(po) + po->m_avmSlot);
}
}   // namespace f4m_1420d8b60

// @f4 0x1420d8b70
namespace f4m_1420d8b70 {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int FUN_1420d8b70();
};

int BGSActionData::FUN_1420d8b70() {
    return 0;
}
}   // namespace f4m_1420d8b70

// @f4 0x1420d8b74
namespace f4m_1420d8b74 {
struct ThunkPrimaryBase_1420d8b74 {
    virtual ~ThunkPrimaryBase_1420d8b74();
    virtual void FUN_1420d8b70();
    char pad[0x30];
};

struct ThunkSecondaryBase_1420d8b74 {
    virtual void FUN_1420d8b70();
};

class ThunkOwner_1420d8b74 : public ThunkPrimaryBase_1420d8b74, public ThunkSecondaryBase_1420d8b74 {
public:
    // src: REASONED 0x1420d8b74
    virtual void FUN_1420d8b70();
};

template <class T>
void InstantiateVtable_1420d8b74() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_1420d8b74<ThunkOwner_1420d8b74>();
}   // namespace f4m_1420d8b74

// @f4 0x1420d8b80
namespace f4m_1420d8b80 {
struct ThunkPrimaryBase_1420d8b80 {
    virtual ~ThunkPrimaryBase_1420d8b80();
    virtual void FUN_1420d8b70();
    char pad[0x40];
};

struct ThunkSecondaryBase_1420d8b80 {
    virtual void FUN_1420d8b70();
};

class ThunkOwner_1420d8b80 : public ThunkPrimaryBase_1420d8b80, public ThunkSecondaryBase_1420d8b80 {
public:
    // src: REASONED 0x1420d8b80
    virtual void FUN_1420d8b70();
};

template <class T>
void InstantiateVtable_1420d8b80() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_1420d8b80<ThunkOwner_1420d8b80>();
}   // namespace f4m_1420d8b80

// @f4 0x1420d8b90
namespace f4m_1420d8b90 {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int FUN_1420d8b90();
};

int BGSActionData::FUN_1420d8b90() {
    return 0;
}
}   // namespace f4m_1420d8b90

// @f4 0x1420d8ba0
namespace f4m_1420d8ba0 {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int FUN_1420d8ba0();
};

int BGSActionData::FUN_1420d8ba0() {
    return 0;
}
}   // namespace f4m_1420d8ba0

// @f4 0x1420d8ba4
namespace f4m_1420d8ba4 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

// src: reasoned from the adjacent AVM base conversions and the secondary interface offset
class AvmSpriteBase;

struct AvmDisplayInterface
{
    virtual AvmSpriteBase* FUN_1420d8ba0() = 0;
    class DisplayObject* displayObject;
    class MovieImpl* movie;
    class Object* scriptObject;
    class AppDomain* appDomain;
    class StringNode* className;
    class EventDispatcher* dispatcher;
};

struct AvmInteractiveInterface
{
    virtual AvmSpriteBase* FUN_1420d8ba0() = 0;
};

// The secondary interface shares the conversion with the display interface.
template <class Interface>
struct AvmInteractiveAdapter : AvmDisplayInterface, Interface
{
    AvmInteractiveAdapter() {}
    virtual AvmSpriteBase* FUN_1420d8ba0() override;
};

template AvmInteractiveAdapter<AvmInteractiveInterface>::AvmInteractiveAdapter();

}
}
}
}   // namespace f4m_1420d8ba4

// @f4 0x1420d8bb0
namespace f4m_1420d8bb0 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

// src: reasoned from the adjacent display object conversions and secondary base adjustment
class AvmDisplayObjBase;

class DisplayObjectAdapter
{
public:
    virtual AvmDisplayObjBase* FUN_1420d8ba0() = 0;

private:
    // Only the extent of the adapter state is known.
    std::aligned_storage<0x40, 8>::type adapterState;
};

class DisplayObjectInterface
{
public:
    virtual AvmDisplayObjBase* FUN_1420d8ba0() = 0;
};

// The secondary interface forwards to the same override as the primary base.
template <class Interface>
class AvmAdapter : public DisplayObjectAdapter, public Interface
{
public:
    AvmAdapter() {}
    virtual AvmDisplayObjBase* FUN_1420d8ba0();
};

template AvmAdapter<DisplayObjectInterface>::AvmAdapter();

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1420d8bb0

// @f4 0x1420d8bc0
namespace f4m_1420d8bc0 {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int FUN_1420d8bc0();
};

int BGSActionData::FUN_1420d8bc0() {
    return 0;
}
}   // namespace f4m_1420d8bc0

// @f4 0x1420d8bc4
namespace f4m_1420d8bc4 {
namespace Scaleform {
namespace GFx {
class AvmTextFieldBase;
namespace AS3 {

struct AvmButtonPrimaryBase_1420d8bc4 {
    virtual ~AvmButtonPrimaryBase_1420d8bc4();
    virtual Scaleform::GFx::AvmTextFieldBase* ToAvmTextFieldBase();
    char pad[0x30];
};

struct AvmButtonSecondaryBase_1420d8bc4 {
    virtual Scaleform::GFx::AvmTextFieldBase* ToAvmTextFieldBase();
};

class AvmButton : public AvmButtonPrimaryBase_1420d8bc4, public AvmButtonSecondaryBase_1420d8bc4 {
public:
    // src: RTTI 0x1420d8bc4
    virtual Scaleform::GFx::AvmTextFieldBase* ToAvmTextFieldBase();
};

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

template <class T>
void InstantiateVtable_1420d8bc4() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_1420d8bc4<Scaleform::GFx::AS3::AvmButton>();
}   // namespace f4m_1420d8bc4

// @f4 0x1420d8bd0
namespace f4m_1420d8bd0 {
struct Object;

struct Object
{
    uint8_t pad0[0x50];
    unsigned char m50; // +0x50
};


void* FUN_1420d8bd0(Object* apArg1)
{
    if (apArg1 != 0)
    {
        return &apArg1->m50;
    }
    return 0;
}
}   // namespace f4m_1420d8bd0

// @f4 0x1420d8be0
namespace f4m_1420d8be0 {
struct ThunkPrimaryBase_1420d8be0 {
    virtual ~ThunkPrimaryBase_1420d8be0();
    virtual void FUN_1420d8bd0();
    char pad[0x30];
};

struct ThunkSecondaryBase_1420d8be0 {
    virtual void FUN_1420d8bd0();
};

class ThunkOwner_1420d8be0 : public ThunkPrimaryBase_1420d8be0, public ThunkSecondaryBase_1420d8be0 {
public:
    // src: REASONED 0x1420d8be0
    virtual void FUN_1420d8bd0();
};

template <class T>
void InstantiateVtable_1420d8be0() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_1420d8be0<ThunkOwner_1420d8be0>();
}   // namespace f4m_1420d8be0

// @f4 0x1420d8bec
namespace f4m_1420d8bec {
struct ThunkPrimaryBase_1420d8bec {
    virtual ~ThunkPrimaryBase_1420d8bec();
    virtual void FUN_1420d8bd0();
    char pad[0x40];
};

struct ThunkSecondaryBase_1420d8bec {
    virtual void FUN_1420d8bd0();
};

class ThunkOwner_1420d8bec : public ThunkPrimaryBase_1420d8bec, public ThunkSecondaryBase_1420d8bec {
public:
    // src: REASONED 0x1420d8bec
    virtual void FUN_1420d8bd0();
};

template <class T>
void InstantiateVtable_1420d8bec() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_1420d8bec<ThunkOwner_1420d8bec>();
}   // namespace f4m_1420d8bec

// @f4 0x1420d8bf8
namespace f4m_1420d8bf8 {
namespace Scaleform {
namespace GFx {
class AvmTextFieldBase
{
public:
    virtual AvmTextFieldBase* FUN_1420d8bd0() = 0;
};

namespace AS3 {
// src: reasoned from the adjacent ToAvmTextFieldBase overrides.
// Only the extent of the primary base is known here.
class AvmInteractiveObj
{
public:
    virtual AvmTextFieldBase* FUN_1420d8bd0() = 0;

private:
    void* displayObject;
    void* scriptObject;
    void* movieRoot;
    void* appDomain;
    void* className;
    void* loaderInfo;
    void* eventHandlers;
    void* focusHandler;
    void* mouseHandler;
};

template <class Base>
class AvmTextField : public Base, public AvmTextFieldBase
{
public:
    AvmTextField() {}
    virtual AvmTextFieldBase* FUN_1420d8bd0();
};

// The secondary interface shares the primary virtual override.
template AvmTextField<AvmInteractiveObj>::AvmTextField();
}
}
}
}   // namespace f4m_1420d8bf8

// @f4 0x1420d8c10
namespace f4m_1420d8c10 {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int FUN_1420d8c10();
};

int BGSActionData::FUN_1420d8c10() {
    return 0;
}
}   // namespace f4m_1420d8c10

// @f4 0x1420d8c14
namespace f4m_1420d8c14 {
struct ThunkPrimaryBase_1420d8c14 {
    virtual ~ThunkPrimaryBase_1420d8c14();
    virtual void FUN_1420d8c10();
    char pad[0x30];
};

struct ThunkSecondaryBase_1420d8c14 {
    virtual void FUN_1420d8c10();
};

class ThunkOwner_1420d8c14 : public ThunkPrimaryBase_1420d8c14, public ThunkSecondaryBase_1420d8c14 {
public:
    // src: REASONED 0x1420d8c14
    virtual void FUN_1420d8c10();
};

template <class T>
void InstantiateVtable_1420d8c14() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_1420d8c14<ThunkOwner_1420d8c14>();
}   // namespace f4m_1420d8c14

// @f4 0x1420d8c20
namespace f4m_1420d8c20 {
struct ThunkPrimaryBase_1420d8c20 {
    virtual ~ThunkPrimaryBase_1420d8c20();
    virtual void FUN_1420d8c10();
    char pad[0x40];
};

struct ThunkSecondaryBase_1420d8c20 {
    virtual void FUN_1420d8c10();
};

class ThunkOwner_1420d8c20 : public ThunkPrimaryBase_1420d8c20, public ThunkSecondaryBase_1420d8c20 {
public:
    // src: REASONED 0x1420d8c20
    virtual void FUN_1420d8c10();
};

template <class T>
void InstantiateVtable_1420d8c20() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_1420d8c20<ThunkOwner_1420d8c20>();
}   // namespace f4m_1420d8c20

// @f4 0x1420d8c30
namespace f4m_1420d8c30 {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int FUN_1420d8c30();
};

int BGSActionData::FUN_1420d8c30() {
    return 0;
}
}   // namespace f4m_1420d8c30

// @f4 0x1420d8c34
namespace f4m_1420d8c34 {
namespace Scaleform {
namespace GFx {
class DisplayObject;
class AvmTextFieldBase;

// src: reasoned from the adjacent display object conversion methods.
class AvmInteractiveObjBase
{
public:
    virtual AvmTextFieldBase* FUN_1420d8c30() = 0;
};

namespace AS3 {
class Object;
class MovieRoot;

class AvmDisplayObj
{
public:
    virtual AvmTextFieldBase* FUN_1420d8c30() = 0;

    DisplayObject* displayObject;
    Object* scriptObject;
    MovieRoot* movieRoot;
    AvmDisplayObj* parent;
    AvmDisplayObj* previous;
    AvmDisplayObj* next;
};

// src: reasoned from the secondary interface adjustment at 0x1420d8c34.
class AvmInteractiveObj : public AvmDisplayObj, public AvmInteractiveObjBase
{
public:
    template <class T>
    explicit AvmInteractiveObj(T* object)
    {
        displayObject = object;
    }

    virtual AvmTextFieldBase* FUN_1420d8c30();
};

template AvmInteractiveObj::AvmInteractiveObj(DisplayObject*);
}
}
}
}   // namespace f4m_1420d8c34

// @f4 0x1420d8c40
namespace f4m_1420d8c40 {
namespace Scaleform {
namespace GFx {
class AvmTextFieldBase;

namespace AS3 {
// src: reasoned from the adjacent display object conversions and secondary base offset.
// The PC_PDB_2019 0x1420d8c40 hint for ToAvmSprite conflicts with its registered address.
class AvmObjectBase
{
public:
    virtual AvmTextFieldBase* FUN_1420d8c30() = 0;

    void* displayObject;
    void* as3Object;
    void* movieRoot;
    void* prototype;
    void* parent;
    void* eventHandlers;
    void* scriptObject;
    void* binding;
};

class AvmObjectInterface
{
public:
    virtual AvmTextFieldBase* FUN_1420d8c30() = 0;
};

// src: reasoned. The secondary interface forwards to the primary virtual override.
template <class Interface>
class AvmObject : public AvmObjectBase, public Interface
{
public:
    AvmObject() {}
    virtual AvmTextFieldBase* FUN_1420d8c30();
};

template AvmObject<AvmObjectInterface>::AvmObject();
}
}
}
}   // namespace f4m_1420d8c40

// @f4 0x1420d8c50
namespace f4m_1420d8c50 {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int FUN_1420d8c50();
};

int BGSActionData::FUN_1420d8c50() {
    return 0;
}
}   // namespace f4m_1420d8c50

// @f4 0x1420d8c60
namespace f4m_1420d8c60 {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int FUN_1420d8c60();
};

int BGSActionData::FUN_1420d8c60() {
    return 0;
}
}   // namespace f4m_1420d8c60

// @f4 0x1420d8c64
namespace f4m_1420d8c64 {
namespace Scaleform {
namespace GFx {

class DisplayObject;
class AvmTextFieldBase;

// src: reasoned from the secondary display object interface
class AvmDisplayObjBase
{
public:
    virtual AvmTextFieldBase* ToAvmTextFieldBase() = 0;
};

namespace AS3 {

// src: reasoned primary base layout from the secondary interface offset
class DisplayObjectState
{
public:
    virtual AvmTextFieldBase* ToAvmTextFieldBase() = 0;

    DisplayObject* displayObject;
    class Object* scriptObject;
    class MovieRoot* movieRoot;
    class VMAppDomain* domain;
    class Class* scriptClass;
    class EventHandlers* handlers;
};

// src: PC_PDB_2019 0x1420d8c64
// Both interfaces dispatch to the same override through different base pointers.
class AvmDisplayObj : public DisplayObjectState, public AvmDisplayObjBase
{
public:
    AvmDisplayObj(DisplayObject* po);
    virtual AvmTextFieldBase* ToAvmTextFieldBase();
};

AvmDisplayObj::AvmDisplayObj(DisplayObject* po) : DisplayObjectState()
{
    displayObject = po;
}

}
}
}
}   // namespace f4m_1420d8c64

// @f4 0x1420d8c70
namespace f4m_1420d8c70 {
namespace Scaleform {
namespace GFx {
    class DisplayObject;
    class AvmTextFieldBase;

    namespace AS3 {
        // src: reasoned from the primary and secondary virtual entries.
        class DisplayObjectPrimary
        {
        public:
            virtual AvmTextFieldBase* ToAvmTextFieldBase() = 0;
            std::aligned_storage<0x40, 8>::type state;
        };

        class DisplayObjectInterface
        {
        public:
            virtual AvmTextFieldBase* ToAvmTextFieldBase() = 0;
        };

        // src: PC_PDB_2019 0x1420d8c70
        class AvmDisplayObj : public DisplayObjectPrimary, public DisplayObjectInterface
        {
        public:
            template <class T>
            explicit AvmDisplayObj(T*) {}
            virtual AvmTextFieldBase* ToAvmTextFieldBase();
        };

        // Instantiate the virtual tables and the secondary interface thunk.
        template AvmDisplayObj::AvmDisplayObj(DisplayObject* po);
    }
}
}
}   // namespace f4m_1420d8c70

// @f4 0x1420d8c80
namespace f4m_1420d8c80 {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int FUN_1420d8c80();
};

int BGSActionData::FUN_1420d8c80() {
    return 0;
}
}   // namespace f4m_1420d8c80

// @f4 0x1420d8c84
namespace f4m_1420d8c84 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

// src: reasoned from the neighboring AVM conversion methods and the secondary base offset.
class AvmTextFieldBase;
class AvmDisplayInterface
{
public:
    virtual AvmTextFieldBase* FUN_1420d8c80() = 0;

    void* displayObject;
    void* scriptObject;
    void* scriptClass;
    void* applicationDomain;
    void* className;
    void* eventHandlers;
};

class AvmInteractiveInterface
{
public:
    virtual AvmTextFieldBase* FUN_1420d8c80() = 0;
};

// The same conversion is available through both interfaces.
template <class Interface>
class AvmDisplayAdapter : public AvmDisplayInterface, public Interface
{
public:
    AvmDisplayAdapter() {}
    virtual AvmTextFieldBase* FUN_1420d8c80();
};

template AvmDisplayAdapter<AvmInteractiveInterface>::AvmDisplayAdapter();

}
}
}
}   // namespace f4m_1420d8c84

// @f4 0x1420d8c90
namespace f4m_1420d8c90 {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int FUN_1420d8c90();
};

int BGSActionData::FUN_1420d8c90() {
    return 0;
}
}   // namespace f4m_1420d8c90

// @f4 0x1420d8c94
namespace f4m_1420d8c94 {
namespace Scaleform {
namespace GFx {
class AvmTextFieldBase;
class DisplayObject;

namespace AS3 {
class VMAppDomain;
class MovieRoot;
namespace Instances { namespace fl_display { class DisplayObject; } }

// src: reasoned partial layout from the secondary base displacement and display object accessors
struct DisplayObjectBinding
{
    virtual AvmTextFieldBase* FUN_1420d8c90() = 0;

    DisplayObject* displayObject;
    Instances::fl_display::DisplayObject* scriptObject;
    VMAppDomain* appDomain;
    MovieRoot* movieRoot;
    const char* className;
    unsigned flags;
};

struct TextFieldInterface
{
    virtual AvmTextFieldBase* FUN_1420d8c90() = 0;
};

// src: reasoned from the adjacent text field conversions and secondary virtual entry
template <class Interface>
struct DisplayBinding : DisplayObjectBinding, Interface
{
    DisplayBinding() {}
    virtual AvmTextFieldBase* FUN_1420d8c90();
};

template DisplayBinding<TextFieldInterface>::DisplayBinding();
}
}
}
}   // namespace f4m_1420d8c94

// @f4 0x1420d8ca0
namespace f4m_1420d8ca0 {
struct ThunkPrimaryBase_1420d8ca0 {
    virtual ~ThunkPrimaryBase_1420d8ca0();
    virtual void FUN_1420d8c90();
    char pad[0x40];
};

struct ThunkSecondaryBase_1420d8ca0 {
    virtual void FUN_1420d8c90();
};

class ThunkOwner_1420d8ca0 : public ThunkPrimaryBase_1420d8ca0, public ThunkSecondaryBase_1420d8ca0 {
public:
    // src: REASONED 0x1420d8ca0
    virtual void FUN_1420d8c90();
};

template <class T>
void InstantiateVtable_1420d8ca0() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_1420d8ca0<ThunkOwner_1420d8ca0>();
}   // namespace f4m_1420d8ca0

// @f4 0x1420d8cac
namespace f4m_1420d8cac {
struct ThunkPrimaryBase_1420d8cac {
    virtual ~ThunkPrimaryBase_1420d8cac();
    virtual void FUN_1420d8c90();
    char pad[0x48];
};

struct ThunkSecondaryBase_1420d8cac {
    virtual void FUN_1420d8c90();
};

class ThunkOwner_1420d8cac : public ThunkPrimaryBase_1420d8cac, public ThunkSecondaryBase_1420d8cac {
public:
    // src: REASONED 0x1420d8cac
    virtual void FUN_1420d8c90();
};

template <class T>
void InstantiateVtable_1420d8cac() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_1420d8cac<ThunkOwner_1420d8cac>();
}   // namespace f4m_1420d8cac

// @f4 0x1420d8cc0
namespace f4m_1420d8cc0 {
struct Object;

struct Object
{
    uint8_t pad0[0x48];
    unsigned char m48; // +0x48
};


void* FUN_1420d8cc0(Object* apArg1)
{
    if (apArg1 != 0)
    {
        return &apArg1->m48;
    }
    return 0;
}
}   // namespace f4m_1420d8cc0

// @f4 0x1420d8cd0
namespace f4m_1420d8cd0 {
struct ThunkPrimaryBase_1420d8cd0 {
    virtual ~ThunkPrimaryBase_1420d8cd0();
    virtual void FUN_1420d8cc0();
    char pad[0x30];
};

struct ThunkSecondaryBase_1420d8cd0 {
    virtual void FUN_1420d8cc0();
};

class ThunkOwner_1420d8cd0 : public ThunkPrimaryBase_1420d8cd0, public ThunkSecondaryBase_1420d8cd0 {
public:
    // src: REASONED 0x1420d8cd0
    virtual void FUN_1420d8cc0();
};

template <class T>
void InstantiateVtable_1420d8cd0() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_1420d8cd0<ThunkOwner_1420d8cd0>();
}   // namespace f4m_1420d8cd0

// @f4 0x1420d8cdc
namespace f4m_1420d8cdc {
namespace Scaleform {
namespace GFx {
class InteractiveObject;
class AvmTextFieldBase;

namespace AS3 {

// src: Reasoned from the adjacent AvmDisplayObj conversions and the secondary interface offset.
// The primary base layout is inferred. Only its size is known here.
class DisplayObjectBinding
{
public:
    virtual AvmTextFieldBase* FUN_1420d8cc0() = 0;

    InteractiveObject* po;
    void* asObject;
    void* appDomain;
    void* className;
    void* eventHandlers;
    void* parent;
    void* movieRoot;
    uint32_t flags;
    uint32_t refCount;
};

class DisplayObjectInterface
{
public:
    virtual AvmTextFieldBase* FUN_1420d8cc0() = 0;
};

// src: PC_PDB_2019 0x1420d8cdc (the suggested free function is bound elsewhere)
// The secondary interface shares the primary override.
template <class Object>
class InteractiveBinding : public DisplayObjectBinding, public DisplayObjectInterface
{
public:
    explicit InteractiveBinding(Object* object) { po = object; }
    virtual AvmTextFieldBase* FUN_1420d8cc0();
};

template InteractiveBinding<InteractiveObject>::InteractiveBinding(InteractiveObject*);

}
}
}
}   // namespace f4m_1420d8cdc

// @f4 0x1420d8d00
namespace f4m_1420d8d00 {
unsigned char FUN_142086f10(void*);
void FUN_1420ce7d0(void*, int);

void FUN_1420d8d00(void* apArg1)
{
    FUN_1420ce7d0(apArg1, FUN_142086f10(apArg1));
}
}   // namespace f4m_1420d8d00

// @f4 0x1420d8d80
namespace f4m_1420d8d80 {
struct Object2
{
    unsigned char m0;
};

unsigned char* FUN_142087060(void*, unsigned char*, int*);
void FUN_1420d21f0(void*, int);

void* FUN_1420d8d80(void* apArg1, Object2* apArg2)
{
    Object2* res = apArg2;
    unsigned char cr;
    int val;
    if (*FUN_142087060(apArg1, &cr, &val) != 0)
    {
        FUN_1420d21f0(apArg1, val);
        res->m0 = 1;
        return res;
    }
    res->m0 = 0;
    return res;
}
}   // namespace f4m_1420d8d80

// @f4 0x1420d8de0
namespace f4m_1420d8de0 {
struct Object;

struct Object
{
    unsigned char m0; // +0x0
};

void FUN_142087300(void*, void*, void*);
void FUN_1420d0e90(void*, double);

void* FUN_1420d8de0(void* apArg1, Object* apArg2)
{
    double tmp;
    unsigned char tmp2;
    apArg2->m0 = 1;
    FUN_142087300(apArg1, &tmp2, &tmp);
    if (tmp2 != 0)
    {
        FUN_1420d0e90(apArg1, tmp);
        return apArg2;
    }
    apArg2->m0 = 0;
    return apArg2;
}
}   // namespace f4m_1420d8de0

// @f4 0x1420d8e40
namespace f4m_1420d8e40 {
namespace Scaleform
{
namespace GFx
{
namespace NumberUtil
{
double POSITIVE_INFINITY(); // src: PC_PDB_2019 0x1421ae900
double POSITIVE_ZERO();     // src: PC_PDB_2019 0x1421ae940
}

namespace AS3
{
class CheckResult // src: PC_PDB_2019 0x1420d8e40
{
public:
    CheckResult(bool result) : Result(result) {}
    operator bool() const { return Result; }

private:
    bool Result;
};

class Value // src: PC_PDB_2019 0x1420d8e40
{
public:
    CheckResult ToNumberValueInline();
    void SetNumber(double number); // src: PC_PDB_2019 0x1420d0e90

private:
    enum KindType // src: PC_PDB_2019 0x1420873d0
    {
        // src: reasoned from the numeric conversion for each kind.
        kUndefined,
        kBoolean,
        kInt,
        kUInt,
        kNumber,
        kKindMask = 0x1f
    };

    union Extra // src: PC_PDB_2019 0x1420d8e40
    {
        void* pointer; // src: reasoned from the eight-byte auxiliary storage.
    };

    union VU // src: PC_PDB_2019 0x1420d8e40
    {
        // src: reasoned from the scalar loads for the numeric conversions.
        bool boolean;
        int integer;
        unsigned int unsignedInteger;
        double number;
        // src: reasoned from the size of the value payload.
        struct
        {
            void* first;
            void* second;
        } pointers;
    };

    CheckResult Convert2NumberInternal(double& number, KindType kind) const; // src: PC_PDB_2019 0x1420873d0

    unsigned long Flags;
    Extra Bonus;
    VU value;
};

// src: PC_PDB_2019 0x1420d8e40
CheckResult Value::ToNumberValueInline()
{
    const KindType kind = static_cast<KindType>(Flags & kKindMask);
    CheckResult result(true);
    double number;
    bool converted = true;

    switch (kind)
    {
    case kUndefined:
        number = NumberUtil::POSITIVE_INFINITY();
        break;
    case kBoolean:
        number = value.boolean ? 1.0 : NumberUtil::POSITIVE_ZERO();
        break;
    case kInt:
        number = value.integer;
        break;
    case kUInt:
        number = value.unsignedInteger;
        break;
    case kNumber:
        number = value.number;
        break;
    default:
    {
        const CheckResult conversion = Convert2NumberInternal(number, kind);
        converted = conversion;
        break;
    }
    }

    if (converted)
        SetNumber(number);
    else
        result = CheckResult(false);
    return result;
}
}
}
}
}   // namespace f4m_1420d8e40
