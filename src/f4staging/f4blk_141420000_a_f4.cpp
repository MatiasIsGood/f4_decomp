// src/f4staging/f4blk_141420000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x14142a3f0
namespace f4m_14142a3f0 {
class TESObjectREFR;
class BGSLocation;
class BGSKeyword;
class BGSMessage;

namespace BSScript
{
    struct ObjectTypeInfo
    {
        void* vtable;
        volatile long refCount;     // 0x08
    };

    struct ObjectTypeInfoPtr
    {
        ObjectTypeInfo* ptr;
    };

    struct TypeInfo
    {
        union
        {
            uint64_t raw;
            uint32_t type;
        };
    };

    struct VM
    {
        virtual void slot0();
    };

    TypeInfo* FUN_1426fcb40(TypeInfo* self, ObjectTypeInfoPtr* typeInfo, bool flag) throw();

    struct VMHolder
    {
        void** vm;
    };

    // Stand-in for the latent-function base class; its constructor is FUN_141428230.
    class NativeLatentFunctionBase_FUN_141428230
    {
    public:
        NativeLatentFunctionBase_FUN_141428230(const char* name, const char* className, uint32_t parameterCount, VMHolder* holder) throw();
        virtual ~NativeLatentFunctionBase_FUN_141428230() throw();

        char pad08[0x20];
        TypeInfo returnType;         // 0x28
        char pad30[0x12];
        bool latent;                 // 0x42
    };

    // src: RTTI (vtable ??_7?$NativeLatentFunction3@VTESObjectREFR@@PEAVBGSLocation@@PEAVBGSKeyword@@PEAVBGSMessage@@PEAV2@@BSScript@@6B@)
    template <class Base, class R, class A1, class A2, class A3>
    class NativeLatentFunction3 : public NativeLatentFunctionBase_FUN_141428230
    {
    public:
        NativeLatentFunction3(const char* name, const char* className, uint32_t parameterCount, VMHolder* holder);
        virtual ~NativeLatentFunction3() throw();
    };
}

typedef bool (*GetScriptObjectType_Fn)(void*, uint32_t, BSScript::ObjectTypeInfoPtr*) throw();

template <>
BSScript::NativeLatentFunction3<TESObjectREFR, BGSLocation*, BGSKeyword*, BGSMessage*, BGSLocation*>::NativeLatentFunction3(const char* name, const char* className, uint32_t parameterCount, BSScript::VMHolder* holder)
    : NativeLatentFunctionBase_FUN_141428230(name, className, parameterCount, holder)
{
    void** vm = holder->vm;
    void** vtable = *(void***)vm;
    BSScript::ObjectTypeInfoPtr typeInfo;
    typeInfo.ptr = 0;
    BSScript::TypeInfo fallback;
    BSScript::TypeInfo constructed;
    BSScript::TypeInfo* info;
    if (reinterpret_cast<GetScriptObjectType_Fn>(vtable[9])(vm, 0x6b, &typeInfo))
        info = BSScript::FUN_1426fcb40(&constructed, &typeInfo, false);
    else
    {
        fallback.raw = 0;
        fallback.type = 1;
        info = &fallback;
    }
    BSScript::ObjectTypeInfo* t = typeInfo.ptr;
    uint64_t raw = info->raw;
    if (t && _InterlockedDecrement(&t->refCount) == 0)
        (*(void (**)(BSScript::ObjectTypeInfo*, uint32_t) throw())t->vtable)(t, 1);
    returnType.raw = raw;
    bool* l = &latent;
    *l = true;
}
}   // namespace f4m_14142a3f0

// @f4 0x14142ab30
namespace f4m_14142ab30 {
// GameScript::`anonymous namespace'::DisableFunctor::DisableFunctor
// src: PC_PDB_2019 0x14142ab30
extern void* DAT_142da7638;          // DisableFunctor vtable
extern unsigned __int64 DAT_145b5b6d8; // current time stamp

class TESObjectREFR;
template <int A, int B> class BSUntypedPointerHandle { public: unsigned int uiHandle; };
template <class T, class H = BSUntypedPointerHandle<21, 5> > class BSPointerHandle : public H {};

class TESObjectREFR
{
public:
    char pad[0x14];
    unsigned int formID; // +0x14
    BSPointerHandle<TESObjectREFR> GetHandle();
};

namespace BSScript {
class IVirtualMachine
{
public:
    virtual ~IVirtualMachine();
    volatile long iRefCount;
};
}

template <class T> class BSTSmartPointer
{
public:
    BSTSmartPointer(T* p) : pPtr(p)
    {
        if (pPtr)
            _InterlockedIncrement(&pPtr->iRefCount);
    }
    T* pPtr;
};

class BSIntrusiveRefCounted_14142ab30
{
public:
    BSIntrusiveRefCounted_14142ab30() : iRefCount(0) {}
    long iRefCount;
};

namespace GameScript {

void FUN_1413ffdd0(unsigned int auiFormID, int aiStatus); // `anonymous namespace'::SetFadeStatus

class __declspec(novtable) DelayFunctor : public BSIntrusiveRefCounted_14142ab30
{
public:
    virtual ~DelayFunctor();
    DelayFunctor(unsigned int auiStackID, void* apVTable) : uiStackID(auiStackID) { *(void**)this = apVTable; }
    unsigned int uiStackID;
    unsigned __int64 uiTime; // +0x10
};

namespace {


class __declspec(novtable) DisableFunctor : public DelayFunctor
{
public:
    DisableFunctor(TESObjectREFR& arRef, bool abWaitToFade, bool abLatent, BSScript::IVirtualMachine* apVM, unsigned int auiStackID);
    BSPointerHandle<TESObjectREFR> hRef;       // +0x18
    unsigned char ucFlags;                     // +0x1c
    BSTSmartPointer<BSScript::IVirtualMachine> spVM; // +0x20
};

DisableFunctor::DisableFunctor(TESObjectREFR& arRef, bool abWaitToFade, bool abLatent, BSScript::IVirtualMachine* apVM, unsigned int auiStackID)
    : DelayFunctor(auiStackID, &DAT_142da7638), hRef(arRef.GetHandle()), ucFlags(0), spVM(apVM)
{
    if (abWaitToFade)
        ucFlags |= 1;
    if (abLatent)
        ucFlags |= 2;
    uiTime = DAT_145b5b6d8;
    FUN_1413ffdd0(arRef.formID, 2);
}
}

}
}   // namespace f4m_14142ab30
