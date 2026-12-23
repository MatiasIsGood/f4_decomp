// src/f4staging/f4blk_1420a0000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stddef.h>

// @f4 0x1420a2040
namespace f4m_1420a2040 {
struct State_1420a2040
{
    uint8_t unk00[0x20];         
    uint8_t kind;                
};

struct Enclosing_1420a2040
{
    uint8_t unk00[0x38];         
};

struct Target_1420a2040
{
    virtual void unk00();
    virtual Enclosing_1420a2040* unk08();
};

struct Result_1420a2040
{
    uint32_t unk00[0x1b];        
    uint8_t unk6c;               
    uint8_t selector;            
};

struct Manager_1420a2040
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
    virtual void unk1d8();
    virtual void unk1e0();
    virtual void unk1e8();
    virtual void unk1f0();
    virtual void unk1f8();
    virtual void unk200();
    virtual void unk208();
    virtual void unk210();
    virtual void unk218();
    virtual Result_1420a2040* unk220();

    uint8_t unk08Data[0x18];     
    State_1420a2040* state;      
};

struct Outer_1420a2040
{
    uint8_t unk00[0x38];         
    Manager_1420a2040* manager;  
};

struct Context_1420a2040
{
    uint8_t unk00[0x18];         
    Outer_1420a2040* outer;      
};

Enclosing_1420a2040* FUN_1420a2040(Context_1420a2040* context)
{
    Outer_1420a2040* outer = context->outer;
    Manager_1420a2040* manager = outer->manager;
    State_1420a2040* state = manager->state;
    if (state->kind == 2)
    {
        Result_1420a2040* result = manager->unk220();
        uint32_t index = result->selector;
        Target_1420a2040* target = reinterpret_cast<Target_1420a2040*>(&result->unk00[index]);
        Enclosing_1420a2040* child = target->unk08();
        if (child)
            return reinterpret_cast<Enclosing_1420a2040*>(reinterpret_cast<char*>(child) - 0x38);
    }
    return 0;
}
}   // namespace f4m_1420a2040

// @f4 0x1420a2090
namespace f4m_1420a2090 {
struct Object;

struct Object
{
    int m0; // +0x0
};


Object* FUN_1420a2090(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    return apArg2;
}
}   // namespace f4m_1420a2090

// @f4 0x1420a20a0
namespace f4m_1420a20a0 {
struct Object;

struct Object
{
    uint8_t pad0[0xe0];
    int me0; // +0xe0
};


int FUN_1420a20a0(Object* apArg1)
{
    return apArg1->me0 & 0xfffffff0;
}
}   // namespace f4m_1420a20a0

// @f4 0x1420a20b0
namespace f4m_1420a20b0 {
struct Object;

struct Object
{
    uint8_t pad0[0xe0];
    int me0; // +0xe0
};


int FUN_1420a20b0(Object* apArg1)
{
    return apArg1->me0 & 0xf;
}
}   // namespace f4m_1420a20b0

// @f4 0x1420a20c0
namespace f4m_1420a20c0 {
namespace Scaleform
{
namespace GFx
{
namespace AS3
{

class SlotInfo
{
public:
    enum BindingType
    {
        BT_None,
        BT_ConstChar,
        BT_Value,
        BT_ValueRef,
        BT_DisplayObject,
        BT_Class,
        BT_Function,
        BT_Namespace,
        BT_ValueHolder,
        BT_ConstValue
    };

    BindingType GetBindingType() const;

private:
    long ReadOnly : 2;
    long DontEnum : 2;
    long DontDelete : 2;
    long Internal : 2;
    long CppBinding : 2;
    long BindType : 5;
    long ValueInd : 17;
    long Padding01;
};

// src: PC_PDB_2019 0x1420a20c0
SlotInfo::BindingType SlotInfo::GetBindingType() const
{
    return static_cast<BindingType>(BindType);
}

}
}
}
}   // namespace f4m_1420a20c0

