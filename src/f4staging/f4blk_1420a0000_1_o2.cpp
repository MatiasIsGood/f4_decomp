// src/f4staging/f4blk_1420a0000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1420a1790
namespace f4m_1420a1790 {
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
    uint8_t pad0[0x20];
    Object3* m20; // +0x20
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    uint8_t pad8[0x40];
    void* m48; // +0x48
};


void* FUN_1420a1790(Object* apArg1)
{
    apArg1->m18->m20->vf4();
    return apArg1->m18->m20->m48;
}
}   // namespace f4m_1420a1790

// @f4 0x1420a1820
namespace f4m_1420a1820 {
namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Instances { namespace fl { class Namespace; } }

class Object {
public:
    void* vtable;
    void* pRCCollector;
    void* pPrev;
    void* pNext;
    uint32_t RefCount;
    void AddRef() { RefCount = (RefCount + 1) & 0x8fbfffff; }
};
class Class : public Object {};
struct ValueUnion {
    Object* VObj;
    void* V2;
    ValueUnion() {}
    ValueUnion(Object* apObject) : VObj(apObject) {}
};
class Value {
public:
    enum KindType { kUndefined = 0, kObject = 12, kClass = 13 };
    struct Extra {
        void* pWeakProxy;
        Extra() : pWeakProxy(0) {}
    };
    unsigned long Flags;
    Extra Bonus;
    ValueUnion value;
    Value() : Flags(0) {}
    void SetKind(KindType aKind) { Flags = (Flags & ~0x1fu) | aKind; }
    void AssignUnsafe(Object* apObject) {
        SetKind(kObject);
        value = ValueUnion(apObject);
        if (apObject) apObject->AddRef();
    }
    void AssignUnsafe(Class* apClass) {
        SetKind(kClass);
        value = ValueUnion(apClass);
        if (apClass) apClass->AddRef();
    }
    void AssignUnsafe(Instances::fl::Namespace* apNamespace);
};
extern "C" void FUN_142180fd0(Value* apValue, void* apObj);
// src: PC_PDB_2019 0x1420a1820
Value GetAbsObject(unsigned __int64 addr) {
    Value result;
    int type = static_cast<int>(addr & 6);
    addr -= type;
    switch (type) {
    case 0: result.AssignUnsafe(reinterpret_cast<Object*>(addr)); break;
    case 2: result.AssignUnsafe(reinterpret_cast<Class*>(addr)); break;
    case 4: result.AssignUnsafe(reinterpret_cast<Instances::fl::Namespace*>(addr)); break;
    case 6: FUN_142180fd0(&result, reinterpret_cast<void*>(addr)); break;
    }
    return result;
}
}
}
}
}   // namespace f4m_1420a1820

// @f4 0x1420a18b0
namespace f4m_1420a18b0 {
void FUN_1420a18d0();

void FUN_1420a18b0(void)
{
    FUN_1420a18d0();
    return;
}
}   // namespace f4m_1420a18b0

