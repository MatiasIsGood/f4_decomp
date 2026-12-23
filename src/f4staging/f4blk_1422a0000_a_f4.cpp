// src/f4staging/f4blk_1422a0000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <cstring>
#include <string.h>
#include <intrin.h>

// @f4 0x1422aa310
namespace f4m_1422aa310 {
// src: PC_PDB_2019 0x1422aa310
namespace Scaleform { namespace GFx { namespace AS3 {
class VM;
class VMAppDomain;
template<int Stat> class RefCountBaseGC {
    char collectorState[32];
    unsigned refs;
    void ReleaseInternal() const;
public:
    void AddRef() { refs = (refs + 1) & 0x8fbfffff; }
    void Release() { if (refs & 0x3fffff) { --refs; ReleaseInternal(); } }
};
template<class T> class SPtr {
    T* ptr;
    void Release() {
        if (ptr) {
            if (reinterpret_cast<uintptr_t>(ptr) & 1)
                ptr = reinterpret_cast<T*>(reinterpret_cast<uintptr_t>(ptr) - 1);
            else
                ptr->Release();
        }
    }
public:
    T* operator->() const { return ptr; }
    ~SPtr() { Release(); }
    SPtr& operator=(const SPtr& rhs) {
        if (&rhs != this) {
            if (rhs.ptr) rhs.ptr->AddRef();
            Release();
            ptr = rhs.ptr;
        }
        return *this;
    }
};
class VMAppDomain : public RefCountBaseGC<328> {
public:
    SPtr<VMAppDomain> AddNewChild(VM&);
};
class VM { public: VMAppDomain& GetFrameAppDomain() const; };
struct Traits { char state[128]; VM* vm; };
namespace Instances { namespace fl_system { class ApplicationDomain; } }
struct Value {
    unsigned flags;
    void* bonus;
    Instances::fl_system::ApplicationDomain* object;
    bool IsNullOrUndefined() const {
        unsigned kind = flags & 31;
        return !kind || (((kind >= 12 && kind <= 15) || kind == 10) && !object);
    }
};
namespace Instances { namespace fl_system {
class ApplicationDomain {
    char objectBase[32];
    Traits* traits;
    char instanceState[16];
    SPtr<VMAppDomain> domain;
public:
    virtual void AS3Constructor(unsigned argc, const Value* argv);
};
void ApplicationDomain::AS3Constructor(unsigned argc, const Value* argv) {
    VM& vm = *traits->vm;
    if (argc && !argv->IsNullOrUndefined())
        domain = argv->object->domain->AddNewChild(vm);
    else
        domain = vm.GetFrameAppDomain().AddNewChild(vm);
}
} }
} } }
}   // namespace f4m_1422aa310

// @f4 0x1422aa410
namespace f4m_1422aa410 {
// ApplicationDomain vftable (no symbol-map name)
extern const void* const DAT_142ee3d50[];

namespace Scaleform
{
    typedef unsigned __int64 UPInt;

    namespace GFx
    {
        namespace AS3
        {
            template <int Stat>
            class RefCountBaseGC
            {
            public:
                void AddRef()
                {
                    ++RefCount;
                    RefCount &= ~0x70400000;
                }
                void Release()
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
                virtual ~RefCountBaseGC();

                void* unk08[3];
                unsigned RefCount;
            };

            template <class T>
            class Pickable
            {
            public:
                explicit Pickable(T* p) : pV(p) {}
                T* GetPtr() const { return pV; }

                T* pV;
            };

            // AS3 smart pointer: a set low bit marks a pointer that holds no reference
            template <class T>
            class SPtr
            {
            public:
                SPtr() : pObject(0) {}
                SPtr(T* p) : pObject(p)
                {
                    if (p)
                        p->AddRef();
                }
                SPtr(const Pickable<T>& v) : pObject(v.GetPtr()) {}
                ~SPtr()
                {
                    if (pObject && !((UPInt)pObject & 1))
                        pObject->Release();
                }

                SPtr& operator=(const SPtr& other)
                {
                    if (&other != this)
                    {
                        if (other.pObject)
                            other.pObject->AddRef();
                        Release();
                        pObject = other.pObject;
                    }
                    return *this;
                }
                SPtr& SetPtr(T* p);

                T* operator->() const { return pObject; }

            private:
                void Release()
                {
                    if (pObject)
                    {
                        if ((UPInt)pObject & 1)
                            pObject = (T*)((UPInt)pObject - 1);
                        else
                            pObject->Release();
                    }
                }