// @f4 0x1420a20d0
namespace f4m_1420a20d0 {
// src: PC_PDB_2019 0x1420a20d0 (function name, class names)
// src: PDB 1.10.155 (class, member and enumerator names, layouts)
namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            // src: PDB 1.10.155 (enum type, enumerators up to QName; the game's order has no byte array or typed vectors)
            enum BuiltinTraitsType
            {
                Traits_Unknown,
                Traits_Boolean,
                Traits_SInt,
                Traits_UInt,
                Traits_Number,
                Traits_String,
                Traits_Namespace,
                Traits_Array,
                Traits_Date,
                Traits_Function,
                Traits_Dictionary,
                Traits_Vector_object,
                Traits_QName
            };

            // src: PDB 1.10.155 (class, enum type BindingType)
            class SlotInfo
            {
            public:
                enum BindingType
                {
                    BT_Unknown = 0,
                    BT_ValueArray,
                    BT_Value,
                    BT_ObjectAS,
                    BT_ObjectCpp,
                    BT_Boolean,
                    BT_Int,
                    BT_UInt,
                    BT_Number,
                    BT_String,
                    BT_ConstChar,
                    BT_Code,
                    BT_Get,
                    BT_Set,
                    BT_GetSet
                };
            };

            namespace Abc
            {
                // src: PDB 1.10.155 (class, members Ind, NameIndex and Kind, IsAnyType)
                class Multiname
                {
                public:
                    enum MultinameKind
                    {
                        MN_QName = 0
                    };

                    MultinameKind GetKind() const { return Kind; }

                    // a qualified name with neither a name nor a namespace
                    bool IsAnyType() const
                    {
                        return GetKind() == MN_QName && NameIndex == 0 && Ind == 0;
                    }

                private:
                    int Ind;
                    int unknown004;
                    int NameIndex;
                    MultinameKind Kind;
                };
            }

            class VMFile
            {
            };

            // src: PDB 1.10.155 (class, base)
            class VMAbcFile : public VMFile
            {
            };

            class VM;

            // src: PDB 1.10.155 (class, members TraitsType and VMRef, GetTraitsType, GetVM, GetBindingType)
            class Traits
            {
            public:
                BuiltinTraitsType GetTraitsType() const { return TraitsType; }
                VM& GetVM() const { return VMRef; }

            protected:
                SlotInfo::BindingType GetBindingType(VMAbcFile& file, const Abc::Multiname& mn) const;

            private:
                unsigned char unknown000[0x78];
                BuiltinTraitsType TraitsType;
                VM& VMRef;
            };

            namespace ClassTraits
            {
                // src: PDB 1.10.155 (class, base)
                class Traits : public AS3::Traits
                {
                };

                namespace fl
                {
                    // src: PDB 1.10.155 (class, base)
                    class Object : public Traits
                    {
                    };
                }
            }

            template <class T>
            class SPtr
            {
            public:
                T* pObject;
            };

            // src: PDB 1.10.155 (class, members TraitsObject, Resolve2ClassTraits, GetClassTraitsObject, IsObject)
            class VM
            {
            public:
                const ClassTraits::Traits* Resolve2ClassTraits(VMFile& file, const Abc::Multiname& mn);

                ClassTraits::fl::Object& GetClassTraitsObject() const { return *TraitsObject.pObject; }
                bool IsObject(const ClassTraits::Traits& c) const { return &c == &GetClassTraitsObject(); }

            private:
                unsigned char unknown000[0x1d8];
                SPtr<ClassTraits::fl::Object> TraitsObject;
            };

