// src/f4staging/f4blk_141450000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include "Setting.h"
#include <functional>
#include <string.h>

// @f4 0x14145f480
namespace f4m_14145f480 {
extern __declspec(thread) int32_t DAT_146a8c9c0;

struct CombatGroup_14145f480;
struct Actor_14145f480;

struct BGSWorldLocation_14145f480 {
    uint8_t unk00[0x20];                           
};

struct VTable_14145f480 {
    uint8_t unk00[0x790];                          
    CombatGroup_14145f480* (*unk790)(void* actor); 
};

struct Actor_14145f480 {
    VTable_14145f480* vtable;                      
    uint8_t unk08[0x12];                           
    uint8_t formType;                              
    BGSWorldLocation_14145f480 FUN_14040bcb0();
    Actor_14145f480* AsActor() { return formType == 0x41 ? this : 0; }
};

struct Source_14145f480 {
    Actor_14145f480* second;                       
    Actor_14145f480* first;                        
    uint32_t unk10;                                
};

struct Script_14145f480 {
    uint8_t unk00[0x218];                          
    void* unk218;                                  
};

struct Context_14145f480 {
    Source_14145f480* source;                      
    Script_14145f480* script;                      
};

struct TypeInfo_14145f480 {
    union {
        uint32_t rawType;
        void* complexType;
    };
    TypeInfo_14145f480() {}
    explicit TypeInfo_14145f480(uint32_t aeType) { complexType = 0; rawType = aeType; }
};

struct Variable_14145f480 {
    TypeInfo_14145f480 type;                       
    uint64_t value;                                
};

struct VariableArray_14145f480 {
    uint64_t unk00;                                
    Variable_14145f480* data;                      
};

struct AllocationContextScope_14145f480 {
    int32_t previous;                              

    void Enter(int32_t context)
    {
        previous = DAT_146a8c9c0;
        DAT_146a8c9c0 = context;
    }
    void Leave() { DAT_146a8c9c0 = previous; }
};

bool FUN_141026ce0(CombatGroup_14145f480* group);
Actor_14145f480* FUN_141029f70(CombatGroup_14145f480* group, const BGSWorldLocation_14145f480& location, void* preferred, bool usePreferred);
void FUN_141460840(Variable_14145f480* variable, Actor_14145f480* actor, void* scriptData);
void FUN_1426f0960(Variable_14145f480* variable);
uint32_t FUN_1404de1a0(TypeInfo_14145f480* info);
void FUN_140551440(VariableArray_14145f480* array, uint32_t count);

static inline void AssignVariable_14145f480(Variable_14145f480* data, int index, Variable_14145f480& variable)
{
    TypeInfo_14145f480 type = variable.type;
    variable.type = data[index].type;
    data[index].type = type;
    uint64_t value = variable.value;
    variable.value = data[index].value;
    data[index].value = value;
    FUN_1426f0960(&variable);
}

bool FUN_14145f480(Context_14145f480* context, VariableArray_14145f480* args)
{
    AllocationContextScope_14145f480 scope;
    scope.Enter(0x12);

    FUN_140551440(args, 2);

    Variable_14145f480 variable;
    Source_14145f480* source = context->source;
    Actor_14145f480* target = source->first ? source->first->AsActor() : 0;

    if (target == 0)
    {
        if (source->unk10 != 0)
        {
            Actor_14145f480* second = source->second;
            Actor_14145f480* chosen = second->AsActor();
            if (chosen != 0)
            {
                VTable_14145f480* vtable = chosen->vtable;
                CombatGroup_14145f480* group = vtable->unk790(chosen);
                if (group != 0 && !FUN_141026ce0(group))
                    target = FUN_141029f70(group, chosen->FUN_14040bcb0(), 0, false);
            }
        }
    }

    FUN_141460840(&variable, target, context->script->unk218);
    AssignVariable_14145f480(args->data, 0, variable);

    uint32_t extra = context->source->unk10;
    variable.type = TypeInfo_14145f480(3);
    variable.value = 0;
    if (FUN_1404de1a0(&variable.type) == 3)
        variable.value = extra;
    AssignVariable_14145f480(args->data, 1, variable);

    scope.Leave();
    return true;
}
}   // namespace f4m_14145f480