            public:
                T* pObject;
            };

            class VMAppDomain : public RefCountBaseGC<328>
            {
            };

            class VM
            {
            public:
                VMAppDomain& GetFrameAppDomain() const;
            };

            class Traits
            {
            public:
                void* Alloc() const;

                char unk00[0x80];
                VM* pVM;
            };

            namespace InstanceTraits
            {
                class Traits : public AS3::Traits
                {
                };
            }

            class Object : public RefCountBaseGC<328>
            {
            };

            class Value
            {
            public:
                enum KindType
                {
                    kUndefined = 0,
                    kBoolean = 1,
                    kString = 10,
                    kObject = 12,
                    kClass = 13,
                    kFunction = 14,
                    kThunkFunction = 15
                };

                KindType GetKind() const { return static_cast<KindType>(Flags & 0x1F); }
                bool IsUndefined() const { return GetKind() == kUndefined; }
                bool IsString() const { return GetKind() == kString; }
                bool IsObjectKind() const
                {
                    switch (GetKind())
                    {
                    case kObject:
                    case kClass:
                    case kFunction:
                    case kThunkFunction:
                        return true;
                    default:
                        return false;
                    }
                }
                bool IsNull() const { return (IsObjectKind() || IsString()) && value.VS.p1 == 0; }
                bool IsNullOrUndefined() const { return IsUndefined() || IsNull(); }
                bool AsBool() const { return value.VBool; }
                Object* GetObject() const { return (Object*)value.VS.p1; }

                unsigned long Flags;
                void* Bonus;
                union VU
                {
                    struct
                    {
                        void* p1;
                        void* p2;
                    } VS;
                    bool VBool;
                } value;
            };

            namespace Instances
            {
                namespace fl
                {
                    class Object : public AS3::Object
                    {
                    protected:
                        Object(InstanceTraits::Traits& t);

                    public:
                        InstanceTraits::Traits& GetInstanceTraits() const { return *pTraits; }
                        VM& GetVM() const { return *pTraits->pVM; }

                        InstanceTraits::Traits* pTraits;
                        void* unk30[2];
                    };
                }

                namespace fl_system
                {
                    // the ApplicationDomain vftable has no symbol-map name: stored by hand
                    class __declspec(novtable) ApplicationDomain : public fl::Object
                    {
                    public:
                        __forceinline ApplicationDomain(InstanceTraits::Traits& t)
                            : fl::Object(t), VMDomain((*reinterpret_cast<const void* const**>(this) = DAT_142ee3d50, &GetVM().GetFrameAppDomain()))
                        {
                        }

                        SPtr<VMAppDomain> VMDomain;
                    };

                    class LoaderContext : public fl::Object
                    {
                    public:
                        virtual void AS3Constructor(unsigned argc, const Value* argv);

                        SPtr<fl::Object> securityDomain;
                        SPtr<ApplicationDomain> applicationDomain;
                        bool checkPolicyFile;
                    };

                    // src: PC_PDB_2019 0x1422aa410
                    void LoaderContext::AS3Constructor(unsigned argc, const Value* argv)
                    {
                        if (argc > 0 && !argv[0].IsNullOrUndefined())
                            checkPolicyFile = argv[0].AsBool();
                        if (argc > 1 && !argv[1].IsNullOrUndefined())
                        {
                            ApplicationDomain* parentDomain = static_cast<ApplicationDomain*>(argv[1].GetObject());
                            InstanceTraits::Traits& itr = parentDomain->GetInstanceTraits();
                            applicationDomain = SPtr<ApplicationDomain>(Pickable<ApplicationDomain>(new (itr.Alloc()) ApplicationDomain(itr)));
                            applicationDomain->VMDomain.SetPtr(parentDomain->VMDomain.pObject);
                        }
                    }
                }
            }
        }
    }
}
}   // namespace f4m_1422aa410

// @f4 0x1422aaab0
namespace f4m_1422aaab0 {
namespace Scaleform
{
class RefCountVImpl
{
public:
    void Release();
    virtual void vfn00() = 0;
    virtual void vfn01() = 0;
    virtual void vfn02() = 0;
    virtual void vfn03() = 0;
    virtual void vfn04() = 0;
    virtual void vfn05() = 0;
};

template <class T>
class Ptr
{
public:
    T* pObject;