// @f4 0x1420a18b8
namespace f4m_1420a18b8 {
namespace Scaleform {
class String;
namespace GFx {
namespace AS3 {

struct AvmButtonPrimaryBase_1420a18b8 {
    virtual ~AvmButtonPrimaryBase_1420a18b8();
    virtual const char* GetAbsolutePath(Scaleform::String* buf) const;
    char pad[0x30];
};

struct AvmButtonSecondaryBase_1420a18b8 {
    virtual const char* GetAbsolutePath(Scaleform::String* buf) const;
};

class AvmButton : public AvmButtonPrimaryBase_1420a18b8, public AvmButtonSecondaryBase_1420a18b8 {
public:
    // src: RTTI 0x1420a18b8
    virtual const char* GetAbsolutePath(Scaleform::String* buf) const;
};

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

template <class T>
void InstantiateVtable_1420a18b8() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_1420a18b8<Scaleform::GFx::AS3::AvmButton>();
}   // namespace f4m_1420a18b8

// @f4 0x1420a18c4
namespace f4m_1420a18c4 {
namespace Scaleform {
class String;
namespace GFx {
namespace AS3 {

struct AvmButtonPrimaryBase_1420a18c4 {
    virtual ~AvmButtonPrimaryBase_1420a18c4();
    virtual const char* GetAbsolutePath(Scaleform::String* buf) const;
    char pad[0x40];
};

struct AvmButtonSecondaryBase_1420a18c4 {
    virtual const char* GetAbsolutePath(Scaleform::String* buf) const;
};

class AvmButton : public AvmButtonPrimaryBase_1420a18c4, public AvmButtonSecondaryBase_1420a18c4 {
public:
    // src: RTTI 0x1420a18c4
    virtual const char* GetAbsolutePath(Scaleform::String* buf) const;
};

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

template <class T>
void InstantiateVtable_1420a18c4() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_1420a18c4<Scaleform::GFx::AS3::AvmButton>();
}   // namespace f4m_1420a18c4

// @f4 0x1420a1950
namespace f4m_1420a1950 {
void FUN_1420a18d0();

void FUN_1420a1950(void)
{
    FUN_1420a18d0();
    return;
}
}   // namespace f4m_1420a1950

// @f4 0x1420a1958
namespace f4m_1420a1958 {
namespace Scaleform {
class String;
namespace GFx {
namespace AS3 {

struct AvmInteractiveObjPrimaryBase {
    virtual ~AvmInteractiveObjPrimaryBase();
    virtual const char* GetAbsolutePath(Scaleform::String* buf) const;
    char pad[0x30];
};

struct AvmInteractiveObjSecondaryBase {
    virtual const char* GetAbsolutePath(Scaleform::String* buf) const;
};

class AvmInteractiveObj : public AvmInteractiveObjPrimaryBase, public AvmInteractiveObjSecondaryBase {
public:
    // src: RTTI 0x1420a1958
    virtual const char* GetAbsolutePath(Scaleform::String* buf) const;
};

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

template <class T>
void InstantiateAvmInteractiveObjVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateAvmInteractiveObjVtable<Scaleform::GFx::AS3::AvmInteractiveObj>();
}   // namespace f4m_1420a1958

// @f4 0x1420a1964
namespace f4m_1420a1964 {
namespace Scaleform {
class String;
namespace GFx {
namespace AS3 {

struct AvmInteractiveObjPrimaryBase_1420a1964 {
    virtual ~AvmInteractiveObjPrimaryBase_1420a1964();
    virtual const char* GetAbsolutePath(Scaleform::String* buf) const;
    char pad[0x40];
};

struct AvmInteractiveObjSecondaryBase_1420a1964 {
    virtual const char* GetAbsolutePath(Scaleform::String* buf) const;
};

class AvmInteractiveObj : public AvmInteractiveObjPrimaryBase_1420a1964, public AvmInteractiveObjSecondaryBase_1420a1964 {
public:
    // src: RTTI 0x1420a1964
    virtual const char* GetAbsolutePath(Scaleform::String* buf) const;
};

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

template <class T>
void InstantiateVtable_1420a1964() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_1420a1964<Scaleform::GFx::AS3::AvmInteractiveObj>();
}   // namespace f4m_1420a1964

// @f4 0x1420a1970
namespace f4m_1420a1970 {
void FUN_1420a18d0();

void FUN_1420a1970(void)
{
    FUN_1420a18d0();
    return;
}
}   // namespace f4m_1420a1970

// @f4 0x1420a1978
namespace f4m_1420a1978 {
struct ThunkPrimaryBase_1420a1978 {
    virtual ~ThunkPrimaryBase_1420a1978();
    virtual void FUN_1420a1970();
    char pad[0x30];
};

struct ThunkSecondaryBase_1420a1978 {
    virtual void FUN_1420a1970();
};

class ThunkOwner_1420a1978 : public ThunkPrimaryBase_1420a1978, public ThunkSecondaryBase_1420a1978 {
public:
    // src: REASONED 0x1420a1978
    virtual void FUN_1420a1970();
};

template <class T>
void InstantiateVtable_1420a1978() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_1420a1978<ThunkOwner_1420a1978>();
}   // namespace f4m_1420a1978

// @f4 0x1420a1990
namespace f4m_1420a1990 {
namespace Scaleform
{
class String;

namespace GFx
{
namespace AS3
{
// src: PC_PDB_2019 0x1420a1990
class AvmDisplayObj
{
public:
    virtual const char* GetAbsolutePath(String* ppath) const;
};

class AvmInteractiveObj : public AvmDisplayObj
{};

class AvmTextField : public AvmInteractiveObj
{
public:
    virtual const char* GetAbsolutePath(String* ppath) const;
};

// src: PC_PDB_2019 0x1420a1990
const char* AvmTextField::GetAbsolutePath(String* ppath) const
{
    return AvmDisplayObj::GetAbsolutePath(ppath);
}
}
}
}
}   // namespace f4m_1420a1990

// @f4 0x1420a1998
namespace f4m_1420a1998 {
struct ThunkPrimaryBase_1420a1998 {
    virtual ~ThunkPrimaryBase_1420a1998();
    virtual void FUN_1420a1990();
    char pad[0x30];
};

struct ThunkSecondaryBase_1420a1998 {
    virtual void FUN_1420a1990();
};

class ThunkOwner_1420a1998 : public ThunkPrimaryBase_1420a1998, public ThunkSecondaryBase_1420a1998 {
public:
    // src: REASONED 0x1420a1998
    virtual void FUN_1420a1990();
};

template <class T>
void InstantiateVtable_1420a1998() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_1420a1998<ThunkOwner_1420a1998>();
}   // namespace f4m_1420a1998

// @f4 0x1420a19a4
namespace f4m_1420a19a4 {
struct ThunkPrimaryBase_1420a19a4 {
    virtual ~ThunkPrimaryBase_1420a19a4();
    virtual void FUN_1420a1990();
    char pad[0x40];
};

struct ThunkSecondaryBase_1420a19a4 {
    virtual void FUN_1420a1990();
};

class ThunkOwner_1420a19a4 : public ThunkPrimaryBase_1420a19a4, public ThunkSecondaryBase_1420a19a4 {
public:
    // src: REASONED 0x1420a19a4
    virtual void FUN_1420a1990();
};

template <class T>
void InstantiateVtable_1420a19a4() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_1420a19a4<ThunkOwner_1420a19a4>();
}   // namespace f4m_1420a19a4

// @f4 0x1420a19b0
namespace f4m_1420a19b0 {
namespace Scaleform
{
    class String;

