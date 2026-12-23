// src/f4staging/f4blk_1413b0000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "Setting.h"
#include <intrin.h>
#include <new>

// @f4 0x1413b7320
namespace f4m_1413b7320 {
extern char DAT_1438cc980[];            // the memory manager's storage
extern unsigned int DAT_1438cce00;      // its init fence

// src: PC_PDB_2019 (MemoryManager::Allocate, MemoryManager::UpdateInitState)
class MemoryManager
{
public:
    void* Allocate(size_t auiSize, unsigned int auiAlignment, bool abAligned) throw();

    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apInitFence);
};

struct BSIntrusiveRefCounted {
    volatile long uiRefCount;
};

struct BSTSmartPointerIntrusiveRefCount {
    template <class T>
    static void Release(T* p)
    {
        if (p && _InterlockedDecrement(&p->uiRefCount) == 0) {
            delete p;
        }
    }
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : p(0) {}
    ~BSTSmartPointer() { RefManager::Release(p); }

    T* get() const { return p; }
    T* operator->() const { return p; }
    T* p;
};

template <class T1, class T2>
struct BSTTuple {
    T1 first;
    T2 second;
};

struct BSAutoMemContext {
    uint32_t prev;
    explicit BSAutoMemContext(uint32_t ctx)
    {
        prev = DAT_146a8c9c0;
        DAT_146a8c9c0 = ctx;
    }
    ~BSAutoMemContext()
    {
        DAT_146a8c9c0 = prev;
    }
};

class BGSShaderParticleGeometryData;

namespace BSScript {

class ObjectTypeInfo : public BSIntrusiveRefCounted {
public:
    virtual ~ObjectTypeInfo();
};

class TypeInfo {
public:
    enum RawType {
        kNone = 0,
        kObject = 1,
        kString = 2,
        kInt = 3,
        kFloat = 4,
        kBool = 5
    };

    union Data {
        ObjectTypeInfo* pComplexType;
        RawType eRawType;
    } uData;

    TypeInfo() { uData.pComplexType = 0; }
    explicit TypeInfo(RawType t)
    {
        uData.pComplexType = 0;
        uData.eRawType = t;
    }
};

namespace Internal {
struct VDescTable {
    BSTTuple<BSFixedString, TypeInfo>* pEntries;
    uint16_t usParamCount;
    uint16_t usTotalEntries;
};
}

class IFunction : public BSIntrusiveRefCounted {
public:
    virtual ~IFunction();

    static void* operator new(size_t auiSize) throw() { return MemoryManager::GetSingleton().Allocate(auiSize, 0, false); }
    static void operator delete(void* apMemory);
};

class IVirtualMachine : public BSIntrusiveRefCounted {
public:
    virtual ~IVirtualMachine();
    virtual void VSlot01();
    virtual void VSlot02();
    virtual void VSlot03();
    virtual void VSlot04();
    virtual void VSlot05();
    virtual void VSlot06();
    virtual void VSlot07();
    virtual void VSlot08();
    virtual void VSlot09();
    virtual void VSlot0A();
    virtual void VSlot0B();
    virtual void VSlot0C();
    virtual void VSlot0D();
    virtual void VSlot0E();
    virtual void VSlot0F();
    virtual void VSlot10();
    virtual void VSlot11();
    virtual void VSlot12();
    virtual void VSlot13();
    virtual void VSlot14();
    virtual void VSlot15();
    virtual void VSlot16();
    virtual void VSlot17();
    virtual void VSlot18();
    virtual void VSlot19();
    virtual void VSlot1A();
    virtual void BindNativeMethod(IFunction* apFunction) = 0;
};

namespace NF_util {
class NativeFunctionBase : public IFunction {
protected:
    NativeFunctionBase(const char* asName, const char* asObjName, bool abIsStatic, uint32_t auiNumParams);
public:
    virtual ~NativeFunctionBase();

    BSFixedString sName;
    BSFixedString sObjName;
    BSFixedString sStateName;
    TypeInfo kRetType;
    Internal::VDescTable kDescTable;
    bool bStatic;
    bool bCallableFromTasklet;
    bool bLatent;
    uint32_t uiUserFlags;
    BSFixedString sDocString;
};
}


template <class T>
struct GetRawType;

template <> struct GetRawType<void> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kNone); } };
template <> struct GetRawType<float> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kFloat); } };

struct StaticFunctionTag {};