    Ptr(T* apObject) : pObject(apObject) {}
    ~Ptr()
    {
        if (pObject)
        {
            pObject->Release();
        }
    }

    operator bool() const { return pObject != 0; }
    T* operator->() const { return pObject; }
};

class IMEManagerBase : public RefCountVImpl
{
public:
    virtual void SetConversionMode(unsigned int mode) = 0;
};

namespace GFx
{
struct ASStringNode
{
    const char* pData;
};

class ASConstString
{
public:
    ASStringNode* pNode;
    bool operator==(const char* apStr) const
    {
        return std::strcmp(pNode->pData, apStr) == 0;
    }
};

class ASString : public ASConstString
{
};

class StateBag
{
public:
    virtual void vfn00();
    virtual void vfn01();
    virtual void vfn02();
    virtual IMEManagerBase* GetStateAddRef(unsigned int state) const;
};

class MovieImpl
{
public:
    uint64_t unk00;
    uint64_t unk08;
    StateBag stateBag;
};

namespace AS3
{
class Value
{
public:
    unsigned long Flags;
    uint64_t Bonus;
    uint64_t value0;
    uint64_t value1;
};

struct MovieHolder
{
    uint64_t unk00;
    uint64_t unk08;
    MovieImpl* pMovie;
};

class VM
{
public:
    uint64_t unk000; uint64_t unk008; uint64_t unk010; uint64_t unk018;
    uint64_t unk020; uint64_t unk028; uint64_t unk030; uint64_t unk038;
    uint64_t unk040; uint64_t unk048; uint64_t unk050; uint64_t unk058;
    uint64_t unk060; uint64_t unk068; uint64_t unk070; uint64_t unk078;
    uint64_t unk080; uint64_t unk088; uint64_t unk090; uint64_t unk098;
    uint64_t unk0a0; uint64_t unk0a8; uint64_t unk0b0; uint64_t unk0b8;
    uint64_t unk0c0; uint64_t unk0c8; uint64_t unk0d0; uint64_t unk0d8;
    uint64_t unk0e0; uint64_t unk0e8; uint64_t unk0f0; uint64_t unk0f8;
    uint64_t unk100; uint64_t unk108; uint64_t unk110; uint64_t unk118;
    uint64_t unk120; uint64_t unk128; uint64_t unk130; uint64_t unk138;
    uint64_t unk140; uint64_t unk148; uint64_t unk150; uint64_t unk158;
    uint64_t unk160; uint64_t unk168; uint64_t unk170; uint64_t unk178;
    uint64_t unk180; uint64_t unk188; uint64_t unk190; uint64_t unk198;
    uint64_t unk1a0; uint64_t unk1a8; uint64_t unk1b0; uint64_t unk1b8;
    uint64_t unk1c0; uint64_t unk1c8; uint64_t unk1d0; uint64_t unk1d8;
    uint64_t unk1e0; uint64_t unk1e8; uint64_t unk1f0; uint64_t unk1f8;
    uint64_t unk200; uint64_t unk208; uint64_t unk210; uint64_t unk218;
    uint64_t unk220; uint64_t unk228; uint64_t unk230; uint64_t unk238;
    uint64_t unk240; uint64_t unk248; uint64_t unk250; uint64_t unk258;
    uint64_t unk260; uint64_t unk268; uint64_t unk270; uint64_t unk278;
    uint64_t unk280; uint64_t unk288; uint64_t unk290; uint64_t unk298;
    uint64_t unk2a0; uint64_t unk2a8; uint64_t unk2b0; uint64_t unk2b8;
    uint64_t unk2c0; uint64_t unk2c8;
    MovieHolder* pHolder;
};

class Traits
{
public:
    uint64_t unk00; uint64_t unk08; uint64_t unk10; uint64_t unk18;
    uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38;
    uint64_t unk40; uint64_t unk48; uint64_t unk50; uint64_t unk58;
    uint64_t unk60; uint64_t unk68; uint64_t unk70; uint64_t unk78;
    VM* pVM;
};

class Class
{
public:
    uint64_t unk00; uint64_t unk08; uint64_t unk10; uint64_t unk18;
    uint64_t unk20;
    Traits* pTraits;
};

namespace Classes
{
namespace fl_system
{
class IME : public Class
{
public:
    void conversionModeSet(const Value& result, const ASString& value);
};

// src: PC_PDB_2019 0x1422aaab0
void IME::conversionModeSet(const Value& result, const ASString& value)
{
    (void)result;
    Ptr<IMEManagerBase> pIME(pTraits->pVM->pHolder->pMovie->stateBag.GetStateAddRef(27));
    unsigned int uiMode = 0;
    if (pIME)
    {
        if (value == "ALPHANUMERIC_FULL")
            uiMode = 0;
        if (value == "ALPHANUMERIC_HALF")
            uiMode = 1;
        if (value == "JAPANESE_HIRAGANA")
            uiMode = 4;
        if (value == "JAPANESE_KATAKANA_FULL")
            uiMode = 8;
        if (value == "JAPANESE_KATAKANA_HALF")
            uiMode = 22;
        pIME->SetConversionMode(uiMode);
    }
}
}
}
}
}
}
}   // namespace f4m_1422aaab0