// @f4 0x14145f660
namespace f4m_14145f660 {
extern "C" {
extern __declspec(thread) uint32_t DAT_146a8c9c0;
void __fastcall FUN_140551440(void* arr, uint32_t newSize);
void __fastcall FUN_1426f0960(void* var);
uint32_t __fastcall FUN_1404de1a0(const void* var);
void __fastcall FUN_141461100(void* var, const void* a1, const void* a2);
}

struct MemCtx_14145f660 {
    uint32_t saved;
    MemCtx_14145f660(uint32_t ctx) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = ctx; }
    ~MemCtx_14145f660() { DAT_146a8c9c0 = saved; }
};

struct TypeInfo_14145f660 {
    uint64_t raw;
    TypeInfo_14145f660() {}
    TypeInfo_14145f660(uint32_t ty) : raw(0) { *reinterpret_cast<uint32_t*>(&raw) = ty; }
};

struct Variable_14145f660 {
    TypeInfo_14145f660 type;
    uint64_t value;
    Variable_14145f660() {}
    Variable_14145f660(TypeInfo_14145f660 ty) : type(ty), value(0) {}
    ~Variable_14145f660() { FUN_1426f0960(this); }
    void Swap(Variable_14145f660& other) {
        TypeInfo_14145f660 ty = type;
        type = other.type;
        other.type = ty;
        uint64_t v = value;
        value = other.value;
        other.value = v;
    }
};

struct VarArray_14145f660 {
    uint64_t pad;
    Variable_14145f660* data;
};

struct Inner0_14145f660 {
    uint64_t f0;
    const void* f8;
    uint32_t f10;
};
struct Inner1_14145f660 {
    uint8_t pad[0x218];
    const void* vm;
};
struct Src_14145f660 {
    const Inner0_14145f660* p0;
    const Inner1_14145f660* p1;
};

// Packs native struct fields into a Papyrus variable array under script memory context.
// src: PC_PDB_2019 0x14145f660
bool PackStruct_14145f660(const Src_14145f660& src, VarArray_14145f660& outArr) {
    MemCtx_14145f660 ctx(0x12);
    FUN_140551440(&outArr, 2);
    {
        uint32_t v0 = src.p0->f10;
        Variable_14145f660 tmp(TypeInfo_14145f660(3));
        if (FUN_1404de1a0(&tmp) == 3) {
            tmp.value = v0;
        }
        tmp.Swap(outArr.data[0]);
    }
    {
        Variable_14145f660 tmp;
        FUN_141461100(&tmp, src.p0->f8, src.p1->vm);
        tmp.Swap(outArr.data[1]);
    }
    return true;
}
}   // namespace f4m_14145f660

// @f4 0x14145f7a0
namespace f4m_14145f7a0 {
extern "C" {
extern __declspec(thread) uint32_t DAT_146a8c9c0;
void __fastcall FUN_140551440(void* arr, uint32_t newSize);
void __fastcall FUN_1426f0960(void* var);
uint32_t __fastcall FUN_1404de1a0(const void* var);
void __fastcall FUN_141461100(void* var, const void* a1, const void* a2);
}

struct MemCtx_14145f7a0 {
    uint32_t saved;
    MemCtx_14145f7a0(uint32_t ctx) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = ctx; }
    ~MemCtx_14145f7a0() { DAT_146a8c9c0 = saved; }
};

struct TypeInfo_14145f7a0 {
    uint64_t raw;
    TypeInfo_14145f7a0() {}
    TypeInfo_14145f7a0(uint32_t ty) : raw(0) { *reinterpret_cast<uint32_t*>(&raw) = ty; }
};

struct Variable_14145f7a0 {
    TypeInfo_14145f7a0 type;
    uint64_t value;
    Variable_14145f7a0() {}
    Variable_14145f7a0(TypeInfo_14145f7a0 ty) : type(ty), value(0) {}
    ~Variable_14145f7a0() { FUN_1426f0960(this); }
    void Swap(Variable_14145f7a0& other) {
        TypeInfo_14145f7a0 ty = type;
        type = other.type;
        other.type = ty;
        uint64_t v = value;
        value = other.value;
        other.value = v;
    }
};

struct VarArray_14145f7a0 {
    uint64_t pad;
    Variable_14145f7a0* data;
};