template <class BaseT>
struct StubBaseTrait {
    enum { isStatic = false };
    typedef BaseT* PtrType;
};

template <>
struct StubBaseTrait<StaticFunctionTag> {
    enum { isStatic = true };
    typedef void* PtrType;
};

template <class BaseT, class RetT, class Arg0>
class NativeFunction1 : public NF_util::NativeFunctionBase {
public:
    typedef RetT (*StubType)(IVirtualMachine*, uint32_t, typename StubBaseTrait<BaseT>::PtrType, Arg0);

    NativeFunction1(
        const char* asName,
        const char* asObjName,
        StubType apStub,
        const BSTSmartPointer<IVirtualMachine>& apVM)
        : NF_util::NativeFunctionBase(asName, asObjName, StubBaseTrait<BaseT>::isStatic, 1)
        , pStub(apStub)
    {
        BSAutoMemContext kMemCtx(0x12);
        Internal::VDescTable* pTable = &kDescTable;
        kRetType = GetRawType<RetT>::Get(apVM);
        pTable->pEntries[0].second = GetRawType<Arg0>::Get(apVM);
    }

    virtual ~NativeFunction1();

protected:
    StubType pStub;
};

} // namespace BSScript

void FUN_1413b72c0(BSScript::IVirtualMachine* apVM, uint32_t auiStackID, BGSShaderParticleGeometryData*, float);   // ShaderParticleGeometry.Apply
void FUN_1413b72e0(BSScript::IVirtualMachine* apVM, uint32_t auiStackID, BGSShaderParticleGeometryData*, float);   // ShaderParticleGeometry.Remove

namespace GameScript {

// src: PC_PDB_2019 0x1413b7320
void BindBGSShaderParticleGeometryDataToScript(const BSTSmartPointer<BSScript::IVirtualMachine>& apVM)
{
    BSAutoMemContext kMemCtx(0x17);
    apVM->BindNativeMethod(new BSScript::NativeFunction1<BGSShaderParticleGeometryData, void, float>(
        "Apply", "ShaderParticleGeometry", FUN_1413b72c0, apVM));
    apVM->BindNativeMethod(new BSScript::NativeFunction1<BGSShaderParticleGeometryData, void, float>(
        "Remove", "ShaderParticleGeometry", FUN_1413b72e0, apVM));
}

} // namespace GameScript
}   // namespace f4m_1413b7320

// @f4 0x1413b7a70
namespace f4m_1413b7a70 {
struct ObjectPool;
void FUN_141b0f450(ObjectPool*,int32_t*);
void* FUN_141b0efd0(ObjectPool*, uint64_t, uint32_t, bool);
extern ObjectPool DAT_1438cc980;
extern int32_t DAT_1438cce00;

// The thread's current memory context.
extern __declspec(thread) int32_t DAT_146a8c9c0;

class BGSSoundCategory;

void FUN_1413b78d0(BGSSoundCategory*);
void FUN_1413b7910(BGSSoundCategory*);
void FUN_1413b7950(BGSSoundCategory*);
void FUN_1413b7990(BGSSoundCategory*);
void FUN_1413b79d0(BGSSoundCategory*, float);
void FUN_1413b7a10(BGSSoundCategory*, float);

// Allocates from the default heap, initializing the memory manager first if needed.
inline void* Allocate_1413b7a70(size_t size)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
}

// Switches the thread's memory context and remembers the previous one.
struct ContextSwitch_1413b7a70 {
    explicit ContextSwitch_1413b7a70(int32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    void Restore() { DAT_146a8c9c0 = saved; }
    int32_t saved;
};

// A script type: the raw type id in the low half.
struct ScriptType_1413b7a70 {
    union Data {
        uint64_t raw;
        uint32_t type;
    };
    Data data;
    ScriptType_1413b7a70(uint32_t t)
    {
        data.raw = 0;
        data.type = t;
    }
    ScriptType_1413b7a70& operator=(const ScriptType_1413b7a70& other)
    {
        data = other.data;
        return *this;
    }
};

struct ScriptParam_1413b7a70 {
    void* name;
    ScriptType_1413b7a70 type;
};

namespace BSScript {
    class IFunction;