// @f4 0x1422aace0
namespace f4m_1422aace0 {
namespace Scaleform {
class RefCountVImpl;
}
void FUN_14210ec90(Scaleform::RefCountVImpl* p) throw();    // RefCountVImpl::Release

namespace Scaleform { namespace GFx { namespace AS3 {

class Item {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual bool GetBool();   // slot 9
};

class ItemRef : public Item {};

class Provider {
public:
    virtual void p0();
    virtual void p1();
    virtual void p2();
    virtual Item* GetItem(unsigned int id);   // slot 3
};

struct Holder {
    char pad00[0x10];
    Provider provider;        // 0x10
};

struct Registry {
    char pad00[0x10];
    Holder* pHolder;          // 0x10
};

struct Owner {
    char pad00[0x2d0];
    Registry* pRegistry;      // 0x2d0
};

struct VM {
    char pad00[0x80];
    Owner* pOwner;            // 0x80
};

class Class {
public:
    char pad00[0x28];
    VM* pVM;                  // 0x28
};

struct Ptr {
    Item* p;
    Ptr(Item* i) : p(i) {}
    ~Ptr() { if (p) FUN_14210ec90((Scaleform::RefCountVImpl*)p); }
};

namespace Classes { namespace fl_system {

class IME : public Class {
public:
    void enabledGet(bool& result);
};

// src: PC_PDB_2019 0x1422aace0
void IME::enabledGet(bool& result)
{
    Ptr item(pVM->pOwner->pRegistry->pHolder->provider.GetItem(0x1b));
    if (item.p)
        result = item.p->GetBool();
}

}}
}}}
}   // namespace f4m_1422aace0

// @f4 0x1422aad40
namespace f4m_1422aad40 {
namespace Scaleform {

// The reference count of an object with a virtual destructor.
class RefCountImplCore {
public:
    virtual ~RefCountImplCore();

    int RefCount;
};

class RefCountVImpl : public RefCountImplCore {
public:
    void FUN_14210ec90();                       // RefCountVImpl::Release (no decorated name in the symbol map)
    void Release() { FUN_14210ec90(); }
};

// A strong reference that adopts the pointer it is given.
template <class C>
class Ptr {
public:
    explicit Ptr(C* p) : pObject(p) {}
    ~Ptr() { if (pObject) pObject->Release(); }

    C* GetPtr() const { return pObject; }
    C* operator->() const { return pObject; }

    C* pObject;
};

namespace GFx {

// A piece of state a movie hands out by type.
class State : public RefCountVImpl {
public:
    enum StateType { State_IMEManager = 0x1b };   // type name from Scaleform; enumerator named here, value from the call
};

// The input-method editor of a movie; EnableIME is its ninth virtual function.
class IMEManagerBase : public State {
public:
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void EnableIME(bool enable);
};

// Holds a movie's states; GetStateAddRef is its fourth virtual function.
class StateBag {
public:
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual State* GetStateAddRef(State::StateType state) const;
};

class Movie : public RefCountImplCore, public StateBag {
};

class MovieImpl : public Movie {
};

// The ActionScript side of a movie.
class MovieRoot {
public:
    MovieImpl* GetMovieImpl() const { return pMovieImpl; }

    char unk00[0x10];
    MovieImpl* pMovieImpl;   // 10
};

namespace AS3 {

class VM {
public:
    MovieRoot* GetMovieRoot() const { return pMovieRoot; }

    char unk000[0x2d0];
    MovieRoot* pMovieRoot;   // 2d0 (ASVM)
};

class Traits {
public:
    VM& GetVM() const { return *pVM; }