struct Inner0_14145f7a0 {
    uint64_t f0;
    const void* f8;
    uint32_t f10;
};
struct Inner1_14145f7a0 {
    uint8_t pad[0x218];
    const void* vm;
};
struct Src_14145f7a0 {
    const Inner0_14145f7a0* p0;
    const Inner1_14145f7a0* p1;
};

// Packs native struct fields into a Papyrus variable array under script memory context.
// src: PC_PDB_2019 0x14145f7a0
bool PackStruct_14145f7a0(const Src_14145f7a0& src, VarArray_14145f7a0& outArr) {
    MemCtx_14145f7a0 ctx(0x12);
    FUN_140551440(&outArr, 2);
    {
        uint32_t v0 = src.p0->f10;
        Variable_14145f7a0 tmp(TypeInfo_14145f7a0(3));
        if (FUN_1404de1a0(&tmp) == 3) {
            tmp.value = v0;
        }
        tmp.Swap(outArr.data[0]);
    }
    {
        Variable_14145f7a0 tmp;
        FUN_141461100(&tmp, src.p0->f8, src.p1->vm);
        tmp.Swap(outArr.data[1]);
    }
    return true;
}
}   // namespace f4m_14145f7a0

// @f4 0x14145f8e0
namespace f4m_14145f8e0 {
extern __declspec(thread) int32_t DAT_146a8c9c0;

struct ThreadAllocContext {
    int32_t previous;
    void Enter(int32_t context) {
        previous = DAT_146a8c9c0;
        DAT_146a8c9c0 = context;
    }
    void Leave() {
        DAT_146a8c9c0 = previous;
    }
};

namespace BSScript {

class TypeInfo {
public:
    enum RawType {
        kType_None = 0,
        kType_Object = 1,
        kType_String = 2,
        kType_Int = 3,
        kType_Float = 4,
        kType_Bool = 5
    };

    union {
        uint64_t raw;
        RawType type;
    };

    TypeInfo() {}
    TypeInfo(RawType aType) : raw(0) { type = aType; }
    RawType GetRawType() const;
};

class Variable {
public:
    TypeInfo varType;
    uint64_t value;

    Variable() {}
    void SetUInt(uint32_t aVal) {
        TypeInfo t(TypeInfo::kType_Int);
        value = 0;
        varType = t;
        if (varType.GetRawType() == TypeInfo::kType_Int) {
            value = aVal;
        }
    }

    void Swap(Variable& arOther) {
        TypeInfo tmpType = varType;
        varType = arOther.varType;
        arOther.varType = tmpType;
        uint64_t tmpVal = value;
        value = arOther.value;
        arOther.value = tmpVal;
    }

    void Destroy() { Cleanup(); }

private:
    void Cleanup();
};

} // namespace BSScript

template <typename T, typename Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool SetSize(uint32_t auiNewSize);
    T& operator[](uint32_t auiIndex) {
        return static_cast<T*>(this->data)[auiIndex];
    }
};

struct EventData {
    uint64_t unk00;
    uint32_t field08;
    uint32_t field0c;
};

struct LambdaCapture {
    EventData* pEvent;
    bool FUN_14145f8e0(BSTArray<BSScript::Variable, BSScrapArrayAllocator>& arArgs) const;
};

bool LambdaCapture::FUN_14145f8e0(BSTArray<BSScript::Variable, BSScrapArrayAllocator>& arArgs) const {
    ThreadAllocContext allocContext;
    allocContext.Enter(0x12);

    arArgs.SetSize(2);

    {
        BSScript::Variable temp;
        temp.SetUInt(pEvent->field08);
        temp.Swap(arArgs[0]);
        temp.Destroy();
    }
    {
        BSScript::Variable temp;
        temp.SetUInt(pEvent->field0c);
        temp.Swap(arArgs[1]);
        temp.Destroy();
    }

    allocContext.Leave();
    return true;
}
}   // namespace f4m_14145f8e0

// @f4 0x14145fa30
namespace f4m_14145fa30 {
namespace BSScript
{
	class TypeInfo
	{
	public:
		enum RawType { kNone = 0, kBool = 5 };

		TypeInfo(RawType a_type) { data.complexType = 0; data.rawType = a_type; }
		RawType GetRawType() const throw();

		union Data
		{
			RawType rawType;
			uint64_t complexType;
		} data;
	};

	class Variable
	{
	public:
		Variable(const TypeInfo& a_type) : varType(a_type) { value.u = 0; }
		~Variable() { Cleanup(); }

