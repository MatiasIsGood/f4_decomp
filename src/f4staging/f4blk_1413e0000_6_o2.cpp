// src/f4staging/f4blk_1413e0000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <utility>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>

// @f4 0x1413e6040
namespace f4m_1413e6040 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_1413e6040(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1413e6040

// @f4 0x1413e60c0
namespace f4m_1413e60c0 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_1413e60c0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1413e60c0

// @f4 0x1413e6150
namespace f4m_1413e6150 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_1413e6150(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1413e6150

// @f4 0x1413e6170
namespace f4m_1413e6170 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* owner, void* entry);

bool FUN_1413e6170(void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1413e6170

// @f4 0x1413e61a0
namespace f4m_1413e61a0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1413e61a0(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1413e61a0

// @f4 0x1413e61f0
namespace f4m_1413e61f0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1413e61f0(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1413e61f0

// @f4 0x1413e6270
namespace f4m_1413e6270 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1413e6270(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1413e6270

// @f4 0x1413e62c0
namespace f4m_1413e62c0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1413e62c0(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1413e62c0

// @f4 0x1413e6340
namespace f4m_1413e6340 {
// GameScript::ConcreteDelayFunctorFactory<ScrollCastFunctor, 22>
struct ScrollCastFunctorFactory
{
    const void* vtable;
};

extern const void* const DAT_142da3158[];  // ConcreteDelayFunctorFactory<ScrollCastFunctor, 22> vftable

void FUN_1412d4920(uint32_t functorType, ScrollCastFunctorFactory* factory);  // DelayFunctorFactory registry: register type

// src: RTTI ConcreteDelayFunctorFactory<ScrollCastFunctor,22> (constructor: vtable store, then registers the factory)
ScrollCastFunctorFactory* ScrollCastFunctorFactory_Construct(ScrollCastFunctorFactory* factory)
{
    factory->vtable = DAT_142da3158;
    FUN_1412d4920(0x16, factory);
    return factory;
}
}   // namespace f4m_1413e6340

// @f4 0x1413e6500
namespace f4m_1413e6500 {
extern const void* const DAT_142da32e8; // ??_7?$NativeLatentFunction2@VScrollItem@@XPEAVTESObjectREFR@@PEAV2@@BSScript@@6B@

namespace BSScript {

// A script variable type; the raw value holds either a basic type id or a class pointer.
struct TypeInfo {
    TypeInfo() {}
    explicit TypeInfo(uint32_t type)
    {
        raw = 0;
        basicType = type;
    }
    TypeInfo& operator=(const TypeInfo& other)
    {
        raw = other.raw;
        return *this;
    }
    union {
        uint64_t raw;
        uint32_t basicType;
    };
};

// NativeLatentFunction2<ScrollItem, void, ...> (vtable ??_7?$NativeLatentFunction2@VScrollItem@@XPEAVTESObjectREFR@@PEAV2@@BSScript@@6B@): a latent native member function of ScrollItem.
class ScrollItemLatentNativeFunction2_1413e6500
{
public:
    typedef void* Callback;

    ScrollItemLatentNativeFunction2_1413e6500(const char* name, const char* className, Callback callback, TypeInfo extra);

    const void* vtable;
    char header[0x20];
    TypeInfo latentReturnType;
    char unk30[0x12];
    bool isLatent;
};
}

void FUN_1413e6370(BSScript::ScrollItemLatentNativeFunction2_1413e6500* function, const char* name, const char* className,
                   BSScript::ScrollItemLatentNativeFunction2_1413e6500::Callback callback, BSScript::TypeInfo extra);

namespace BSScript {

// src: RTTI (BSScript::NativeLatentFunction2<ScrollItem, void, ...> vtable); void is script type 0
ScrollItemLatentNativeFunction2_1413e6500::ScrollItemLatentNativeFunction2_1413e6500(const char* name, const char* className, Callback callback, TypeInfo extra)
{
    FUN_1413e6370(this, name, className, callback, extra);
    vtable = &DAT_142da32e8;
    extra = TypeInfo(0); // the forwarded argument is dead here and holds the latent return type
    latentReturnType = extra;
    isLatent = true;
}
}
}   // namespace f4m_1413e6500

// @f4 0x1413e65b0
namespace f4m_1413e65b0 {
// GameScript::ConcreteDelayFunctorFactory<ScrollCastFunctor, 22>
struct ScrollCastFunctorFactory
{
    const void* vtable;
};

extern const void* const DAT_142da3158[];  // ConcreteDelayFunctorFactory<ScrollCastFunctor, 22> vftable

void FUN_1412d4980(uint32_t functorType);       // DelayFunctorFactory registry: unregister type
void FUN_1412d48a0(ScrollCastFunctorFactory* factory);  // DelayFunctorFactory base destructor

// src: RTTI ConcreteDelayFunctorFactory<ScrollCastFunctor,22> (destructor: unregisters the type, then the base destructor)
void ScrollCastFunctorFactory_Destruct(ScrollCastFunctorFactory* factory)
{
    factory->vtable = DAT_142da3158;
    FUN_1412d4980(0x16);
    FUN_1412d48a0(factory);
}
}   // namespace f4m_1413e65b0

// @f4 0x1413e6600
namespace f4m_1413e6600 {
// A reference-counted object with a virtual destructor; the count lives at +0x8.  src: modding community (BSIntrusiveRefCounted)
struct RefObject {
    virtual ~RefObject();
    volatile long refCount;
};

// An object holding a counted pointer at +0x20.  src: reasoned name
struct Holder {
    char unknown000[0x20];
    RefObject* object;

    void FUN_1413e6600();
};

void FUN_1412d45e0(Holder* holder);

// Drops the held reference, then finishes the teardown.
void Holder::FUN_1413e6600()
{
    if (RefObject* held = object) {
        if (_InterlockedDecrement(&held->refCount) == 0)
            delete held;
    }
    FUN_1412d45e0(this);
}
}   // namespace f4m_1413e6600

// @f4 0x1413e6630
namespace f4m_1413e6630 {
// GameScript::ConcreteDelayFunctorFactory<ScrollCastFunctor, 22>
struct ScrollCastFunctorFactory
{
    const void* vtable;
};

extern const void* const DAT_142da3158[];  // ConcreteDelayFunctorFactory<ScrollCastFunctor, 22> vftable

extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void FUN_141b0f450(void* manager, int* initState);
void FUN_141b0f2e0(void* manager, void* memory, bool aligned);
void FUN_1412d4980(uint32_t functorType);       // DelayFunctorFactory registry: unregister type
void FUN_1412d48a0(ScrollCastFunctorFactory* factory);  // DelayFunctorFactory base destructor

// src: RTTI ConcreteDelayFunctorFactory<ScrollCastFunctor,22>, virtual slot 0 (scalar deleting destructor)
ScrollCastFunctorFactory* ScrollCastFunctorFactory_ScalarDeletingDestructor(ScrollCastFunctorFactory* factory, uint32_t flags)
{
    factory->vtable = DAT_142da3158;
    FUN_1412d4980(0x16);
    FUN_1412d48a0(factory);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, factory, false);
    }
    return factory;
}
}   // namespace f4m_1413e6630

// @f4 0x1413e66a0
namespace f4m_1413e66a0 {
struct MemoryManager;
struct ManagedObject;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_14270dc70(ManagedObject* object);
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* buffer, bool aligned);

struct ManagedObject
{
    ManagedObject* FUN_1413e66a0(uint32_t flags);
};

ManagedObject* ManagedObject::FUN_1413e66a0(uint32_t flags)
{
    FUN_14270dc70(this);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1413e66a0

// @f4 0x1413e6700
namespace f4m_1413e6700 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_14270dc70(void*, int);

void* FUN_1413e6700(void* apArg1, int apArg2)
{
    FUN_14270dc70(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1413e6700

// @f4 0x1413e6760
namespace f4m_1413e6760 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void FUN_1412d45e0(void* ptr);
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_1413e6760(void** self, uint32_t flags) {
    void** ref = static_cast<void**>(self[4]);
    if (ref != nullptr && _InterlockedDecrement(reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(ref) + 8)) == 0) {
        typedef void (*ReleaseFn)(void*, uint32_t);
        reinterpret_cast<ReleaseFn*>(ref[0])[0](ref, 1);
    }
    FUN_1412d45e0(self);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1413e6760

// @f4 0x1413e67f0
namespace f4m_1413e67f0 {
// src: RTTI
class Actor;

// The unit's script variable type; only passed on by address here.
struct Variable;

// Releases whatever the script variable holds and resets it to none.
void FUN_1426f0960(Variable* variable);

// The script virtual machine's interface as the native stubs see it; only passed on here.
struct IVirtualMachine_14139e0e0;

// The script variable as the unit's object lookup takes it; only passed on by reference here.
struct Variable_14139e0e0;

// The virtual machine as the stub handlers receive it; only passed on here.
struct VirtualMachine_1413e67f0;

// The native function's two arguments; only passed on here.
struct Param1_1413e67f0;
struct Param2_1413e67f0;

// A script variable's type word: a raw type code in the low half.
struct TypeInfo_1413e67f0
{
	TypeInfo_1413e67f0() {}
	explicit TypeInfo_1413e67f0(uint32_t aeType) : uData(0) { eRawType = aeType; }

	// Returns the raw type code.
	uint32_t FUN_1404de1a0() const;

	union
	{
		uint32_t eRawType;
		uint64_t uData;
	};
};

// A script variable: a type word and a value word. Releases its contents when it goes out of scope.
struct Variable_1413e67f0
{
	enum { kRawTypeBool = 5 };

	// Builds a boolean variable.
	explicit Variable_1413e67f0(int abValue)
	{
		uiValue = 0;
		kType = TypeInfo_1413e67f0(kRawTypeBool);
		SetBool(static_cast<uint8_t>(abValue));
	}

	~Variable_1413e67f0() { FUN_1426f0960(reinterpret_cast<Variable*>(this)); }

	// Stores a boolean when the variable has the boolean type.
	void SetBool(uint8_t abValue)
	{
		if (kType.FUN_1404de1a0() == kRawTypeBool)
			uiValue = abValue != 0;
	}

	// Takes over the other variable's contents by exchanging them with its own.
	Variable_1413e67f0& operator=(Variable_1413e67f0&& arOther)
	{
		std::swap(arOther.kType, kType);
		std::swap(arOther.uiValue, uiValue);
		return *this;
	}

	TypeInfo_1413e67f0 kType;  // 00
	uint64_t uiValue;          // 08
};

// Resolves the script variable holding the bound object to the native object, or null.
Actor* FUN_1413e6960(const Variable_14139e0e0& arVariable, IVirtualMachine_14139e0e0& arVM);

// The native call stub for a two-argument script function on an actor that returns a boolean.
// Resolves the bound object, calls the native stub on it with the two arguments and stores the boolean
// result in arRetValue. Returns false when the object cannot be resolved.
bool FUN_1413e67f0(Variable_14139e0e0& arSelf,
	bool (*apStub)(IVirtualMachine_14139e0e0*, unsigned int, Actor*, Param1_1413e67f0*, Param2_1413e67f0*),
	Param1_1413e67f0* p1, Param2_1413e67f0* p2,
	VirtualMachine_1413e67f0* apVM, unsigned int auiStackID, Variable_1413e67f0& arRetValue)
{
	Actor* pSelf = FUN_1413e6960(arSelf, *reinterpret_cast<IVirtualMachine_14139e0e0*>(apVM));
	bool bSuccess = false;
	if (pSelf) {
		bSuccess = true;
		Variable_1413e67f0 kResult(apStub(reinterpret_cast<IVirtualMachine_14139e0e0*>(apVM), auiStackID, pSelf, p1, p2));
		arRetValue = std::move(kResult);
	}
	return bSuccess;
}
}   // namespace f4m_1413e67f0

// @f4 0x1413e68c0
namespace f4m_1413e68c0 {
extern char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern const void* const DAT_142da3118[];

extern void FUN_141b0f450(char* buffer, uint32_t* initFence);
extern void* FUN_141b0efd0(char* buffer, size_t size, uint32_t alignment, bool aligned);

inline void* AllocateMemory(size_t size)
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    return FUN_141b0efd0(DAT_1438cc980, size, 0, false);
}

struct BSTSmartPointerIntrusiveRefCount
{
};

template <typename T, typename RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* pPtr;

    BSTSmartPointer(T* apObj)
        : pPtr(apObj)
    {
        if (pPtr != 0)
        {
            pPtr->IncRef();
        }
    }

    ~BSTSmartPointer()
    {
        if (pPtr != 0)
        {
            pPtr->DecRef();
        }
    }

    void Swap(BSTSmartPointer& other)
    {
        if (pPtr != other.pPtr)
        {
            T* pTemp = pPtr;
            pPtr = other.pPtr;
            other.pPtr = pTemp;
        }
    }

    BSTSmartPointer& operator=(T* apObj)
    {
        BSTSmartPointer tmp(apObj);
        Swap(tmp);
        return *this;
    }
};

namespace GameScript
{

struct FunctorMemberPtr
{
    void* pObject;

    FunctorMemberPtr()
        : pObject(0)
    {
    }
};

class DelayFunctor
{
public:
    const void* const* vtable;
    long iRefCount;
    uint32_t uiPad0C;
    uint64_t uiStackID;

    DelayFunctor()
        : iRefCount(0)
        , uiPad0C(0)
        , uiStackID(0)
    {
        vtable = DAT_142da3118;
    }

    void IncRef()
    {
        _InterlockedIncrement(&iRefCount);
    }

    void DecRef()
    {
        if (_InterlockedDecrement(&iRefCount) == 0)
        {
            typedef void (*DtorFn)(DelayFunctor*, uint32_t);
            reinterpret_cast<DtorFn>(vtable[0])(this, 1);
        }
    }
};

namespace
{

class ScrollCastFunctor : public DelayFunctor
{
public:
    FunctorMemberPtr pCaster;
    FunctorMemberPtr pTarget;

    ScrollCastFunctor()
        : DelayFunctor()
    {
    }

    static void* operator new(size_t size)
    {
        return AllocateMemory(size);
    }
};

}

class DelayFunctorFactory
{
public:
    virtual ~DelayFunctorFactory();
    virtual void Create(BSTSmartPointer<DelayFunctor, BSTSmartPointerIntrusiveRefCount>& apNewObj) const = 0;
};

template <typename TFunctor, int ID>
class ConcreteDelayFunctorFactory : public DelayFunctorFactory
{
public:
    virtual void Create(BSTSmartPointer<DelayFunctor, BSTSmartPointerIntrusiveRefCount>& apNewObj) const;
};

// src: PC_PDB_2019 0x1413e68c0
template <>
void ConcreteDelayFunctorFactory<ScrollCastFunctor, 22>::Create(
    BSTSmartPointer<DelayFunctor, BSTSmartPointerIntrusiveRefCount>& apNewObj) const
{
    apNewObj = new ScrollCastFunctor();
}

}
}   // namespace f4m_1413e68c0

// @f4 0x1413e6960
namespace f4m_1413e6960 {
struct ScriptObjectRef_1413e6960 {
    void* obj;
};

struct HandlePolicy_1413e6960 {
    virtual void Slot0();
    virtual bool IsHandleObjectAvailable(uint32_t typeId, uint64_t handle);
    virtual void Slot2();
    virtual bool HandleIsType(uint64_t handle);
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void* GetObjectForHandle(uint32_t typeId, uint64_t handle);
};

extern HandlePolicy_1413e6960* DAT_14671e578;
extern uint32_t FUN_1404de1a0(const void* var);
extern ScriptObjectRef_1413e6960* FUN_1426ef0f0(const void* var);
extern uint64_t FUN_1426ec110(void* obj);

static inline bool IsObjectType_1413e6960(const void* var) {
    return FUN_1404de1a0(var) == 1 ? true : false;
}

// src: reasoned name (unpack Papyrus object variable to form pointer for form type 0x1a)
void* UnpackScriptForm_1413e6960(const void* var) {
    void* result = 0;
    bool valid = IsObjectType_1413e6960(var);
    if (valid) {
        void* obj = FUN_1426ef0f0(var)->obj;
        if (obj) {
            valid = DAT_14671e578->IsHandleObjectAvailable(0x1au, FUN_1426ec110(obj));
        } else {
            valid = false;
        }
    }
    if (valid) {
        void* obj2 = FUN_1426ef0f0(var)->obj;
        if (obj2) {
            uint64_t handle = FUN_1426ec110(obj2);
            if (DAT_14671e578->HandleIsType(handle)) {
                result = DAT_14671e578->GetObjectForHandle(0x1au, handle);
            }
        }
    }
    return result;
}
}   // namespace f4m_1413e6960

// @f4 0x1413e6a20
namespace f4m_1413e6a20 {
namespace GameScript {
namespace {
class ScrollCastFunctor;
}

template <class Functor, uint32_t TypeID>
class ConcreteDelayFunctorFactory;

const uint32_t kScrollCastFunctorTypeID = 22;

// src: RTTI identifies the functor and its type ID in the factory specialization.
uint32_t GetFunctorTypeID(const ConcreteDelayFunctorFactory<ScrollCastFunctor, kScrollCastFunctorTypeID>*)
{
    return kScrollCastFunctorTypeID;
}
}
}   // namespace f4m_1413e6a20

// @f4 0x1413e6a30
namespace f4m_1413e6a30 {
namespace GameScript {
namespace {
class ScrollCastFunctor;
}

// src: RTTI identifies the functor and the matching ID in its factory specialization.
uint32_t GetFunctorTypeID(const ScrollCastFunctor*)
{
    return 22;
}
}
}   // namespace f4m_1413e6a30

// @f4 0x1413e6a40
namespace f4m_1413e6a40 {
class TESFile {
public:
    bool FUN_1413e6a40();

    void* vtable;

    uint8_t pad8[0x48];
    void* handle;
};

bool TESFile::FUN_1413e6a40()
{
    return handle != 0;
}
}   // namespace f4m_1413e6a40

// @f4 0x1413e6a50
namespace f4m_1413e6a50 {
// Always true (a trivial override).
bool FUN_1413e6a50()
{
    return true;
}
}   // namespace f4m_1413e6a50

// @f4 0x1413e6a60
namespace f4m_1413e6a60 {
class NiObject {
public:
    bool FUN_1413e6a60();

    void* vtable;
};

bool NiObject::FUN_1413e6a60()
{
    return vtable != 0;
}
}   // namespace f4m_1413e6a60

// @f4 0x1413e6a70
namespace f4m_1413e6a70 {
class ScrollItem;
class TESObjectREFR;

namespace BSScript {

class IVirtualMachine;
class Stack;

class Variable {
public:
    uint64_t type;
    union {
        int32_t i;
        uint32_t u;
        float f;
        bool b;
        void* p;
        uint64_t raw;
    } value;
};

class StackFrame {
public:
    Stack* parent;
    void* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    void* instructions;
    uint32_t instructionCount;
    uint32_t ip;
    uint64_t extra;
    uint32_t size;
};

} // namespace BSScript

extern "C" {
uint32_t FUN_142704000(BSScript::Stack* stack, const BSScript::StackFrame* frame);
BSScript::Variable* FUN_142704060(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t page);
TESObjectREFR* FUN_14139fdd0(const BSScript::Variable* var, BSScript::IVirtualMachine& vm);
bool FUN_1413e67f0(BSScript::Variable& baseValue, void* callback, TESObjectREFR* arg1, TESObjectREFR* arg2, BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);
}

namespace BSScript {

template <class Base, class R, class A1, class A2>
class NativeFunction2 {
public:
    virtual ~NativeFunction2() {}
    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

    uint64_t vtable_placeholder[9];
    void* callback;
};

} // namespace BSScript

// src: RTTI
bool BSScript::NativeFunction2<ScrollItem, bool, TESObjectREFR*, TESObjectREFR*>::MarshallAndDispatch(
    BSScript::Variable& baseValue,
    BSScript::IVirtualMachine& vm,
    uint32_t stackID,
    BSScript::Variable& result,
    const BSScript::StackFrame& frame) const
{
    uint32_t page = FUN_142704000(frame.parent, &frame);
    TESObjectREFR* arg1 = 0 < frame.size ? FUN_14139fdd0(FUN_142704060(frame.parent, &frame, 0, page), vm) : nullptr;
    TESObjectREFR* arg2 = 1 < frame.size ? FUN_14139fdd0(FUN_142704060(frame.parent, &frame, 1, page), vm) : nullptr;
    return FUN_1413e67f0(baseValue, callback, arg1, arg2, vm, stackID, result);
}
}   // namespace f4m_1413e6a70

// @f4 0x1413e6b50
namespace f4m_1413e6b50 {
extern "C" {
    int __fastcall FUN_1404de1a0(void* obj);
    void** __fastcall FUN_1426ef0f0(void* obj);
    void* __fastcall FUN_1426ec110(void* sub);
}

struct _1413e6b50_Mgr {
    virtual void v0();
    virtual bool __fastcall Check(uint32_t id, void* val);
};

extern "C" _1413e6b50_Mgr* DAT_14671e578;

// Checks whether the entry passes slot validation via the manager callback.
// src: reasoned name
bool __fastcall CheckSlot_1413e6b50(void* obj) {
    bool ok = (FUN_1404de1a0(obj) == 1);
    const bool& cond = ok;
    if (cond) {
        void* sub = *FUN_1426ef0f0(obj);
        if (sub && DAT_14671e578->Check(0x1a, FUN_1426ec110(sub))) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_1413e6b50

// @f4 0x1413e6bc0
namespace f4m_1413e6bc0 {
struct ScriptVirtualMachine;

extern void FUN_1413ee3f0(ScriptVirtualMachine** vm);
extern void FUN_1413a4f40(ScriptVirtualMachine** vm);
extern void FUN_1413a5600(ScriptVirtualMachine** vm);
extern void FUN_1413a5620(ScriptVirtualMachine** vm);
extern void FUN_141457200(ScriptVirtualMachine** vm);
extern void FUN_1413a6570(ScriptVirtualMachine** vm);
extern void FUN_1413a6a10(ScriptVirtualMachine** vm);
extern void FUN_1413a8240(ScriptVirtualMachine** vm);
extern void FUN_1413a8260(ScriptVirtualMachine** vm);
extern void FUN_1412c7840(ScriptVirtualMachine** vm);
extern void FUN_1412c7860(ScriptVirtualMachine** vm);
extern void FUN_1413a8280(ScriptVirtualMachine** vm);
extern void FUN_1412c7920(ScriptVirtualMachine** vm);
extern void FUN_1413a8560(ScriptVirtualMachine** vm);
extern void FUN_1413aaf00(ScriptVirtualMachine** vm);
extern void FUN_1413aeef0(ScriptVirtualMachine** vm);
extern void FUN_1413af640(ScriptVirtualMachine** vm);
extern void FUN_1413b1220(ScriptVirtualMachine** vm);
extern void FUN_1413b1750(ScriptVirtualMachine** vm);
extern void FUN_1413b1860(ScriptVirtualMachine** vm);
extern void FUN_1413b18b0(ScriptVirtualMachine** vm);
extern void FUN_1413b4c40(ScriptVirtualMachine** vm);
extern void FUN_1413b5a70(ScriptVirtualMachine** vm);
extern void FUN_1413b7300(ScriptVirtualMachine** vm);
extern void FUN_1413b7a50(ScriptVirtualMachine** vm);
extern void FUN_1412c8300(ScriptVirtualMachine** vm);
extern void FUN_1413b8490(ScriptVirtualMachine** vm);
extern void FUN_1413b8550(ScriptVirtualMachine** vm);
extern void FUN_1413b84b0(ScriptVirtualMachine** vm);
extern void FUN_1413b8f20(ScriptVirtualMachine** vm);
extern void FUN_1413b8f40(ScriptVirtualMachine** vm);
extern void FUN_1413bed90(ScriptVirtualMachine** vm);
extern void FUN_1413bf3f0(ScriptVirtualMachine** vm);
extern void FUN_1413ced10(ScriptVirtualMachine** vm);
extern void FUN_1413e7a70(ScriptVirtualMachine** vm);
extern void FUN_1413e5e80(ScriptVirtualMachine** vm);
extern void FUN_1413e8f40(ScriptVirtualMachine** vm);
extern void FUN_1413e8f60(ScriptVirtualMachine** vm);
extern void FUN_1413e8f80(ScriptVirtualMachine** vm);
extern void FUN_1413e9210(ScriptVirtualMachine** vm);
extern void FUN_1413ea790(ScriptVirtualMachine** vm);
extern void FUN_1413edca0(ScriptVirtualMachine** vm);
extern void FUN_1413f0220(ScriptVirtualMachine** vm);
extern void FUN_1413f0ae0(ScriptVirtualMachine** vm);
extern void FUN_1413f1300(ScriptVirtualMachine** vm);
extern void FUN_1413f13a0(ScriptVirtualMachine** vm);
extern void FUN_1413f21e0(ScriptVirtualMachine** vm);
extern void FUN_1413f2330(ScriptVirtualMachine** vm);
extern void FUN_1413f2d10(ScriptVirtualMachine** vm);
extern void FUN_1413f3760(ScriptVirtualMachine** vm);
extern void FUN_1413f41f0(ScriptVirtualMachine** vm);
extern void FUN_1413f7680(ScriptVirtualMachine** vm);
extern void FUN_1413f7b30(ScriptVirtualMachine** vm);
extern void FUN_1413f7b50(ScriptVirtualMachine** vm);
extern void FUN_1413f7d70(ScriptVirtualMachine** vm);
extern void FUN_1413fab50(ScriptVirtualMachine** vm);
extern void FUN_1413fab70(ScriptVirtualMachine** vm);
extern void FUN_1413fab90(ScriptVirtualMachine** vm);
extern void FUN_1413face0(ScriptVirtualMachine** vm);
extern void FUN_141410e20(ScriptVirtualMachine** vm);
extern void FUN_1414467d0(ScriptVirtualMachine** vm);
extern void FUN_141446a80(ScriptVirtualMachine** vm);
extern void FUN_141447d50(ScriptVirtualMachine** vm);
extern void FUN_141449960(ScriptVirtualMachine** vm);
extern void FUN_14144d270(ScriptVirtualMachine** vm);
extern void FUN_14144d3e0(ScriptVirtualMachine** vm);
extern void FUN_14144d960(ScriptVirtualMachine** vm);
extern void FUN_14144d400(ScriptVirtualMachine** vm);
extern void FUN_14144e9c0(ScriptVirtualMachine** vm);
extern void FUN_14144edc0(ScriptVirtualMachine** vm);
extern void FUN_1414517c0(ScriptVirtualMachine** vm);
extern void FUN_14138c940(ScriptVirtualMachine** vm);
extern void FUN_1413a5840(ScriptVirtualMachine** vm);
extern void FUN_1413b1d50(ScriptVirtualMachine** vm);
extern void FUN_1413b3190(ScriptVirtualMachine** vm);
extern void FUN_1413a97a0(ScriptVirtualMachine** vm);
extern void FUN_1413d35c0(ScriptVirtualMachine** vm);
extern void FUN_141384a10(ScriptVirtualMachine** vm);
extern void FUN_14144f9d0(ScriptVirtualMachine** vm);
extern void FUN_1413b1880(ScriptVirtualMachine** vm);
extern void FUN_1414517e0(ScriptVirtualMachine** vm);
extern void FUN_1413b11c0(ScriptVirtualMachine** vm);
extern void FUN_1413d0680(ScriptVirtualMachine** vm);
extern void FUN_1413a4e20(ScriptVirtualMachine** vm);
extern void FUN_14147f7c0(ScriptVirtualMachine** vm);
extern void FUN_1412c7820(ScriptVirtualMachine** vm);
extern void FUN_1413db070(ScriptVirtualMachine** vm);
extern void FUN_1413c22c0(ScriptVirtualMachine** vm);
extern void FUN_141452c30(ScriptVirtualMachine** vm);
extern void FUN_1413ba570(ScriptVirtualMachine** vm);
extern void FUN_1413d52a0(ScriptVirtualMachine** vm);
extern void FUN_1413ee410(ScriptVirtualMachine** vm);
extern void FUN_1413fad00(ScriptVirtualMachine** vm);
extern void FUN_1412c7940(ScriptVirtualMachine** vm);
extern void FUN_1413a8580(ScriptVirtualMachine** vm);
extern void FUN_1413aaf20(ScriptVirtualMachine** vm);
extern void FUN_1413af660(ScriptVirtualMachine** vm);
extern void FUN_1413b1240(ScriptVirtualMachine** vm);
extern void FUN_1413b4c60(ScriptVirtualMachine** vm);
extern void FUN_1413b5a90(ScriptVirtualMachine** vm);
extern void FUN_1413b7320(ScriptVirtualMachine** vm);
extern void FUN_1413b7a70(ScriptVirtualMachine** vm);
extern void FUN_1412c8320(ScriptVirtualMachine** vm);
extern void FUN_1413b8570(ScriptVirtualMachine** vm);
extern void FUN_1413bedb0(ScriptVirtualMachine** vm);
extern void FUN_1413e9230(ScriptVirtualMachine** vm);
extern void FUN_1413ea7b0(ScriptVirtualMachine** vm);
extern void FUN_1413f0240(ScriptVirtualMachine** vm);
extern void FUN_1413f0b00(ScriptVirtualMachine** vm);
extern void FUN_1413f13c0(ScriptVirtualMachine** vm);
extern void FUN_1413f2350(ScriptVirtualMachine** vm);
extern void FUN_1413f2d30(ScriptVirtualMachine** vm);
extern void FUN_1413f3780(ScriptVirtualMachine** vm);
extern void FUN_1413f4210(ScriptVirtualMachine** vm);
extern void FUN_1413f76a0(ScriptVirtualMachine** vm);
extern void FUN_1413f7d90(ScriptVirtualMachine** vm);
extern void FUN_141410e40(ScriptVirtualMachine** vm);
extern void FUN_141446aa0(ScriptVirtualMachine** vm);
extern void FUN_141447d70(ScriptVirtualMachine** vm);
extern void FUN_141449980(ScriptVirtualMachine** vm);
extern void FUN_14144d980(ScriptVirtualMachine** vm);
extern void FUN_14144e9e0(ScriptVirtualMachine** vm);
extern void FUN_14144ede0(ScriptVirtualMachine** vm);
extern void FUN_14138c960(ScriptVirtualMachine** vm);
extern void FUN_1413a5860(ScriptVirtualMachine** vm);
extern void FUN_1413b1d70(ScriptVirtualMachine** vm);
extern void FUN_1413b31b0(ScriptVirtualMachine** vm);
extern void FUN_1413a97c0(ScriptVirtualMachine** vm);
extern void FUN_1413d3670(ScriptVirtualMachine** vm);
extern void FUN_1413e7a90(ScriptVirtualMachine** vm);
extern void FUN_1413e5ea0(ScriptVirtualMachine** vm);
extern void FUN_141384a30(ScriptVirtualMachine** vm);
extern void FUN_14144f9f0(ScriptVirtualMachine** vm);
extern void FUN_1413b18a0(ScriptVirtualMachine** vm);
extern void FUN_1413ced30(ScriptVirtualMachine** vm);
extern void FUN_1413a4f60(ScriptVirtualMachine** vm);
extern void FUN_1413bf410(ScriptVirtualMachine** vm);
extern void FUN_1413a6a30(ScriptVirtualMachine** vm);
extern void FUN_1413d06a0(ScriptVirtualMachine** vm);
extern void FUN_1413a4e40(ScriptVirtualMachine** vm);

void FUN_1413e6bc0(ScriptVirtualMachine** vm) {
    FUN_1413ee3f0(vm);
    FUN_1413a4f40(vm);
    FUN_1413a5600(vm);
    FUN_1413a5620(vm);
    FUN_141457200(vm);
    FUN_1413a6570(vm);
    FUN_1413a6a10(vm);
    FUN_1413a8240(vm);
    FUN_1413a8260(vm);
    FUN_1412c7840(vm);
    FUN_1412c7860(vm);
    FUN_1413a8280(vm);
    FUN_1412c7920(vm);
    FUN_1413a8560(vm);
    FUN_1413aaf00(vm);
    FUN_1413aeef0(vm);
    FUN_1413af640(vm);
    FUN_1413b1220(vm);
    FUN_1413b1750(vm);
    FUN_1413b1860(vm);
    FUN_1413b18b0(vm);
    FUN_1413b4c40(vm);
    FUN_1413b5a70(vm);
    FUN_1413b7300(vm);
    FUN_1413b7a50(vm);
    FUN_1412c8300(vm);
    FUN_1413b8490(vm);
    FUN_1413b8550(vm);
    FUN_1413b84b0(vm);
    FUN_1413b8f20(vm);
    FUN_1413b8f40(vm);
    FUN_1413bed90(vm);
    FUN_1413bf3f0(vm);
    FUN_1413ced10(vm);
    FUN_1413e7a70(vm);
    FUN_1413e5e80(vm);
    FUN_1413e8f40(vm);
    FUN_1413e8f60(vm);
    FUN_1413e8f80(vm);
    FUN_1413e9210(vm);
    FUN_1413ea790(vm);
    FUN_1413edca0(vm);
    FUN_1413f0220(vm);
    FUN_1413f0ae0(vm);
    FUN_1413f1300(vm);
    FUN_1413f13a0(vm);
    FUN_1413f21e0(vm);
    FUN_1413f2330(vm);
    FUN_1413f2d10(vm);
    FUN_1413f3760(vm);
    FUN_1413f41f0(vm);
    FUN_1413f7680(vm);
    FUN_1413f7b30(vm);
    FUN_1413f7b50(vm);
    FUN_1413f7d70(vm);
    FUN_1413fab50(vm);
    FUN_1413fab70(vm);
    FUN_1413fab90(vm);
    FUN_1413face0(vm);
    FUN_141410e20(vm);
    FUN_1414467d0(vm);
    FUN_141446a80(vm);
    FUN_141447d50(vm);
    FUN_141449960(vm);
    FUN_14144d270(vm);
    FUN_14144d3e0(vm);
    FUN_14144d960(vm);
    FUN_14144d400(vm);
    FUN_14144e9c0(vm);
    FUN_14144edc0(vm);
    FUN_1414517c0(vm);
    FUN_14138c940(vm);
    FUN_1413a5840(vm);
    FUN_1413b1d50(vm);
    FUN_1413b3190(vm);
    FUN_1413a97a0(vm);
    FUN_1413d35c0(vm);
    FUN_141384a10(vm);
    FUN_14144f9d0(vm);
    FUN_1413b1880(vm);
    FUN_1414517e0(vm);
    FUN_1413b11c0(vm);
    FUN_1413d0680(vm);
    FUN_1413a4e20(vm);
    FUN_14147f7c0(vm);
    FUN_1412c7820(vm);
    FUN_1413db070(vm);
    FUN_1413c22c0(vm);
    FUN_141452c30(vm);
    FUN_1413ba570(vm);
    FUN_1413d52a0(vm);
    FUN_1413ee410(vm);
    FUN_1413fad00(vm);
    FUN_1412c7940(vm);
    FUN_1413a8580(vm);
    FUN_1413aaf20(vm);
    FUN_1413af660(vm);
    FUN_1413b1240(vm);
    FUN_1413b4c60(vm);
    FUN_1413b5a90(vm);
    FUN_1413b7320(vm);
    FUN_1413b7a70(vm);
    FUN_1412c8320(vm);
    FUN_1413b8570(vm);
    FUN_1413bedb0(vm);
    FUN_1413e9230(vm);
    FUN_1413ea7b0(vm);
    FUN_1413f0240(vm);
    FUN_1413f0b00(vm);
    FUN_1413f13c0(vm);
    FUN_1413f2350(vm);
    FUN_1413f2d30(vm);
    FUN_1413f3780(vm);
    FUN_1413f4210(vm);
    FUN_1413f76a0(vm);
    FUN_1413f7d90(vm);
    FUN_141410e40(vm);
    FUN_141446aa0(vm);
    FUN_141447d70(vm);
    FUN_141449980(vm);
    FUN_14144d980(vm);
    FUN_14144e9e0(vm);
    FUN_14144ede0(vm);
    FUN_14138c960(vm);
    FUN_1413a5860(vm);
    FUN_1413b1d70(vm);
    FUN_1413b31b0(vm);
    FUN_1413a97c0(vm);
    FUN_1413d3670(vm);
    FUN_1413e7a90(vm);
    FUN_1413e5ea0(vm);
    FUN_141384a30(vm);
    FUN_14144f9f0(vm);
    FUN_1413b18a0(vm);
    FUN_1413ced30(vm);
    FUN_1413a4f60(vm);
    FUN_1413bf410(vm);
    FUN_1413a6a30(vm);
    FUN_1413d06a0(vm);
    FUN_1413a4e40(vm);
}
}   // namespace f4m_1413e6bc0