    char unk00[0x80];
    VM* pVM;   // 80
};

class Value;

class Object {
public:
    VM& GetVM() const { return pTraits->GetVM(); }

    char unk00[0x28];
    Traits* pTraits;   // 28
};

class Class : public Object {
public:
    char unk30[0x20];
};

namespace Classes {
namespace fl_system {

// flash.system.IME (layout from the pack: a Class of 0x50 bytes).  src: PC_PDB_2019
class IME : public Class {
public:
    void enabledSet(const Value& result, bool value);
};

// IME.enabled = value: switches the movie's input-method editor on or off, when the movie has one.
// src: PC_PDB_2019 0x1422aad40
void IME::enabledSet(const Value& result, bool value)
{
    MovieImpl* proot = GetVM().GetMovieRoot()->GetMovieImpl();
    Ptr<IMEManagerBase> pIMEManager(static_cast<IMEManagerBase*>(proot->GetStateAddRef(State::State_IMEManager)));
    if (pIMEManager.GetPtr())
        pIMEManager->EnableIME(value);
}

}
}
}
}
}
}   // namespace f4m_1422aad40

// @f4 0x1422aada0
namespace f4m_1422aada0 {
namespace Scaleform {

typedef unsigned __int64 UPInt;
struct ArrayDefaultPolicy { UPInt Capacity; };

class MemoryHeap
{
public:
    virtual void UnknownVirtual00();  // placeholder slots, not used here
    virtual void UnknownVirtual08();
    virtual void UnknownVirtual10();
    virtual void UnknownVirtual18();
    virtual void UnknownVirtual20();
    virtual void UnknownVirtual28();
    virtual void UnknownVirtual30();
    virtual void UnknownVirtual38();
    virtual void UnknownVirtual40();
    virtual void UnknownVirtual48();
    virtual void UnknownVirtual50();
    virtual void UnknownVirtual58();
    virtual void Free(void* p);
};

namespace Memory {
extern MemoryHeap* DAT_146577eb0;  // Scaleform::Memory::pGlobalHeap
}

class StringDataPtr
{
public:
    StringDataPtr(const char* pstr) : pStr(pstr), Size(pstr ? strlen(pstr) : 0) {}

    const char* pStr;
    UPInt       Size;
};

class String
{
public:
    struct DataDesc
    {
        void Release()
        {
            if (_InterlockedDecrement(&RefCount) == 0)
                Memory::DAT_146577eb0->Free(this);
        }
        UPInt GetSize() const { return Size & 0x7FFFFFFFFFFFFFFF; }

        UPInt         Size;      // the top bit is a flag
        volatile long RefCount;
        char          Data[1];   // the text follows the header in the same block
    };

    String();
    ~String() { GetData()->Release(); }

    DataDesc* GetData() const { return reinterpret_cast<DataDesc*>(HeapTypeBits & ~static_cast<UPInt>(3)); }
    const char* ToCStr() const { return GetData()->Data; }
    UPInt GetSize() const { return GetData()->GetSize(); }

private:
    UPInt HeapTypeBits;   // data pointer, heap type in the low two bits
};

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

namespace GFx {

struct ASStringNode
{
    void ReleaseNode();
    void AddRef() { ++RefCount; }
    void Release() { if (--RefCount == 0) ReleaseNode(); }

    const char*            pData;
    class ASStringManager* pManager;
    ASStringNode*          pLower;
    unsigned int           RefCount;
    unsigned int           HashFlags;
    unsigned int           Size;
};

class ASString;
class ASStringManager
{
public:
    ASStringNode* CreateStringNode(const char* pstr, UPInt length);
    ASString CreateString(const char* pstr, UPInt length);
};

class ASConstString
{
public:
    explicit ASConstString(ASStringNode* pnode) : pNode(pnode) { pNode->AddRef(); }
    ~ASConstString() { pNode->Release(); }

    const char* ToCStr() const { return pNode->pData; }
    unsigned int GetSize() const { return pNode->Size; }

    ASStringNode* pNode;
};

class ASString : public ASConstString
{
public:
    explicit ASString(ASStringNode* pnode) : ASConstString(pnode) {}

    void operator=(const ASString& src)
    {
        ASStringNode* pnode = src.pNode;
        pnode->AddRef();
        pNode->Release();
        pNode = pnode;
    }
};

inline ASString ASStringManager::CreateString(const char* pstr, UPInt length)
{
    return ASString(CreateStringNode(pstr, length));
}

namespace ASUtils { namespace AS3 {
void Escape(const char* psrc, UPInt length, String& result, bool encodeAll);
} }

namespace AS3 {

template<int Stat>
class RefCountBaseGC
{
public:
    virtual ~RefCountBaseGC();