    namespace GFx
    {
        class DisplayObject;

        namespace AS3
        {
            // src: reasoned from the neighbouring GetAbsolutePath overrides and base adjustment.
            // Only the extent of the primary base is known. Its members are inferred.
            class DisplayObjectAdapter
            {
            public:
                virtual const char* FUN_1420a1990(String*) const = 0;

                DisplayObject* displayObject;
                void* scriptObject;
                void* appDomain;
                void* className;
                void* eventHandlers;
                void* parent;
                void* root;
                void* displayList;
                void* timeline;
            };

            class SpriteInterface
            {
            public:
                virtual const char* FUN_1420a1990(String*) const = 0;
            };

            // src: reasoned secondary interface thunk for the path override
            template <class Interface>
            class SpriteAdapter : public DisplayObjectAdapter, public Interface
            {
            public:
                SpriteAdapter() {}
                virtual const char* FUN_1420a1990(String*) const;
            };

            template SpriteAdapter<SpriteInterface>::SpriteAdapter();
        }
    }
}
}   // namespace f4m_1420a19b0

// @f4 0x1420a19c0
namespace f4m_1420a19c0 {
void FUN_1420a18d0();

void FUN_1420a19c0(void)
{
    FUN_1420a18d0();
    return;
}
}   // namespace f4m_1420a19c0

// @f4 0x1420a19c8
namespace f4m_1420a19c8 {
struct ThunkPrimaryBase_1420a19c8 {
    virtual ~ThunkPrimaryBase_1420a19c8();
    virtual void FUN_1420a19c0();
    char pad[0x30];
};

struct ThunkSecondaryBase_1420a19c8 {
    virtual void FUN_1420a19c0();
};

class ThunkOwner_1420a19c8 : public ThunkPrimaryBase_1420a19c8, public ThunkSecondaryBase_1420a19c8 {
public:
    // src: REASONED 0x1420a19c8
    virtual void FUN_1420a19c0();
};

template <class T>
void InstantiateVtable_1420a19c8() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_1420a19c8<ThunkOwner_1420a19c8>();
}   // namespace f4m_1420a19c8

// @f4 0x1420a19e0
namespace f4m_1420a19e0 {
struct UnkObject_1420a19e0
{
    uint8_t unk00[0x88];
    uint16_t flags;                 
};

uint32_t FUN_1420a19e0(const UnkObject_1420a19e0* self)
{
    return (self->flags >> 3) & 1;
}
}   // namespace f4m_1420a19e0

// @f4 0x1420a19f0
namespace f4m_1420a19f0 {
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


void* FUN_1420a19f0(Object* apArg1, Object2* apArg2)
{
    apArg2->m0 = apArg1->vf3(3);
    return apArg2;
}
}   // namespace f4m_1420a19f0

// @f4 0x1420a1a20
namespace f4m_1420a1a20 {
namespace Scaleform {

template<class T>
class FixedSizeHash;

template<class T, int SID>
struct AllocatorLH;

template<class C, class U, class HashF>
struct HashNode {
    struct NodeRef {
        const C* pFirst;
        const U* pSecond;
    };
    struct NodeHashF;
    struct NodeAltHashF;