    class IVirtualMachine {
    public:
        virtual void Unk00();
        virtual void Unk01();
        virtual void Unk02();
        virtual void Unk03();
        virtual void Unk04();
        virtual void Unk05();
        virtual void Unk06();
        virtual void Unk07();
        virtual void Unk08();
        virtual void Unk09();
        virtual void Unk0A();
        virtual void Unk0B();
        virtual void Unk0C();
        virtual void Unk0D();
        virtual void Unk0E();
        virtual void Unk0F();
        virtual void Unk10();
        virtual void Unk11();
        virtual void Unk12();
        virtual void Unk13();
        virtual void Unk14();
        virtual void Unk15();
        virtual void Unk16();
        virtual void Unk17();
        virtual void Unk18();
        virtual void Unk19();
        virtual void Unk1A();
        virtual void BindNativeMethod(IFunction* func);
    };

    namespace NF_util {
        class NativeFunctionBase {
        public:
            virtual ~NativeFunctionBase();

        protected:
            NativeFunctionBase(const char* name, const char* objectName, bool isStatic, unsigned int numParams) throw();

        public:
            uint8_t pad08[0x20];
            ScriptType_1413b7a70 returnType;
            ScriptParam_1413b7a70* params;
            uint8_t pad38[0x18];
        };
    }

    template <class T, class R>
    class NativeFunction0 : public NF_util::NativeFunctionBase {
    public:
        typedef R (*Callback)(T*);

        NativeFunction0(const char* name, const char* objectName, Callback callback)
            : NF_util::NativeFunctionBase(name, objectName, false, 0)
            , func(callback)
        {
            ContextSwitch_1413b7a70 scope(0x12);
            returnType = ScriptType_1413b7a70(0);
            scope.Restore();
        }

        Callback func;
    };

    template <class T, class R, class A1>
    class NativeFunction1 : public NF_util::NativeFunctionBase {
    public:
        typedef R (*Callback)(T*, A1);

        NativeFunction1(const char* name, const char* objectName, Callback callback)
            : NF_util::NativeFunctionBase(name, objectName, false, 1)
            , func(callback)
        {
            ContextSwitch_1413b7a70 scope(0x12);
            returnType = ScriptType_1413b7a70(0);
            params[0].type = ScriptType_1413b7a70(4);
            scope.Restore();
        }

        Callback func;
    };
}

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefCount>
class BSTSmartPointer {
public:
    T* operator->() const { return pPtr; }
    T* pPtr;
};

namespace GameScript {
    void BindBGSSoundCategoryToScript(const BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount>& apVM);
}

// src: PC_PDB_2019 0x1413b7a70
void GameScript::BindBGSSoundCategoryToScript(const BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount>& apVM)
{
    ContextSwitch_1413b7a70 scope(0x17);
    apVM->BindNativeMethod((BSScript::IFunction*)new (Allocate_1413b7a70(sizeof(BSScript::NativeFunction0<BGSSoundCategory, void>))) BSScript::NativeFunction0<BGSSoundCategory, void>("Pause", "SoundCategory", FUN_1413b78d0));
    apVM->BindNativeMethod((BSScript::IFunction*)new (Allocate_1413b7a70(sizeof(BSScript::NativeFunction0<BGSSoundCategory, void>))) BSScript::NativeFunction0<BGSSoundCategory, void>("UnPause", "SoundCategory", FUN_1413b7910));
    apVM->BindNativeMethod((BSScript::IFunction*)new (Allocate_1413b7a70(sizeof(BSScript::NativeFunction0<BGSSoundCategory, void>))) BSScript::NativeFunction0<BGSSoundCategory, void>("Mute", "SoundCategory", FUN_1413b7950));
    apVM->BindNativeMethod((BSScript::IFunction*)new (Allocate_1413b7a70(sizeof(BSScript::NativeFunction0<BGSSoundCategory, void>))) BSScript::NativeFunction0<BGSSoundCategory, void>("UnMute", "SoundCategory", FUN_1413b7990));
    apVM->BindNativeMethod((BSScript::IFunction*)new (Allocate_1413b7a70(sizeof(BSScript::NativeFunction1<BGSSoundCategory, void, float>))) BSScript::NativeFunction1<BGSSoundCategory, void, float>("SetVolume", "SoundCategory", FUN_1413b79d0));
    apVM->BindNativeMethod((BSScript::IFunction*)new (Allocate_1413b7a70(sizeof(BSScript::NativeFunction1<BGSSoundCategory, void, float>))) BSScript::NativeFunction1<BGSSoundCategory, void, float>("SetFrequency", "SoundCategory", FUN_1413b7a10));
    scope.Restore();
}
}   // namespace f4m_1413b7a70