    void Release() const
    {
        if (RefCount & 0x3fffff) {
            --RefCount;
            ReleaseInternal();
        }
    }

private:
    void ReleaseInternal() const;
    uintptr_t CollectorAndFlags; // Tagged collector pointer.
    RefCountBaseGC* Next;
    RefCountBaseGC* Prev;
    mutable unsigned RefCount; // Count and collector flags share this word.
};

typedef RefCountBaseGC<328> GASRefCountBase;

template<class T>
class SPtr
{
public:
    ~SPtr()
    {
        if (pObject) {
            uintptr_t bits = reinterpret_cast<uintptr_t>(pObject);
            if (bits & 1)
                pObject = reinterpret_cast<T*>(bits - 1);
            else
                pObject->Release();
        }
    }

    T& operator*() const { return *pObject; }
    T* GetPtr() const { return pObject; }

private:
    T* pObject;
};

class Value
{
public:
    enum KindType
    {
        kNamespace = 9
    };
    enum { kKindMask = 0x1f };

    ~Value()
    {
        if (IsRefCounted())
        {
            if (IsWeakRef())
                ReleaseWeakRef();
            else
                ReleaseInternal();
        }
    }

    KindType GetKind() const { return (KindType)(Flags & kKindMask); }
    bool IsRefCounted() const { return GetKind() > kNamespace; }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }

private:
    void ReleaseWeakRef();
    void ReleaseInternal();

    unsigned long Flags;
    union Extra { void* uiUnknown00; /* meaning unknown */ } Bonus;
    union VU {
        double VNumber;
        struct { void* First; void* Second; } ObjectPair;
    } value;
};

class VM;
class VMAbcFile;
class VMAppDomain : public GASRefCountBase {};
class StringManager;
class FlashUI;
class ASRefCountCollector;
class XMLSupport;

namespace Abc { enum MultinameKind { MN_QName = 0 }; }

class Multiname
{
public:
    Multiname(const VM& vm, const StringDataPtr& name);

private:
    Abc::MultinameKind    Kind;
    SPtr<GASRefCountBase> Obj;
    Value                 Name;
};

class Class;

class Slots
{
    unsigned __int64 uiUnknown00;   // meaning unknown
    unsigned __int64 uiUnknown08;   // meaning unknown
    unsigned __int64 uiUnknown10;   // meaning unknown
    unsigned __int64 uiUnknown18;   // meaning unknown
    unsigned __int64 uiUnknown20;   // meaning unknown
    unsigned __int64 uiUnknown28;   // meaning unknown
};

class Traits : public GASRefCountBase, public Slots
{
    unsigned __int64 FirstOwnSlotInd;
    unsigned __int64 FixedValueSlotNumber;
    unsigned int MemSize;
    __int64 Flags;
    int TraitsType;
    VM* pVM;
    SPtr<Class> pConstructor;
    SPtr<const Traits> pParent;
    unsigned __int64 uiUnknown98;   // pVTable (an AutoPtr), not used here
    unsigned __int64 uiUnknownA0;   // pVTable (an AutoPtr), not used here
    ArrayDH<Value, 2, ArrayDefaultPolicy> InitScope;
};

namespace InstanceTraits { class Traits; }

namespace ClassTraits {
class Traits : public AS3::Traits
{
public:
    bool IsValid() const { return ITraits.GetPtr() != NULL; }

private:
    SPtr<InstanceTraits::Traits> ITraits;
};
}

class Object : public GASRefCountBase
{
    SPtr<AS3::Traits> pTraits;
    void* DynAttrs;          // a HashLH: one pointer
    void* pUserDataHolder;
};

class Class : public Object
{
    unsigned __int64 uiUnknown40;   // meaning unknown
    unsigned __int64 uiUnknown48;   // meaning unknown
};

namespace Classes { namespace fl_system {
// Guessed name: the class object of flash.system.System (looked up as "flash.utils.System").
class System : public Class
{
public:
    bool useCodePage;   // guessed name: picks the code page escape
};
} }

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

// Guessed: the AS3 string manager holds the built-in string nodes, then the GFx string manager.
class StringManager
{
public:
    ASString CreateString(const char* pstr, UPInt length) const
    {
        return GetStringManager()->CreateString(pstr, length);
    }
    ASStringManager* GetStringManager() const { return pStringManager;
    }