    C First;
    U Second;
};

template<class C, class HashF>
class HashsetCachedNodeEntry;

template<class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase {
public:
    char* pTable;

private:
    template<class K>
    __int64 findIndexAlt(const K& key) const;

    template<class K>
    void add(void* pmemAddr, const K& key, unsigned __int64 hashValue) throw();

public:
    template<class K>
    const C* GetAlt(const K& key) const {
        __int64 idx = findIndexAlt(key);
        if (idx >= 0) {
            return reinterpret_cast<const C*>(pTable + ((idx + 1) << 5));
        }
        return 0;
    }

    template<class K>
    void Add(void* pmemAddr, const K& key, unsigned __int64 hashValue) {
        add(pmemAddr, key, hashValue);
    }
};

template<class T>
class Pickable {
public:
    T* pV;
    Pickable(T* p) : pV(p) {}
};

namespace GFx {
namespace AS3 {

template<int Stat>
class RefCountBaseGC {
public:
    char pad00[0x20];
    mutable unsigned int RefCount; // +0x20

private:
    void ReleaseInternal() const;

public:
    void Release() const {
        if ((RefCount & 0x3FFFFFu) != 0) {
            --RefCount;
            ReleaseInternal();
        }
    }
};

template<class T>
class SPtr {
public:
    T* pObject;

    SPtr(T* p) : pObject(p) {}
    ~SPtr() {
        T* p = pObject;
        if (p && ((reinterpret_cast<unsigned __int64>(p) & 1) == 0)) {
            p->Release();
        }
    }
};

namespace Abc {
class MbiInd {
public:
    int Ind;
};
}

namespace InstanceTraits {
class Traits : public RefCountBaseGC<328> {};
}

typedef HashNode<Abc::MbiInd, SPtr<InstanceTraits::Traits>, FixedSizeHash<Abc::MbiInd>> Node_1420a1a20;
typedef HashSetBase<
    Node_1420a1a20,
    Node_1420a1a20::NodeHashF,
    Node_1420a1a20::NodeAltHashF,
    AllocatorLH<Abc::MbiInd, 340>,
    HashsetCachedNodeEntry<Node_1420a1a20, Node_1420a1a20::NodeHashF>
> Map_1420a1a20;

class VMAbcFile {
public:
    virtual void v00();
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual void v20();
    virtual void v28();
    virtual void v30();
    virtual Pickable<InstanceTraits::Traits> MakeFunctionTraits(Abc::MbiInd ind);

    char pad08[0x68];
    Map_1420a1a20 FunctionTraits; // +0x70