            // The slot binding of a declared type: the any type and anything unresolved are plain values, the
            // primitives have their own bindings, and the Object class is a value as well
            // src: PC_PDB_2019 0x1420a20d0 (function name)
            // written after the Scaleform GFx 4.3 source
            SlotInfo::BindingType Traits::GetBindingType(VMAbcFile& file, const Abc::Multiname& mn) const
            {
                VM& machine = GetVM();
                SlotInfo::BindingType binding;

                if (mn.IsAnyType())
                {
                    binding = SlotInfo::BT_Value;
                }
                else
                {
                    const ClassTraits::Traits* resolved = machine.Resolve2ClassTraits(file, mn);

                    if (resolved)
                    {
                        const BuiltinTraitsType type = resolved->GetTraitsType();

                        switch (type)
                        {
                        case Traits_Boolean:
                            binding = SlotInfo::BT_Boolean;
                            break;
                        case Traits_SInt:
                            binding = SlotInfo::BT_Int;
                            break;
                        case Traits_UInt:
                            binding = SlotInfo::BT_UInt;
                            break;
                        case Traits_Number:
                            binding = SlotInfo::BT_Number;
                            break;
                        case Traits_String:
                            binding = SlotInfo::BT_String;
                            break;
                        case Traits_Function:
                            // a function can be a method closure
                            binding = SlotInfo::BT_Value;
                            break;
                        default:
                            if (machine.IsObject(*resolved))
                                binding = SlotInfo::BT_Value;
                            else
                                binding = SlotInfo::BT_ObjectAS;
                        }
                    }
                    else
                        binding = SlotInfo::BT_Value;
                }

                return binding;
            }
        }
    }
}
}   // namespace f4m_1420a20d0

// @f4 0x1420a2430
namespace f4m_1420a2430 {
struct Object;

struct Object
{
    uint8_t pad0[0xd8];
    unsigned char md8; // +0xd8
};

void FUN_142205a10(void*, void*);

void* FUN_1420a2430(Object* apArg1, void* apArg2)
{
    FUN_142205a10(&apArg1->md8, apArg2);
    return apArg2;
}
}   // namespace f4m_1420a2430

// @f4 0x1420a2450
namespace f4m_1420a2450 {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};


Object* FUN_1420a2450(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    apArg2->m8 = 0;
    return apArg2;
}
}   // namespace f4m_1420a2450

// @f4 0x1420a2690
namespace f4m_1420a2690 {
namespace Scaleform {

class StringDataPtr {
public:
    const char* pString;
    unsigned __int64 Length;
    StringDataPtr(const char* p, unsigned __int64 l) { Length = l; pString = p; }
    ~StringDataPtr() throw() {}
};

namespace GFx { namespace AS3 {

class CheckResult {
public:
    bool ok;
    CheckResult(bool v = false) : ok(v) {}
    operator bool() const { return ok; }
};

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
                Flags &= 0xfffffde0;
                Bonus = z;
                value.Ptr = reinterpret_cast<void*>(z);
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
    char pad1[0x18];
    unsigned int Size;
};

} } }

namespace Scaleform { namespace GFx { namespace Value {

class ObjectInterface {
public:
    void* pBase;
    Scaleform::GFx::AS3::MovieRoot* pMovieRoot;
    unsigned int GetByteArraySize(void* pdata) const throw();
};

// src: PC_PDB_2019 0x1420a2690
unsigned int ObjectInterface::GetByteArraySize(void* pdata) const throw()
{
    Scaleform::GFx::AS3::MovieRoot* root = pMovieRoot;
    Scaleform::GFx::AS3::VM* vm = root->pVMContainer->pVM;
    Scaleform::GFx::AS3::Multiname mn(*vm, Scaleform::StringDataPtr("flash.utils.ByteArray", 0x15));
    const Scaleform::GFx::AS3::ClassTraits::Traits* traits =
        vm->Resolve2ClassTraits(mn, *vm->pAppDomain);

    unsigned int size;
    if (!traits) goto zero_result;
    {
        Scaleform::GFx::AS3::ObjectData* data =
            reinterpret_cast<Scaleform::GFx::AS3::ObjectData*>(pdata);
        Scaleform::GFx::AS3::Object* object = data->pObject;
        if (!object->pTraits) object->EnsureTraits();
        Scaleform::GFx::AS3::ClassTraits::Traits* typeTraits = object->pTraits->pTraits;
        if (!typeTraits->IsOfType(*traits)) goto zero_result;
        size = data->Size;
        goto result_done;
    }
zero_result:
    size = 0;
result_done:
    mn.Name.Release();
    return size;
}

} } }
}   // namespace f4m_1420a2690

