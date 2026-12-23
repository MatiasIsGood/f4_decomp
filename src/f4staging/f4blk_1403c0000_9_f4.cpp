// src/f4staging/f4blk_1403c0000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x1403c9b10
namespace f4m_1403c9b10 {
// Vtable of BSTArrayAllocatorFunctor<BSScrapArrayAllocator>.  // src: PDB 1.10.155
extern const unsigned char DAT_142c49db8[];
extern unsigned char DAT_1436d9990;
extern unsigned char DAT_1458d4be0[];  // BSAttachRefController::ms_RTTI  // src: PDB 1.10.155

struct TESObjectREFR;
struct NiObjectNET;
struct NiTimeController;
struct NiRTTI;
struct RunAnimationsParams;

// BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>  // src: PDB 1.10.155
struct BSPointerHandle
{
    int32_t iBits;  // +0x00
};

// TESForm's form-type record.  // src: PDB 1.10.155
struct FormType
{
    char pad00[0x1a];
    uint8_t type;  // +0x1a
};

struct RefVTable
{
    char pad00[8];
    void (*DeleteThis)(void* self);  // +0x08
    char pad10[0x460 - 0x10];
    NiObjectNET* (*Get3D)(TESObjectREFR* self);  // +0x460
};

// BSHandleRefObject  // src: CommonLibF4
struct BSHandleRefObject
{
    RefVTable* vtable;          // +0x00
    volatile long m_uiRefCount; // +0x08

    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            vtable->DeleteThis(this);
    }
};

// LOADED_REF_DATA  // src: PDB 1.10.155
struct LoadedRefData
{
    char pad00[0x20];
    uint16_t iFlags;  // +0x20
};

// TESObjectREFR  // src: PDB 1.10.155
struct TESObjectREFR
{
    RefVTable* vtbl;             // +0x000
    char pad08[0x18];
    BSHandleRefObject handleRef; // +0x020
    char pad30[0xb0];
    FormType* formType;          // +0x0e0
    char padE8[8];
    LoadedRefData* loadedData;   // +0x0f0
};

// NiTimeController  // src: PDB 1.10.155
struct NiTimeController
{
    char pad00[0x90];
    void** controllerVtable;  // +0x90
};

struct AnimatedRefArray : BSScrapArrayAllocator, BSTArrayBase
{
};

struct AnimatedRefEntry
{
    BSPointerHandle* handle;  // +0x00
    void** controller;        // +0x08
};

// BSPointerHandleSmartPointer  // src: PDB 1.10.155
struct SmartPtr
{
    TESObjectREFR* m_pObject;  // +0x00
};

// The allocator callback value passed to AddUninitialized.  // src: PDB 1.10.155
struct AllocatorFunctorStorage
{
    const void* vftable;         // +0x00
    AnimatedRefArray* allocator; // +0x08
};

bool FUN_14000ab60(const BSPointerHandle* handle, SmartPtr* out);
int FUN_1403c7e30(const BSPointerHandle& handle, const RunAnimationsParams& params);
NiTimeController* FUN_141b97e00(const NiObjectNET* obj, const NiRTTI* type);

// NiPointer<TESObjectREFR>  // src: PDB 1.10.155
class NiPointer
{
public:
    NiPointer() : m_pObject(nullptr) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->handleRef.DecRefCount();
    }

    TESObjectREFR* m_pObject;
};

// The RunAnimations callback captures the animated-reference array and its parameters.  // src: PDB 1.10.155
struct AnimationCapture
{
    AnimatedRefArray* arAnimatedRef;  // +0x00
    RunAnimationsParams* params;      // +0x08

    // <lambda_1aedf1d03d8338c274d172aa31ce80ee>::operator()  // src: PC_PDB_2019 0x1403c9b10
    int FUN_1403c9b10(BSPointerHandle* arRemove, bool* abRemove);
};

int AnimationCapture::FUN_1403c9b10(BSPointerHandle* arRemove, bool* abRemove)
{
    if (--arRemove[1].iBits <= 0)
    {
        SmartPtr resolved;
        resolved.m_pObject = nullptr;
        FUN_14000ab60(arRemove, &resolved);
        NiPointer spref;
        spref.m_pObject = resolved.m_pObject;
        bool missing = (spref.m_pObject == nullptr);
        TESObjectREFR* ref = spref.m_pObject;
        *abRemove = missing;

        if (!missing && ref != nullptr && ref->formType->type != 40)
        {
            LoadedRefData* loadedData = ref->loadedData;
            unsigned char attachRefCtl = loadedData != nullptr ?
                (unsigned char)((loadedData->iFlags >> 13) & 1) : 0;
            if (attachRefCtl != 0 && DAT_1436d9990 != 0)
            {
                NiObjectNET* root = ref->vtbl->Get3D(ref);
                NiTimeController* controller = FUN_141b97e00(root, reinterpret_cast<const NiRTTI*>(DAT_1458d4be0));
                if (controller != nullptr)
                {
                    AnimatedRefArray* array = arAnimatedRef;
                    void** controllerVtable = controller->controllerVtable;
                    uint32_t capacity = array->capacity;
                    AllocatorFunctorStorage functor = { DAT_142c49db8, array };
                    uint32_t index = array->AddUninitialized(
                        reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), capacity, 0x10);
                    AnimatedRefEntry* entry = reinterpret_cast<AnimatedRefEntry*>(array->data) + index;
                    if (entry != nullptr)
                    {
                        entry->handle = arRemove;
                        entry->controller = controllerVtable;
                    }
                }
            }
            else
            {
                const RunAnimationsParams* queueParams = params;
                BSPointerHandle handle = arRemove[0];
                arRemove[1].iBits = FUN_1403c7e30(handle, *queueParams);
            }
        }
    }
    return 1;
}
}   // namespace f4m_1403c9b10