    ASStringNode*    Builtins[65];
    ASStringManager* pStringManager;   // at 0x208
};

namespace Instances { namespace fl { class GlobalObject; } }

class VM
{
public:
    virtual ~VM();

    StringManager& GetStringManager() const { return StringManagerRef; }
    VMAppDomain& GetCurrentAppDomain() const { return *CurrentDomain; }
    const ClassTraits::Traits* Resolve2ClassTraits(const Multiname& mn, VMAppDomain& appDomain);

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
};

Class& FUN_1420a3bb0(const ClassTraits::Traits& ctr);
void FUN_1421ae1e0(const char* psrc, UPInt length, String& result);

// src: PC_PDB_2019 0x1422aada0
void escapeMultiByteInternal(VM& vm, ASString& result, const ASString& value)
{
    bool useCodePage = false;
    Multiname mn(vm, "flash.utils.System");
    const ClassTraits::Traits* ctr = vm.Resolve2ClassTraits(mn, vm.GetCurrentAppDomain());
    if (ctr && ctr->IsValid())
        useCodePage = static_cast<Classes::fl_system::System&>(FUN_1420a3bb0(*ctr)).useCodePage;

    String escapedStr;
    if (useCodePage)
        FUN_1421ae1e0(value.ToCStr(), value.GetSize(), escapedStr);
    else
        ASUtils::AS3::Escape(value.ToCStr(), value.GetSize(), escapedStr, false);

    result = vm.GetStringManager().CreateString(escapedStr.ToCStr(), escapedStr.GetSize());
}

} } }
}   // namespace f4m_1422aada0

// @f4 0x1422aaf60
namespace f4m_1422aaf60 {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

// src: PC_PDB_2019 0x1422aaf60 (function name, class names)
// src: PDB 1.10.155 (members, parameter and helper names, layouts, base classes, template arguments, virtual slots, enum values)
namespace Scaleform
{
    // src: PDB 1.10.155 (members, constructor)
    class StringDataPtr
    {
    public:
        StringDataPtr(const char* pstr) : pStr(pstr), Size(pstr ? strlen(pstr) : 0) {}

        const char* pStr;
        unsigned __int64 Size;
    };

    namespace GFx
    {
        // src: PDB 1.10.155 (member)
        struct ASStringNode
        {
            const char* pData;
        };

        struct ASStringNodeHolder
        {
            ASStringNode* pNode;
        };

        // src: PDB 1.10.155 (base, GetBuffer)
        class ASConstString : protected ASStringNodeHolder
        {
        public:
            const char* GetBuffer() const { return pNode->pData; }
        };

        class ASString : public ASConstString
        {
        };

        namespace AS3
        {
            class VM;
            class WeakProxy;
            class Object;
            class Class;
            class VMAppDomain;

            template <int Id> class RefCountBaseGC;

            // src: PDB 1.10.155 (slots, member, IsRefCntZero, Decrement, Release, ReleaseInternal)
            template <>
            class RefCountBaseGC<328>
            {
            public:
                virtual void unknown000();
                virtual ~RefCountBaseGC();
                virtual void unknown010();

                bool IsRefCntZero() const { return (RefCount & 0x3fffff) == 0; }
                unsigned int Decrement() const { return --RefCount; }

                void Release() const
                {
                    if (IsRefCntZero())
                    {
                        return;
                    }
                    Decrement();
                    ReleaseInternal();
                }

                uint8_t unknown008[0x18];
                mutable unsigned long RefCount;

            private:
                void ReleaseInternal() const;
            };

            class GASRefCountBase : public RefCountBaseGC<328>
            {
            };

            // src: PDB 1.10.155 (member, destructor, operators, Release)
            template <class T>
            class SPtr
            {
            public:
                ~SPtr() { Release(); }

                T* operator->() const { return pObject; }
                T& operator*() const { return *pObject; }

                // a pointer with its lowest bit set is not counted
                void Release()
                {
                    if (pObject)
                    {
                        if (reinterpret_cast<unsigned __int64>(pObject) & 1)
                        {
                            pObject = reinterpret_cast<T*>(reinterpret_cast<unsigned __int64>(pObject) - 1);
                        }
                        else
                        {
                            pObject->Release();
                        }
                    }
                }

                T* pObject;
            };