		void SetBool(bool a_value)
		{
			if (varType.GetRawType() == TypeInfo::kBool)
				value.u = a_value;
		}

		Variable& operator=(Variable& a_rhs)
		{
			TypeInfo type = a_rhs.varType;
			a_rhs.varType = varType;
			varType = type;
			uint64_t v = a_rhs.value.u;
			a_rhs.value.u = value.u;
			value.u = v;
			return *this;
		}

		TypeInfo varType;
		union Value
		{
			bool b;
			uint64_t u;
		} value;

	private:
		void Cleanup() throw();
	};
}

class BSScrapArrayAllocator;

template <class T, class Allocator>
class BSTArray
{
public:
	bool SetSize(uint32_t a_size) throw();

	uint64_t unk00;
	T* data;
	uint32_t capacity;
	uint32_t size;
};

struct AllocContext
{
	AllocContext(uint32_t a_context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = a_context; }
	void Restore() { DAT_146a8c9c0 = saved; }
	uint32_t saved;
};

struct Source_14145fa30
{
	uint64_t unk00;
	uint8_t value;  // 08
};

struct Lambda_14145fa30
{
	Source_14145fa30& source;

	bool FUN_14145fa30(BSTArray<BSScript::Variable, BSScrapArrayAllocator>& a_args) const;
};

// src: PC_PDB_2019 0x14145fa30
bool Lambda_14145fa30::FUN_14145fa30(BSTArray<BSScript::Variable, BSScrapArrayAllocator>& a_args) const
{
	AllocContext context(0x12);
	a_args.SetSize(1);
	{
		uint8_t value = source.value;
		BSScript::Variable var((BSScript::TypeInfo(BSScript::TypeInfo::kBool)));
		var.SetBool(value != 0);
		a_args.data[0] = var;
	}
	context.Restore();
	return true;
}
}   // namespace f4m_14145fa30

// @f4 0x14145fb30
namespace f4m_14145fb30 {
extern "C" {
extern __declspec(thread) uint32_t DAT_146a8c9c0;
void __fastcall FUN_140551440(void* arr, uint32_t newSize);
void __fastcall FUN_1426f0960(void* var);
void __fastcall FUN_141461330(void* var, const void* a1, const void* a2);
uint32_t __fastcall FUN_1404de1a0(const void* var);
}

struct MemCtx_14145fb30 {
    uint32_t saved;
    MemCtx_14145fb30(uint32_t ctx) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = ctx; }
    ~MemCtx_14145fb30() { DAT_146a8c9c0 = saved; }
};

struct TypeInfo_14145fb30 {
    uint64_t raw;
    TypeInfo_14145fb30() {}
    TypeInfo_14145fb30(uint32_t ty) : raw(0) { *reinterpret_cast<uint32_t*>(&raw) = ty; }
};

struct Variable_14145fb30 {
    TypeInfo_14145fb30 type;
    uint64_t value;
    Variable_14145fb30() {}
    Variable_14145fb30(TypeInfo_14145fb30 ty) : type(ty), value(0) {}
    ~Variable_14145fb30() { FUN_1426f0960(this); }
    void Swap(Variable_14145fb30& other) {
        TypeInfo_14145fb30 ty = type;
        type = other.type;
        other.type = ty;
        uint64_t v = value;
        value = other.value;
        other.value = v;
    }
};

struct VarArray_14145fb30 {
    uint64_t pad;
    Variable_14145fb30* data;
};

struct Inner0_14145fb30 {
    uint64_t f0;
    const void* f8;
    bool f10;
};
struct Inner1_14145fb30 {
    uint8_t pad[0x218];
    const void* vm;
};
struct Src_14145fb30 {
    const Inner0_14145fb30* p0;
    const Inner1_14145fb30* p1;
};

// Packs native struct fields into a Papyrus variable array under script memory context.
// src: PC_PDB_2019 0x14145fb30
bool PackStruct_14145fb30(const Src_14145fb30& src, VarArray_14145fb30& outArr) {
    MemCtx_14145fb30 ctx(0x12);
    FUN_140551440(&outArr, 2);
    {
        Variable_14145fb30 tmp;
        FUN_141461330(&tmp, src.p0->f8, src.p1->vm);
        tmp.Swap(outArr.data[0]);
    }
    {
        bool b1 = src.p0->f10;
        Variable_14145fb30 tmp(TypeInfo_14145fb30(5));
        if (FUN_1404de1a0(&tmp) == 5) {
            tmp.value = b1 ? 1ull : 0ull;
        }
        tmp.Swap(outArr.data[1]);
    }
    return true;
}
}   // namespace f4m_14145fb30