    InstanceTraits::Traits* GetFunctionTraits_1420a1a20(Abc::MbiInd mbi_ind);
};

InstanceTraits::Traits* VMAbcFile::GetFunctionTraits_1420a1a20(Abc::MbiInd mbi_ind) {
    Abc::MbiInd ind = mbi_ind;
    const Node_1420a1a20* node = FunctionTraits.GetAlt(mbi_ind);
    if (node) {
        const SPtr<InstanceTraits::Traits>* sp = &node->Second;
        if (sp) {
            return sp->pObject;
        }
    }
    Pickable<InstanceTraits::Traits> raw = MakeFunctionTraits(ind);
    {
        SPtr<InstanceTraits::Traits> tmp(raw.pV);
        Node_1420a1a20::NodeRef ref;
        ref.pFirst = &mbi_ind;
        ref.pSecond = &tmp;
        unsigned __int64 hash = 5381;
        unsigned __int64 size = sizeof(Abc::MbiInd);
        const unsigned char* bytes = reinterpret_cast<const unsigned char*>(&mbi_ind);
        while (size) {
            hash = hash * 65599 + bytes[--size];
        }
        FunctionTraits.Add(&FunctionTraits, ref, hash);
    }
    return raw.pV;
}

}
}
}
}   // namespace f4m_1420a1a20

// @f4 0x1420a1cf0
namespace f4m_1420a1cf0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual Object2* vf7();
    uint8_t pad8[0x78];
    Object3* m80; // +0x80
};

struct Object2
{
    uint8_t pad0[0x30];
    void* m30; // +0x30
};

struct Object3
{
    uint8_t pad0[0x198];
    void* m198; // +0x198
};


void* FUN_1420a1cf0(Object* apArg1)
{
    Object2* result = apArg1->vf7();
    if (result != 0)
    {
        return result->m30;
    }
    return apArg1->m80->m198;
}
}   // namespace f4m_1420a1cf0

// @f4 0x1420a1d40
namespace f4m_1420a1d40 {
__int64 FUN_142088350(__int64, __int64);
__int64 FUN_1420a1da0(__int64, __int64);

__int64 FUN_1420a1d40(__int64 obj, __int64 obj2)
{
    __int64 value3;
    __int64 value4;
    unsigned int value5;
    __int64 result2;
    unsigned int value6;
    __int64 result3;
    unsigned int value = *(int*)((char*)obj2 + 0x10);
    __int64 result = obj;
    __int64 ptr = obj2 + 16;
    unsigned int value2 = value & 31;
    if (value2 == 10) {
        value3 = *(__int64*)((char*)ptr + 0x10);
        value5 = *(unsigned char*)FUN_1420a1da0((__int64)&value4, value3);
        result2 = result;
        *(unsigned char*)result = (unsigned char)value5;
        return result2;
    }
    if (value2 + -2 <= 2) {
        value6 = *(unsigned char*)FUN_142088350(ptr, (__int64)&value4);
        result3 = result;
        *(unsigned char*)result = (unsigned char)value6;
        return result3;
    }
    *(unsigned char*)result = 0;
    return result;
}
}   // namespace f4m_1420a1d40

// @f4 0x1420a1da0
namespace f4m_1420a1da0 {
#pragma warning(suppress: 4273)
extern "C" double __cdecl strtod(const char* str, char** endptr);
extern const double DAT_142d20df0; // 4294967295.0

// src: PC_PDB_2019 0x1420a1da0
namespace Scaleform { namespace GFx {

class ASStringManager;

struct ASStringNode
{
    const char* pData;            // +0x00
    ASStringManager* pManager;    // +0x08
    ASStringNode* pLower;         // +0x10
    unsigned long RefCount;       // +0x18
    unsigned long HashFlags;      // +0x1c
    unsigned int Size;            // +0x20
};

namespace AS3 {

class CheckResult
{
public:
    CheckResult(bool r) : Result(r) {}
    operator bool() const { return Result; }
    bool Result;
};

CheckResult GetArrayInd(ASStringNode* sn, unsigned long& ind)
{
    unsigned int len = sn->Size;
    if (len != 0)
    {
        const char* str = sn->pData;
        if (str[0] == '0')
        {
            ind = 0;
            return len == 1;
        }
        if (str[0] >= '0' && str[0] <= '9')
        {
            for (unsigned int i = 1; i < len; ++i)
            {
                if (str[i] < '0' || str[i] > '9')
                    return false;
            }
            char* end;
            double d = strtod(str, &end);
            if (d <= DAT_142d20df0)
            {
                ind = (unsigned long)d;
                return true;
            }
        }
    }
    return false;
}

} } }
}   // namespace f4m_1420a1da0

// @f4 0x1420a1e60
namespace f4m_1420a1e60 {
// src: PC_PDB_2019 0x1420a1e60
namespace Scaleform {
namespace GFx {
namespace Value {
class ObjectInterface {
public:
    unsigned int GetArraySize(void *) const;
};
}
}
}

unsigned int Scaleform::GFx::Value::ObjectInterface::GetArraySize(void * value) const
{
    return *reinterpret_cast<const unsigned int*>(reinterpret_cast<const char*>(value) + 0x40);
}
}   // namespace f4m_1420a1e60

// @f4 0x1420a1e70
namespace f4m_1420a1e70 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    uint8_t pad0[0x20];
    Object3* m20; // +0x20
};

struct Object3
{
    uint8_t pad0[0x28];
    Object4* m28; // +0x28
};

struct Object4
{
    uint8_t pad0[0x28];
    Object5* m28; // +0x28
};

struct Object5
{
    uint8_t pad0[0x218];
    Object6* m218; // +0x218
};

struct Object6
{
    uint8_t pad0[0xc8];
    void* mc8; // +0xc8
};


void* FUN_1420a1e70(Object* apArg1)
{
    return apArg1->m0->m20->m28->m28->m218->mc8;
}
}   // namespace f4m_1420a1e70

// @f4 0x1420a1e90
namespace f4m_1420a1e90 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0x20];
    Object2* m20; // +0x20
};

struct Object2
{
    uint8_t pad0[0x28];
    Object3* m28; // +0x28
};

struct Object3
{
    uint8_t pad0[0x28];
    Object4* m28; // +0x28
};

struct Object4
{
    uint8_t pad0[0x218];
    Object5* m218; // +0x218
};

struct Object5
{
    uint8_t pad0[0xc8];
    void* mc8; // +0xc8
};


void* FUN_1420a1e90(Object* apArg1)
{
    return apArg1->m20->m28->m28->m218->mc8;
}
}   // namespace f4m_1420a1e90

// @f4 0x1420a1eb0
namespace f4m_1420a1eb0 {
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

uint64_t FUN_1420a1eb0(Word28Holder* object)
{
    return object->unk28;
}
}   // namespace f4m_1420a1eb0

// @f4 0x1420a1ec0
namespace f4m_1420a1ec0 {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int FUN_1420a1ec0();
};

int BGSActionData::FUN_1420a1ec0() {
    return 0;
}
}   // namespace f4m_1420a1ec0

// @f4 0x1420a1ed0
namespace f4m_1420a1ed0 {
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
    virtual void vf25();
};


void FUN_1420a1ed0(Object* apArg1)
{
    apArg1->m28->vf25();
}
}   // namespace f4m_1420a1ed0

// @f4 0x1420a1ee0
namespace f4m_1420a1ee0 {
// Returns the tagged word stored at the pointer with flag bit 1 (mask ~2) cleared.
unsigned __int64 FUN_1420a1ee0(const unsigned __int64* word)
{
    return *word & ~static_cast<unsigned __int64>(2);
}
}   // namespace f4m_1420a1ee0

// @f4 0x1420a1ef0
namespace f4m_1420a1ef0 {
struct Obj_1420a1ef0
{
    void* f;
    void* FUN_1420a1ef0();
};

void* Obj_1420a1ef0::FUN_1420a1ef0()
{
    return f;
}
}   // namespace f4m_1420a1ef0

// @f4 0x1420a1f00
namespace f4m_1420a1f00 {
// Returns the tagged word stored at the pointer with flag bit 0 (mask ~1) cleared.
unsigned __int64 FUN_1420a1f00(const unsigned __int64* word)
{
    return *word & ~static_cast<unsigned __int64>(1);
}
}   // namespace f4m_1420a1f00

// @f4 0x1420a1f10
namespace f4m_1420a1f10 {
struct LookupTable_1420a1f10 {
    uint64_t unk00;                     
    uint64_t unk08;                     
    uint64_t unk10;                     
    uint64_t unk18;                     
    uint64_t unk20;                     
    void* entries[1];                   
};

struct HeapRegion_1420a1f10;

struct HeapRegion_1420a1f10 {
    uint8_t unk00[0x20];                
    LookupTable_1420a1f10* lookup;      
};

void* FUN_1420a1f10(void* block, uint64_t index)
{
    uintptr_t address = (uintptr_t)block;
    HeapRegion_1420a1f10* region = (HeapRegion_1420a1f10*)(address & 0xfffffffffffff000ULL);
    int64_t offset = (int64_t)(address - (uintptr_t)region - 0x38);
    int64_t slotIndex = offset / 56;
    uintptr_t entry = (uintptr_t)region->lookup->entries[(uint32_t)slotIndex];
    uint8_t flags = *(uint8_t*)(entry + 0x90);
    if ((flags & 1) != 0) {
        uintptr_t base = *(uintptr_t*)(entry + 0x90) & 0xfffffffffffffffeULL;
        return *(void**)(base + index * 8 + 0x10);
    }
    return *(void**)(entry + index * 8 + 0x90);
}
}   // namespace f4m_1420a1f10

// @f4 0x1420a1f70
namespace f4m_1420a1f70 {
namespace Scaleform
{
namespace Render
{

class TreeNode;

class TreeNodeArray
{
public:
    TreeNode* GetAt(unsigned __int64 index) const;

private:
    // The first word holds the inline node pointers, or a heap pointer whose
    // low bit marks the indirect form.
    union
    {
        unsigned __int64 Tagged;
        struct
        {
            unsigned char Tag;
            unsigned char Tail[7];
        } Bytes;
    };
};

// src: PC_PDB_2019 0x1420a1f70
TreeNode* TreeNodeArray::GetAt(unsigned __int64 index) const
{
    if (Bytes.Tag & 1)
        return reinterpret_cast<TreeNode* const*>(Tagged & ~static_cast<unsigned __int64>(1))[index + 2];
    return reinterpret_cast<TreeNode* const*>(this)[index];
}

}
}
}   // namespace f4m_1420a1f70

// @f4 0x1420a1f90
namespace f4m_1420a1f90 {
namespace Scaleform { namespace GFx {

class AvmInteractiveObjBase;

struct Bridge
{
    void* m_vtable;
    virtual void* first();
    virtual AvmInteractiveObjBase* GetAvmIntObj();
};

class InteractiveObject
{
public:
    AvmInteractiveObjBase* GetAvmIntObj();