            // src: PDB 1.10.155 (members, KindType, unions, kind helpers, SetNull, Assign, assignment, release helpers)
            class Value
            {
            public:
                enum KindType
                {
                    kClassTraits = 9,
                    kObject = 12
                };

                union Extra
                {
                    WeakProxy* pWeakProxy;
                    uint8_t unknown000[0x8];
                };

                union V1U
                {
                    Object* VObj;
                    uint8_t unknown000[0x8];
                };

                struct VStruct
                {
                    V1U _1;
                    uint8_t unknown008[0x8];
                };

                union VU
                {
                    VU(Object* v) { VS._1.VObj = v; }

                    VStruct VS;
                    uint8_t unknown000[0x10];
                };

                ~Value() { Release(); }

                KindType GetKind() const { return KindType(Flags & 0x1f); }
                void SetKind(KindType v) { Flags = (Flags & ~0x1fu) | static_cast<unsigned long>(v); }
                bool IsWeakRef() const { return (Flags & 0x200) != 0; }
                bool IsRefCounted() const { return GetKind() > kClassTraits; }

                void SetNull()
                {
                    Release();
                    SetKind(kObject);
                    value = (Object*)0;
                }

                void Assign(Class* v);
                Value& operator=(Class* v)
                {
                    Assign(v);
                    return *this;
                }

                void Release()
                {
                    if (IsRefCounted())
                    {
                        if (IsWeakRef())
                        {
                            ReleaseWeakRef();
                        }
                        else
                        {
                            FUN_1420c6890();
                        }
                    }
                }

                void FUN_1420c6890();   // Value::ReleaseInternal (src: PDB 1.10.155)

                unsigned long Flags;
                Extra Bonus;
                VU value;

            private:
                void ReleaseWeakRef();
            };

            namespace Abc
            {
                // src: PDB 1.10.155 (enum value)
                enum MultinameKind
                {
                    MN_QName = 0
                };
            }

            // src: PDB 1.10.155 (members, constructor)
            class Multiname
            {
            public:
                Multiname(const VM& vm, const StringDataPtr& name);

                Abc::MultinameKind Kind;
                SPtr<GASRefCountBase> Obj;
                Value Name;
            };

            // src: PDB 1.10.155 (base, members, GetVM, GetConstructor)
            class Traits : public GASRefCountBase
            {
            public:
                VM& GetVM() const { return *pVM; }

                Class& FUN_1420a3b70();   // Traits::GetConstructor (src: PDB 1.10.155)

                uint8_t unknown028[0x58];
                VM* pVM;
            };

            namespace InstanceTraits
            {
                class Traits : public AS3::Traits
                {
                };
            }

            namespace ClassTraits
            {
                // src: PDB 1.10.155 (base, member, GetInstanceTraits)
                class Traits : public AS3::Traits
                {
                public:
                    InstanceTraits::Traits& GetInstanceTraits() const { return *ITraits; }

                    uint8_t unknown088[0x40];
                    SPtr<InstanceTraits::Traits> ITraits;
                };
            }

            // src: PDB 1.10.155 (GetClassTrait)
            class VMAppDomain
            {
            public:
                ClassTraits::Traits** GetClassTrait(const Multiname& mn);
            };

            // src: PDB 1.10.155 (base, member, GetTraits, GetVM)
            class Object : public GASRefCountBase
            {
            public:
                Traits& GetTraits() const { return *pTraits; }
                VM& GetVM() const { return GetTraits().GetVM(); }

                SPtr<Traits> pTraits;
            };

            namespace Instances
            {
                namespace fl
                {
                    class Object : public AS3::Object
                    {
                    };

                    // src: PDB 1.10.155 (base, member, getClass_1422aaf60)
                    class Domain : public Object
                    {
                    public:
                        void getClass_1422aaf60(Value& result, const ASString& name);

                        uint8_t unknown030[0x10];
                        SPtr<VMAppDomain> VMDomain;
                    };

                    void Domain::getClass_1422aaf60(Value& result, const ASString& name)
                    {
                        // the class registered under the name in this domain, or null
                        ClassTraits::Traits** traits = VMDomain->GetClassTrait(Multiname(GetVM(), name.GetBuffer()));
                        result.SetNull();
                        if (traits != 0)
                        {
                            result = &(*traits)->GetInstanceTraits().FUN_1420a3b70();
                        }
                    }
                }
            }
        }
    }
}
}   // namespace f4m_1422aaf60