// @f4 0x14145fc70
namespace f4m_14145fc70 {
struct Allocator
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void* unknown038(uint64_t size, void* value);
};

struct Target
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
    virtual void unknown108(void* value);
};

struct Inner
{
    uint8_t unknown000[0x208];
    Allocator* allocator;
    uint8_t unknown210[0x8];
    Target* target;
};

struct Object
{
    Inner* inner;
};

int FUN_14145fc70(Object* object, void* value)
{
    Allocator* allocator = object->inner->allocator;
    void* allocated = allocator->unknown038(0xa0, value);
    Target* target = object->inner->target;
    target->unknown108(allocated);
    return 1;
}
}   // namespace f4m_14145fc70

// @f4 0x14145fce0
namespace f4m_14145fce0 {
class BSFixedString;

template <class T>
class BSTThreadScrapSTLAllocator
{
public:
    typedef T value_type;
    typedef T* pointer;
    typedef const T* const_pointer;
    typedef T& reference;
    typedef const T& const_reference;
    typedef size_t size_type;
    typedef ptrdiff_t difference_type;
    template <class U> struct rebind { typedef BSTThreadScrapSTLAllocator<U> other; };

    BSTThreadScrapSTLAllocator() {}
    template <class U> BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator<U>&) {}
    ~BSTThreadScrapSTLAllocator() {}

    pointer allocate(size_type n);
    void deallocate(pointer p, size_type n);
    template <class U> void destroy(U* p) { p->~U(); }
    size_type max_size() const { return (size_t)-1 / sizeof(T); }
};

template <>
class BSTThreadScrapSTLAllocator<void>
{
public:
    typedef void value_type;
    typedef void* pointer;
    typedef const void* const_pointer;
    template <class U> struct rebind { typedef BSTThreadScrapSTLAllocator<U> other; };

    BSTThreadScrapSTLAllocator() {}
    template <class U> BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator<U>&) {}
};

template <class F>
class BSTThreadScrapFunction : public std::function<F>
{
public:
    BSTThreadScrapFunction() {}
    template <class Fx>
    BSTThreadScrapFunction(Fx f) : std::function<F>(f, BSTThreadScrapSTLAllocator<void>()) {}
};

template <class T>
class BSScrapArray;

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pObject(0) {}
    ~BSTSmartPointer()
    {
        T* p = pObject;
        if (p)
        {
            if (_InterlockedDecrement(&p->iRefCount) == 0)
                delete p;
        }
    }
    T* pObject;
};

namespace BSScript
{
    class Variable;
    class Object;
    class IVirtualMachine;
    class IStackCallbackFunctor
    {
    public:
        virtual ~IStackCallbackFunctor();
        void DecRef()
        {
            if (_InterlockedDecrement(&iRefCount) == 0)
                delete this;
        }
        volatile long iRefCount;
    };
    bool ZeroFunctionArguments(BSScrapArray<Variable>& arArgs);
}

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

extern const BSFixedString DAT_145adf308;    // sOnAliasInitEventC
extern const BSFixedString DAT_145adf310;    // sOnAliasResetEventC

class BGSBaseAlias;

class GameVM
{
public:
    void SendEventToObjectAndRelated(uint64_t aHandle, const BSFixedString& arEventName, const BSTThreadScrapFunction<bool(BSScrapArray<BSScript::Variable>&)>& arArgs,
                                     const BSTThreadScrapFunction<bool(const BSTSmartPointer<BSScript::Object>&)>& arFilter, const BSTSmartPointer<BSScript::IStackCallbackFunctor>& arCallback) const;
};

namespace BSScript
{
    class IObjectHandlePolicy
    {
    public:
        virtual ~IObjectHandlePolicy();
        virtual void Unk01();
        virtual void Unk02();
        virtual void Unk03();
        virtual void Unk04();
        virtual void Unk05();
        virtual uint64_t EmptyHandle() const;
        virtual uint64_t GetHandleForObject(uint32_t auiType, const void* apObject) const;
    };
}

namespace GameScript
{
    class BasicEventHandler;
}