    char m_lead[0x6d];
    unsigned char m_kind;
};

}}

// src: PC_PDB_2019 0x1420a1f90
Scaleform::GFx::AvmInteractiveObjBase* Scaleform::GFx::InteractiveObject::GetAvmIntObj()
{
    Scaleform::GFx::Bridge* bridge = (Scaleform::GFx::Bridge*)((char*)this + (unsigned __int64)m_kind * 4);
    return bridge->GetAvmIntObj();
}
}   // namespace f4m_1420a1f90

// @f4 0x1420a1fa0
namespace f4m_1420a1fa0 {
struct Result_1420a1fa0
{
    uint8_t unk00[0x48];                     
};

struct Target_1420a1fa0
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual Result_1420a1fa0* unk28();
};

struct Node_1420a1fa0
{
    uint32_t slots[27];                      
    uint8_t unk6c;                           
    uint8_t index;                           
};

struct Level1_1420a1fa0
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
    Node_1420a1fa0* node;                    
};

struct Context_1420a1fa0
{
    uint64_t unk00;                          
    uint64_t unk08;                          
    Level1_1420a1fa0* level1;                
};

Result_1420a1fa0* FUN_1420a1fa0(Context_1420a1fa0* context)
{
    Level1_1420a1fa0* level1 = context->level1;
    Node_1420a1fa0* node = level1->node;
    if (node)
    {
        uint8_t index = node->index;
        Target_1420a1fa0* target = (Target_1420a1fa0*)(node->slots + index);
        Result_1420a1fa0* result = target->unk28();
        if (result)
            return result - 1;
    }
    return 0;
}
}   // namespace f4m_1420a1fa0

// @f4 0x1420a1ff0
namespace f4m_1420a1ff0 {
struct Inner_1420a1ff0;

struct Outer_1420a1ff0
{
    uint64_t unk00; 
    uint64_t unk08; 
    uint64_t unk10; 
    Inner_1420a1ff0* inner; 
};

struct Container_1420a1ff0
{
    uint32_t entries[4]; 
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
    uint32_t unk68; 
    uint8_t unk6c; 
    uint8_t selector; 
};

struct Inner_1420a1ff0
{
    uint64_t unk00; 
    uint64_t unk08; 
    uint64_t unk10; 
    uint64_t unk18; 
    uint64_t unk20; 
    uint64_t unk28; 
    uint64_t unk30; 
    Container_1420a1ff0* container; 
};

struct Dispatch_1420a1ff0
{
    virtual void unk00() = 0;
    virtual char* unk08() = 0;
};

char* FUN_1420a1ff0(const Outer_1420a1ff0* outer)
{
    Inner_1420a1ff0* inner = outer->inner;
    Container_1420a1ff0* container = inner->container;
    if (container != 0)
    {
        uint8_t index = container->selector;
        Dispatch_1420a1ff0* dispatch = (Dispatch_1420a1ff0*)&container->entries[index];
        char* result = dispatch->unk08();
        if (result != 0)
            return result - 0x38;
    }
    return 0;
}
}   // namespace f4m_1420a1ff0