// @f4 0x1420a27e0
namespace f4m_1420a27e0 {
struct LazyObject_1420a27e0 {
    uint64_t unk00;
    uint64_t unk08;
    void* cached;      
    uint64_t unk18;
    uint64_t unk20;
    void* owner;       
};

void** FUN_1420a9d40(void* owner, LazyObject_1420a27e0* self);

void* FUN_1420a27e0(LazyObject_1420a27e0* object)
{
    if (object->cached == 0) {
        void** result = FUN_1420a9d40(object->owner, object);
        object->cached = *result;
    }
    return object->cached;
}
}   // namespace f4m_1420a27e0

// @f4 0x1420a2930
namespace f4m_1420a2930 {
struct Object_1420a2930 {
    uint8_t unk00[0x10];     
    uint8_t unk10[0x210];    
    void* current;           
    uint8_t unk228[0x2d58];  
    uint32_t flags;          
};

struct Result_1420a2930 {
    void* value;   
};

Result_1420a2930* FUN_142129fc0(void* source, void** out);
void FUN_14210ebf0(void* item);
void FUN_14210ec90(void* item);

void* FUN_1420a2930(Object_1420a2930* object)
{
    if (!((uint8_t)(object->flags >> 1) & 1))
    {
        void* local;
        Result_1420a2930* result = FUN_142129fc0(object->unk10, &local);

        if (result->value)
            FUN_14210ebf0(result->value);

        if (object->current)
            FUN_14210ec90(object->current);

        void* pending = local;
        object->current = result->value;
        if (pending)
            FUN_14210ec90(pending);
    }
    return object->current;
}
}   // namespace f4m_1420a2930

// @f4 0x1420a2cd0
namespace f4m_1420a2cd0 {
namespace Scaleform {
template <class T> class AutoPtr {
public:
    T* GetPtr() const { return pObject; }
    T* pObject;
    bool Owner;
};
template <class T> class WeakPtr { public: void* pProxy; };
struct ArrayDefaultPolicy {};
template <class T, int SID, class P> class ArrayLH { public: T* Data; size_t Size; size_t Policy; };
template <class T> struct IdentityHash { size_t operator()(const T& v) const { return static_cast<size_t>(v); } };
namespace GFx {
class DisplayObject;
struct EventId { enum IdCode { Event_Invalid = 0 }; };
namespace AS3 {
typedef ArrayLH<WeakPtr<DisplayObject>, 2, ArrayDefaultPolicy> ChainArray;
struct ChainNode {
    int First;
    AutoPtr<ChainArray> Second;
};
struct ChainEntry {
    bool IsEmpty() const { return NextInChain == -2; }
    size_t GetCachedHash(size_t mask) const { return IdentityHash<int>()(Value.First) & mask; }
    intptr_t NextInChain;
    ChainNode Value;
};
class ChainHash {
public:
    struct TableType { size_t EntryCount; size_t SizeMask; };
    const ChainEntry& E(size_t index) const { return reinterpret_cast<const ChainEntry*>(pTable + 1)[index]; }
    intptr_t findIndexCore(const int& key, size_t hashValue) const {
        size_t index = hashValue;
        const ChainEntry* e = &E(index);
        if (e->IsEmpty() || (e->GetCachedHash(pTable->SizeMask) != index))
            return -1;
        while (1) {
            if (e->GetCachedHash(pTable->SizeMask) == hashValue && e->Value.First == key)
                return index;
            index = e->NextInChain;
            if (index == static_cast<size_t>(-1))
                break;
            e = &E(index);
        }
        return -1;
    }
    intptr_t findIndex(const int& key) const {
        if (!pTable)
            return -1;
        size_t hashValue = IdentityHash<int>()(key) & pTable->SizeMask;
        return findIndexCore(key, hashValue);
    }
    const ChainNode* GetNode(const int& key) const {
        intptr_t index = findIndex(key);
        if (index >= 0)
            return &E(index).Value;
        return 0;
    }
    const AutoPtr<ChainArray>* Get(const int& key) const {
        const ChainNode* p = GetNode(key);
        if (p)
            return &p->Second;
        return 0;
    }
    TableType* pTable;
};
class EventChains {
public:
    const ChainArray* GetChain(EventId::IdCode evtId) const;
    ChainHash Chains;
};
}}}

using namespace Scaleform;
using namespace Scaleform::GFx;

// src: PC_PDB_2019 0x1420a2cd0
const AS3::ChainArray* AS3::EventChains::GetChain(EventId::IdCode evtId) const {
    const AutoPtr<ChainArray>* ppchain = Chains.Get(evtId);
    if (!ppchain)
        return 0;
    return ppchain->GetPtr();
}
}   // namespace f4m_1420a2cd0

