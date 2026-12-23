// src/f4staging/f4blk_140510000_c_o2_mbsscraparray-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "BSScrapArray.h"
#include "BSPointerHandle.h"
#include "Actor.h"
#include "TESForm.h"
#include "SCRIPT_PARAMETER.h"
#include "ScriptLocals.h"
#include <intrin.h>

// @f4 0x14051cce0
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_14051cce0 {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

extern "C"
{
extern const unsigned char DAT_142c496c8[];
extern const unsigned char DAT_142c49db8[];
extern const char DAT_142c4ffe0[];
extern const char DAT_142c9de98[];
extern unsigned __int64 DAT_1458cee98;
extern unsigned __int64 DAT_1458e0ae0;
extern unsigned __int64 DAT_145aa4388;

void FUN_14000ab60(const void* handle, void* out);
void FUN_140023740(const void* handle, void* out);
float FUN_14040f6f0(TESObjectREFR* object, TESObjectREFR* reference, bool useDistance, bool use2D, bool useLOS);
void FUN_1404e4400(float* id, float* result);
unsigned int FUN_14053c950(void* array, const void* sortingFunctor, unsigned int first, unsigned int last);
void FUN_14053cbc0(void* array, const void* sortingFunctor, unsigned int first, unsigned int last);
void FUN_14125bb30(void* targetMessage);
void FUN_141262e90(void* consoleLog, const char* format, const char* editorId, unsigned int formId);
void FUN_141b10d00(void* arrayBase);
bool FUN_141b10d50(void* arrayBase, const void* allocator, unsigned int count, unsigned int itemSize);
unsigned int FUN_141b10d80(void* arrayBase, const void* allocator, unsigned int capacity, unsigned int itemSize);
void FUN_141b10fc0(void* arrayBase);
void FUN_141b114b0(BSScrapArrayAllocator* allocator);
}

extern __declspec(thread) TESObjectREFR* DAT_146a8c878;

// src: PDB 1.10.155
template<class FirstType, class SecondType>
struct BSTTuple
{
    FirstType first;
    SecondType second;
};

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ReferenceHandle;
typedef BSTTuple<float, ReferenceHandle> DistanceTuple;
extern "C" { extern ReferenceHandle DAT_145adb4a8; }
inline ReferenceHandle GetSelectedRefHandle() { return DAT_145adb4a8; }

struct SortedActorArray
{
    void* heap;
    void* data;
    unsigned int capacity;
    unsigned int sizeStorage;
    unsigned int size;

    SortedActorArray() : heap(nullptr), data(nullptr), capacity(0) {}
};

struct SortingFunctorStorage
{
    unsigned int reserved;
};

struct AllocatorFunctorStorage
{
    const void* vftable;
    void** p_pBuffer;
};

union TargetReferenceMessage
{
    void* m_pObject;
    unsigned int handleBits;
};

struct PickClosestActorLocals
{
    SortingFunctorStorage sortingFunctor;
    ActorHandle href;
    SortedActorArray sortedActorArray;
    unsigned int irefID;
    ReferenceHandle aHandle;
    TargetReferenceMessage spref;
    TESObjectREFR* selectedSmartPointer;
    Actor* actorSmartPointer;
    AllocatorFunctorStorage appendFunctor;
    AllocatorFunctorStorage reserveFunctor;
};

struct HighActorHandleArray
{
    void* data;
    unsigned int capacity;
    unsigned int pad_000c;
    unsigned int size;

    ActorHandle* begin() { ActorHandle* p = nullptr; if (size) p = reinterpret_cast<ActorHandle*>(data); return p; }
    ActorHandle* end() { if (!size) return nullptr; return reinterpret_cast<ActorHandle*>(data) + size; }
};

struct ProcessLists
{
    unsigned char pad_0000[0x20];
    unsigned int iNumberHighActors;
    unsigned char pad_0024[0x1c];
    HighActorHandleArray HighActorHandleArray;
};

// src: PC_PDB_2019 0x14051cce0
class Script : public TESForm
{
public:
    static bool PickClosestActorFunction(
        SCRIPT_PARAMETER const* apParameters,
        char const* apCompiledParams,
        TESObjectREFR* apRefObject,
        TESObjectREFR* apContainer,
        Script* apScript,
        ScriptLocals* apScriptLocals,
        float& afReturnValue,
        unsigned int& auiOffset);
};

bool Script::PickClosestActorFunction(
    SCRIPT_PARAMETER const* apParameters,
    char const* apCompiledParams,
    TESObjectREFR* apRefObject,
    TESObjectREFR* apContainer,
    Script* apScript,
    ScriptLocals* apScriptLocals,
    float& afReturnValue,
    unsigned int& auiOffset)
{
    unsigned int numberHighActors = reinterpret_cast<ProcessLists*>(DAT_1458cee98)->iNumberHighActors;

    PickClosestActorLocals locals;
    FUN_141b10d00(&locals.sortedActorArray.size);
    locals.reserveFunctor.vftable = DAT_142c49db8;
    locals.reserveFunctor.p_pBuffer = reinterpret_cast<void**>(&locals.sortedActorArray);
    FUN_141b10d50(&locals.sortedActorArray.size, &locals.reserveFunctor, numberHighActors, 8);

    HighActorHandleArray& highActors = reinterpret_cast<ProcessLists*>(DAT_1458cee98)->HighActorHandleArray;
    for (ActorHandle hrefCopy : highActors)
    {
        locals.href = hrefCopy;
        locals.actorSmartPointer = nullptr;
        FUN_140023740(&locals.href, &locals.actorSmartPointer);

        Actor* actor = static_cast<Actor*>(locals.actorSmartPointer);
        if (actor)
        {
            float distance = FUN_14040f6f0(
                actor,
                reinterpret_cast<TESObjectREFR*>(DAT_145aa4388),
                false,
                false,
                true);

            locals.appendFunctor.vftable = DAT_142c49db8;
            locals.appendFunctor.p_pBuffer = reinterpret_cast<void**>(&locals.sortedActorArray);
            unsigned int index = FUN_141b10d80(
                &locals.sortedActorArray.size,
                &locals.appendFunctor,
                locals.sortedActorArray.capacity,
                8);
            locals.appendFunctor.vftable = DAT_142c496c8;

            if (index != 0xffffffff)
            {
                DistanceTuple* element =
                    reinterpret_cast<DistanceTuple*>(locals.sortedActorArray.data) + index;
                if (element)
                {
                    element->second.iBits = locals.href.iBits;
                    element->first = distance;
                }
            }

            static_cast<BSHandleRefObject*>(actor)->DecRefCount();
        }
    }

    if (locals.sortedActorArray.size != 0)
    {
        if (locals.sortedActorArray.size > 1)
        {
            unsigned int lastIndex = locals.sortedActorArray.size - 1;
            if (lastIndex != 0)
            {
                unsigned int partitionIndex = FUN_14053c950(
                    &locals.sortedActorArray,
                    &locals.sortingFunctor,
                    0,
                    lastIndex);
                if (partitionIndex != 0)
                {
                    FUN_14053cbc0(
                        &locals.sortedActorArray,
                        &locals.sortingFunctor,
                        0,
                        partitionIndex - 1);
                }
                if (partitionIndex < locals.sortedActorArray.size - 1)
                {
                    FUN_14053cbc0(
                        &locals.sortedActorArray,
                        &locals.sortingFunctor,
                        partitionIndex + 1,
                        lastIndex);
                }
            }
        }

        unsigned int selectedIndex = 0xffffffff;
        for (int index = 0; static_cast<unsigned int>(index) < locals.sortedActorArray.size && selectedIndex == 0xffffffff; ++index)
        {
            if (GetSelectedRefHandle().iBits == reinterpret_cast<DistanceTuple*>(locals.sortedActorArray.data)[index].second.iBits)
                selectedIndex = static_cast<unsigned int>(index);
        }
        unsigned int sortedCount = locals.sortedActorArray.size;

        unsigned int nextIndex;
        if (selectedIndex >= sortedCount - 1)
            nextIndex = 0;
        else
            nextIndex = selectedIndex + 1;

        DistanceTuple* tuples = reinterpret_cast<DistanceTuple*>(locals.sortedActorArray.data);
        locals.aHandle = tuples[nextIndex].second;
        locals.spref.handleBits = locals.aHandle.iBits;
        FUN_14125bb30(&locals.spref);

        locals.selectedSmartPointer = nullptr;
        FUN_14000ab60(&locals.aHandle, &locals.selectedSmartPointer);
        TESObjectREFR* selectedReference = static_cast<TESObjectREFR*>(locals.selectedSmartPointer);

        unsigned int formId;
        char const* editorId;
        if (selectedReference)
        {
            formId = selectedReference->iFormID;
            editorId = selectedReference->GetFormEditorID();
        }
        else
        {
            formId = 0;
            editorId = DAT_142c4ffe0;
        }

        FUN_141262e90(
            reinterpret_cast<void*>(DAT_1458e0ae0),
            DAT_142c9de98,
            editorId,
            formId);

        DAT_146a8c878 = selectedReference;

        unsigned int resultId;
        if (selectedReference)
            resultId = selectedReference->iFormID;
        else
            resultId = 0;
        locals.irefID = resultId;
        FUN_1404e4400(reinterpret_cast<float*>(&locals.irefID), &afReturnValue);

        if (selectedReference)
            static_cast<BSHandleRefObject*>(selectedReference)->DecRefCount();
    }

    if (locals.sortedActorArray.data)
    {
        FUN_141b114b0(
            reinterpret_cast<BSScrapArrayAllocator*>(&locals.sortedActorArray));
        locals.sortedActorArray.size = 0;
    }
    FUN_141b10fc0(&locals.sortedActorArray.size);

    return true;
}
}   // namespace f4m_14051cce0
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