// the alias lambda of BasicEventHandler: sends the alias init (and reset) events
struct AliasInitLambda
{
    BSContainer::ForEachResult FUN_14145fce0(BGSBaseAlias* apAlias) const throw();

    GameScript::BasicEventHandler* pThis;
    const bool& rbReset;
};

namespace GameScript
{
    class BasicEventHandler
    {
    public:
        void* pUnk000;    // +0x000
        void* pUnk008;    // +0x008
        void* pUnk010;    // +0x010
        void* pUnk018;    // +0x018
        void* pUnk020;    // +0x020
        void* pUnk028;    // +0x028
        void* pUnk030;    // +0x030
        void* pUnk038;    // +0x038
        void* pUnk040;    // +0x040
        void* pUnk048;    // +0x048
        void* pUnk050;    // +0x050
        void* pUnk058;    // +0x058
        void* pUnk060;    // +0x060
        void* pUnk068;    // +0x068
        void* pUnk070;    // +0x070
        void* pUnk078;    // +0x078
        void* pUnk080;    // +0x080
        void* pUnk088;    // +0x088
        void* pUnk090;    // +0x090
        void* pUnk098;    // +0x098
        void* pUnk0A0;    // +0x0a0
        void* pUnk0A8;    // +0x0a8
        void* pUnk0B0;    // +0x0b0
        void* pUnk0B8;    // +0x0b8
        void* pUnk0C0;    // +0x0c0
        void* pUnk0C8;    // +0x0c8
        void* pUnk0D0;    // +0x0d0
        void* pUnk0D8;    // +0x0d8
        void* pUnk0E0;    // +0x0e0
        void* pUnk0E8;    // +0x0e8
        void* pUnk0F0;    // +0x0f0
        void* pUnk0F8;    // +0x0f8
        void* pUnk100;    // +0x100
        void* pUnk108;    // +0x108
        void* pUnk110;    // +0x110
        void* pUnk118;    // +0x118
        void* pUnk120;    // +0x120
        void* pUnk128;    // +0x128
        void* pUnk130;    // +0x130
        void* pUnk138;    // +0x138
        void* pUnk140;    // +0x140
        void* pUnk148;    // +0x148
        void* pUnk150;    // +0x150
        void* pUnk158;    // +0x158
        void* pUnk160;    // +0x160
        void* pUnk168;    // +0x168
        void* pUnk170;    // +0x170
        void* pUnk178;    // +0x178
        void* pUnk180;    // +0x180
        void* pUnk188;    // +0x188
        void* pUnk190;    // +0x190
        void* pUnk198;    // +0x198
        void* pUnk1A0;    // +0x1a0
        void* pUnk1A8;    // +0x1a8
        void* pUnk1B0;    // +0x1b0
        void* pUnk1B8;    // +0x1b8
        void* pUnk1C0;    // +0x1c0
        void* pUnk1C8;    // +0x1c8
        void* pUnk1D0;    // +0x1d0
        void* pUnk1D8;    // +0x1d8
        void* pUnk1E0;    // +0x1e0
        void* pUnk1E8;    // +0x1e8
        void* pUnk1F0;    // +0x1f0
        const GameVM* pGameVM;                              // +0x1f8
        void* pUnk200;                                      // +0x200
        BSScript::IObjectHandlePolicy* pHandlePolicy;       // +0x208
    };
}

// src: PC_PDB_2019 0x14145fce0
BSContainer::ForEachResult AliasInitLambda::FUN_14145fce0(BGSBaseAlias* apAlias) const throw()
{
    uint64_t hAlias = pThis->pHandlePolicy->GetHandleForObject(0xa0, apAlias);
    {
        BSTThreadScrapFunction<bool(const BSTSmartPointer<BSScript::Object>&)> kNoFilter;
        BSTThreadScrapFunction<bool(BSScrapArray<BSScript::Variable>&)> kArgs(&BSScript::ZeroFunctionArguments);
        pThis->pGameVM->SendEventToObjectAndRelated(hAlias, DAT_145adf308, kArgs, kNoFilter, BSTSmartPointer<BSScript::IStackCallbackFunctor>());
    }
    if (rbReset)
    {
        BSTThreadScrapFunction<bool(const BSTSmartPointer<BSScript::Object>&)> kNoFilter;
        BSTThreadScrapFunction<bool(BSScrapArray<BSScript::Variable>&)> kArgs(&BSScript::ZeroFunctionArguments);
        pThis->pGameVM->SendEventToObjectAndRelated(hAlias, DAT_145adf310, kArgs, kNoFilter, BSTSmartPointer<BSScript::IStackCallbackFunctor>());
    }
    return BSContainer::kContinue;
}
}   // namespace f4m_14145fce0