// @f4 0x1420a2d90
namespace f4m_1420a2d90 {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int FUN_1420a2d90();
};

int BGSActionData::FUN_1420a2d90() {
    return 0;
}
}   // namespace f4m_1420a2d90

// @f4 0x1420a2da0
namespace f4m_1420a2da0 {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int FUN_1420a2da0();
};

int BGSActionData::FUN_1420a2da0() {
    return 0;
}
}   // namespace f4m_1420a2da0

// @f4 0x1420a2db0
namespace f4m_1420a2db0 {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int FUN_1420a2db0();
};

int BGSActionData::FUN_1420a2db0() {
    return 0;
}
}   // namespace f4m_1420a2db0

// @f4 0x1420a2dc0
namespace f4m_1420a2dc0 {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int FUN_1420a2dc0();
};

int BGSActionData::FUN_1420a2dc0() {
    return 0;
}
}   // namespace f4m_1420a2dc0

// @f4 0x1420a2dd0
namespace f4m_1420a2dd0 {
struct Object;

struct Object
{
    uint8_t pad0[0xc8];
    void* mc8; // +0xc8
};


void* FUN_1420a2dd0(Object* apArg1)
{
    return apArg1->mc8;
}
}   // namespace f4m_1420a2dd0

// @f4 0x1420a2de0
namespace f4m_1420a2de0 {
// src: PC_PDB_2019 0x1420a2de0
//
// Scaleform::GFx::DisplayObject::GetCharacterHandle: the character handle the
// object already has, or a freshly created one when it has none yet.

namespace Scaleform
{
	namespace GFx
	{
		class CharacterHandle;

		class DisplayObject
		{
		public:
			CharacterHandle* GetCharacterHandle() const;

		protected:
			CharacterHandle* CreateCharacterHandle() const;

			unsigned char    m_reserved[0x70];   // the part of the object modelled elsewhere
			CharacterHandle* pCharacterHandle;   // +0x70
		};
	}
}

Scaleform::GFx::CharacterHandle* Scaleform::GFx::DisplayObject::GetCharacterHandle() const
{
	if (pCharacterHandle)
		return pCharacterHandle;
	return CreateCharacterHandle();
}
}   // namespace f4m_1420a2de0

// @f4 0x1420a2df0
namespace f4m_1420a2df0 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace Scaleform {
namespace GFx {

class Button
{
public:
    struct StateCharacters
    {
        uint8_t unknown000[0x20];
    };

    enum ButtonState
    {
    };

    uint8_t unknown000[0xe0];
    StateCharacters States[4];
};

}
}