// @f4 0x14145ffd0
namespace f4m_14145ffd0 {
union TypeInfo {
    unsigned long long encoding;
    unsigned kind;
    TypeInfo() {}
    explicit TypeInfo(unsigned raw) { encoding = 0; kind = raw; }
};
struct Variable { TypeInfo type; unsigned long long payload; };
struct Arguments { void* owner; Variable* values; };
struct Registry {
    void* GetVM() const {
        const char* base = reinterpret_cast<const char*>(this);
        return *reinterpret_cast<void* const*>(base + 0x218);
    }
};
struct EventData {
    void* sender;
    void* reference;
    void* source;
    void* target;
    float position[4];
    float normal[4];
    unsigned material;
    unsigned index;
    bool active;
};
struct Event { Registry* registry; EventData* data; };
extern __declspec(thread) int DAT_146a8c9c0;
extern void FUN_140551440(Arguments*, unsigned);
extern void FUN_141461100(Variable*, void*, void*);
extern unsigned FUN_1404de1a0(const TypeInfo*);
extern void FUN_1426f0960(Variable*);

struct AllocationContext {
    int previous;
    void Enter() { previous = DAT_146a8c9c0; DAT_146a8c9c0 = 18; }
    void Leave() { DAT_146a8c9c0 = previous; }
};

// Move the new value into the argument array and release the displaced value.
inline void Replace(Variable& dest, Variable& temporary) {
    TypeInfo incoming = temporary.type;
    temporary.type = dest.type;
    dest.type = incoming;
    unsigned long long payload = temporary.payload;
    temporary.payload = dest.payload;
    dest.payload = payload;
    FUN_1426f0960(&temporary);
}
inline void MakeFloat(Variable& v, float input) {
    v.type = TypeInfo(4);
    v.payload = 0;
    float number = input;
    if (FUN_1404de1a0(&v.type) == 4) {
        unsigned bits;
        memcpy(&bits, &number, sizeof(bits));
        v.payload = bits;
    }
}
inline void MakeUnsigned(Variable& v, unsigned number) {
    v.type = TypeInfo(3);
    v.payload = 0;
    if (FUN_1404de1a0(&v.type) == 3) v.payload = number;
}
inline void MakeBool(Variable& v, bool enabled) {
    v.type = TypeInfo(5);
    v.payload = 0;
    if (FUN_1404de1a0(&v.type) == 5) v.payload = enabled?1u:0u;
}

// Pack the event reference, position, normal and three scalar fields as script arguments.
bool FUN_14145ffd0(Event* event, Arguments* args) {
    AllocationContext context;
    context.Enter();
    FUN_140551440(args, 10);
    {
        Variable reference;
        FUN_141461100(&reference, event->data->reference, event->registry->GetVM());
        Replace(args->values[0], reference);
    }
    {
        Variable value;
        MakeFloat(value, event->data->position[0]);
        Replace(args->values[1], value);
    }
    {
        Variable value;
        MakeFloat(value, event->data->position[1]);
        Replace(args->values[2], value);
    }
    {
        Variable value;
        MakeFloat(value, event->data->position[2]);
        Replace(args->values[3], value);
    }
    {
        Variable value;
        MakeFloat(value, event->data->normal[0]);
        Replace(args->values[4], value);
    }
    {
        Variable value;
        MakeFloat(value, event->data->normal[1]);
        Replace(args->values[5], value);
    }
    {
        Variable value;
        MakeFloat(value, event->data->normal[2]);
        Replace(args->values[6], value);
    }
    {
        Variable value;
        MakeUnsigned(value, event->data->material);
        Replace(args->values[7], value);
    }
    {
        Variable value;
        MakeBool(value, event->data->active);
        Replace(args->values[8], value);
    }
    {
        Variable value;
        MakeUnsigned(value, event->data->index);
        Replace(args->values[9], value);
    }
    context.Leave();
    return true;
}
}   // namespace f4m_14145ffd0