Scaleform::GFx::Button::StateCharacters& FUN_1420a2df0(Scaleform::GFx::Button* const button, Scaleform::GFx::Button::ButtonState buttonState)
{
    return button->States[buttonState];
}
}   // namespace f4m_1420a2df0

// @f4 0x1420a2e00
namespace f4m_1420a2e00 {
struct Object;

struct Object
{
    uint8_t pad0[0xd8];
    unsigned char md8; // +0xd8
};

void FUN_142205f40(void*, void*, unsigned char);

void FUN_1420a2e00(Object* apArg1, void* apArg2)
{
    FUN_142205f40(&apArg1->md8, apArg2, 1);
}
}   // namespace f4m_1420a2e00

// @f4 0x1420a2e10
namespace f4m_1420a2e10 {
typedef void (*Callback1V)(uint64_t);

int64_t FUN_1420a2e10(int64_t argument1)
{
  int64_t *value1;

  value1 = *(int64_t **)(argument1 + 0x28);
  if (value1[0x11] == 0) {
    ((Callback1V)(*(uint64_t *)(*value1 + 0x50)))((uint64_t)(value1));
  }
  return value1[0x11];
}
}   // namespace f4m_1420a2e10

// @f4 0x1420a2e40
namespace f4m_1420a2e40 {
typedef void (*Callback1V)(uint64_t);

int64_t FUN_1420a2e40(int64_t argument1)
{
  int64_t *value1;

  value1 = *(int64_t **)(argument1 + 0x28);
  if (value1[0x11] == 0) {
    ((Callback1V)(*(uint64_t *)(*value1 + 0x50)))((uint64_t)(value1));
  }
  return value1[0x11];
}
}   // namespace f4m_1420a2e40

// @f4 0x1420a2e70
namespace f4m_1420a2e70 {
struct CacheOwner_1420a2e70 {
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
    char unk08pad[0x88 - 0x08];
    void* cachedValue;
};

void* FUN_1420a2e70(CacheOwner_1420a2e70* owner)
{
    if (owner->cachedValue == 0)
        owner->unk50();
    return owner->cachedValue;
}
}   // namespace f4m_1420a2e70

// @f4 0x1420a2eb0
namespace f4m_1420a2eb0 {
struct CacheOwner_1420a2eb0 {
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
    virtual void buildCache();
    char unk08pad[0x88 - 0x08];
    void* cachedValue;
};

void* FUN_1420a2eb0(CacheOwner_1420a2eb0* owner)
{
    if (owner->cachedValue == 0)
        owner->buildCache();
    return owner->cachedValue;
}
}   // namespace f4m_1420a2eb0

// @f4 0x1420a2ef0
namespace f4m_1420a2ef0 {
extern "C" int strncmp(const char *, const char *, size_t);
extern void FUN_1420c6890(void *);
extern void FUN_1420c6790(void *);
namespace Scaleform {
struct MemoryHeap {
  struct Ops {
    void *unused[12];
    void (*Free)(MemoryHeap *, void *);
  } *ops;
};
class StringDataPtr {
public:
  const char *pStr;
  size_t Size;
  StringDataPtr(const char *p, size_t n) : pStr(p), Size(n) {}
  StringDataPtr TrimLeft(size_t n) const {
    size_t cut = Size < n ? Size : n;
    return StringDataPtr(pStr + cut, Size - cut);
  }
  StringDataPtr TrimRight(size_t n) const {
    return StringDataPtr(pStr, Size - (Size < n ? Size : n));
  }
  void RemoveSuffix(size_t n) {
    if (Size < n)
      n = Size;
    Size -= n;
  }
  bool operator==(const StringDataPtr &rhs) const {
    return rhs.Size == Size &&
           (rhs.pStr == pStr ||
            (pStr && rhs.pStr && !strncmp(pStr, rhs.pStr, Size)));
  }
  __int64 FindLastChar(char, size_t) const;
};
} // namespace Scaleform
extern Scaleform::MemoryHeap *DAT_146577eb0;
namespace Scaleform {
namespace GFx {
namespace AS3 {
class Class;
class VMAppDomain;
struct GCObject {
  struct Ops {
    void *prior[10];
    void (*Initialize)(GCObject *);
  } *ops;
  char gcState[0x18];
  unsigned RefCount;
  void AddRef() { RefCount = (RefCount + 1) & 0x8fbfffff; }
  void Release() {
    if (RefCount & 0x3fffff) {
      --RefCount;
      FUN_1420c6790(this);
    }
  }
};
class Value {
public:
  unsigned Flags;
  struct WeakProxy {
    unsigned refCount;
  };
  WeakProxy *pWeakProxy;
  GCObject *object;
  void *second;
  Value(GCObject *p) : Flags(13), pWeakProxy(0), object(p) { p->AddRef(); }
  void Release() {
    if (static_cast<int>(Flags & 31) <= 9)
      return;
    if (static_cast<unsigned char>(Flags >> 9) & 1) {
      WeakProxy *proxy = pWeakProxy;
      if (!--proxy->refCount)
        DAT_146577eb0->ops->Free(DAT_146577eb0, proxy);
      pWeakProxy = 0;
      object = 0;
      second = 0;
      Flags &= ~0x21fu;
    } else
      FUN_1420c6890(this);
  }
};
class VM;
class Multiname {
public:
  int Kind;
  GCObject *ns;
  Value Name;
  Multiname(VM const &, StringDataPtr const &);
};
struct Traits : GCObject {
  char traitsData[0x88 - sizeof(GCObject)];
  Class *pClass;
  char classState[0xc8 - 0x90];
  Traits *instanceTraits;
};
class Class : public GCObject {};
class VectorClass {
public:
  struct Ops {
    void *prior[22];
    Class *(*Apply)(VectorClass *, unsigned, Value *);
  } *ops;
};
class VM {
public:
  char vmState[0xa8];
  bool Exception;
  Class *GetClass(StringDataPtr const &, VMAppDomain &);
};
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
extern Scaleform::GFx::AS3::Traits *FUN_1420cc820(void *, void *, void *);
extern Scaleform::GFx::AS3::VectorClass *FUN_1420a38e0(void *);
extern unsigned DAT_146577d80;
extern Scaleform::StringDataPtr DAT_146577d70;
namespace Scaleform {
namespace GFx {
namespace AS3 {
Class *VM::GetClass(StringDataPtr const &name, VMAppDomain &domain) {
  Class *result = 0;
  if (name.Size) {
    if (!(DAT_146577d80 & 1)) {
      DAT_146577d80 |= 1;
      DAT_146577d70 = StringDataPtr("Vector.<", 8);
    }
    const StringDataPtr &prefix = DAT_146577d70;
    if (name.Size > prefix.Size &&
        name.TrimRight(name.Size - prefix.Size) == prefix) {
      __int64 close = name.FindLastChar('>', ~size_t(0));
      if (close > 0) {
        StringDataPtr elementName = name.TrimLeft(prefix.Size);
        elementName.RemoveSuffix(name.Size - close);
        Class *element = GetClass(elementName, domain);
        if (element) {
          Value argument(element);
          VectorClass *vec = FUN_1420a38e0(this);
          result = vec->ops->Apply(vec, 1, &argument);
          argument.Release();
        }
      }
    } else {
      Multiname mn(*this, name);
      Traits *traits = FUN_1420cc820(this, &mn, &domain);
      if (traits) {
        traits->ops->Initialize(traits);
        if (!Exception) {
          Traits *instance = traits->instanceTraits;
          if (!instance->pClass)
            instance->ops->Initialize(instance);
          result = instance->pClass;
        }
      }
      mn.Name.Release();
      if (mn.ns && !(reinterpret_cast<size_t>(mn.ns) & 1))
        mn.ns->Release();
    }
  }
  return result;
}
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1420a2ef0
