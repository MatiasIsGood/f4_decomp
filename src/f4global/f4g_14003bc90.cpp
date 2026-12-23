#define NIREFOBJECTDECREF_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSExtraData.h"
#include "TESObjectREFR.h"
#include "BSIntrusiveRefCounted.h"
#include "NiRefObject.h"
#include <intrin.h>

class NiAVObject;
class NiNode;
class TBO_InstanceData;
class TESBoundObject;
class ExtraDataList;
class BGSObjectInstanceExtra;

extern TESObjectREFR* DAT_1459d6fd0;   // src: PC_PDB_2019 TESObjectREFR::pPlayerRefr

namespace BSModelDB
{
class HandleListHead;

struct DBTraits
{
    struct ArgsType;
};
}

class NiAVObject : public NiRefObject
{
};

class NiNode : public NiAVObject
{
};

class TBO_InstanceData : public BSIntrusiveRefCounted
{
public:
    virtual ~TBO_InstanceData();
};

// Instance-data smart pointer over the intrusive reference count at 0x8.
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static void Release(T* apObject)
    {
        if (apObject && apObject->DecRef() == 0)
            delete apObject;
    }
};

template <class T, template <class> class TTraits>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer() { TTraits<T>::Release(pPtr); }

    operator T*() const { return pPtr; }

    T* pPtr;   // 0x0
};

// A non-owning handle to instance data: assignments copy the pointer itself.
// src: reasoned name for the non-owning instance-data selection.
struct InstanceDataHolder
{
    InstanceDataHolder(TBO_InstanceData const* apPtr) : pPtr(apPtr) {}
    InstanceDataHolder& operator=(TBO_InstanceData const* apPtr)
    {
        pPtr = apPtr;
        return *this;
    }
    operator TBO_InstanceData const*() const { return pPtr; }

    TBO_InstanceData const* pPtr;
};

// src: PC_PDB_2019 0x14008a430
class ExtraDataList
{
public:
    TBO_InstanceData* GetInstanceData() const throw();   // Q14: This call does not unwind the local instance-data owner.
};

// src: PC_PDB_2019 0x140324450
class TESBoundObject
{
public:
    void ApplyMods(BSTSmartPointer<TBO_InstanceData, BSTSmartPointerIntrusiveRefCount>& arInstanceData,
                   const BGSObjectInstanceExtra* apExtra) const throw();   // Q14: This call does not unwind the local instance-data owner.
};

class BGSMaterialSwap;
namespace BSTextureDB
{
class QueuedHandles;
}

// src: PC_PDB_2019 0x140053080
class BGSModelMaterialSwap
{
public:
    static void SwapMaterials(NiAVObject* apObject, const BGSModelMaterialSwap* apModelSwap,
                              const BGSMaterialSwap* apMaterialSwap, const TBO_InstanceData* apInstanceData,
                              BSTextureDB::QueuedHandles* apQueuedHandles) throw();   // Q14: This call does not unwind the local instance-data owner.
};

void FUN_140040b60(const BGSObjectInstanceExtra* apExtra, const void* apFunctor);
void FUN_1400408a0(const BGSObjectInstanceExtra* apExtra, const void* apFunctor);
void FUN_1400412b0(const BGSObjectInstanceExtra* apExtra, const void* apFunctor) throw();   // Q14: This call does not unwind the local instance-data owner.

template <int, class> class BSTDataBuffer;
class BSDataBufferHeapAllocator;

class BGSObjectInstanceExtra : public BSExtraData
{
public:
    unsigned int LoadAndAttach3D(NiNode* apParent, BSModelDB::DBTraits::ArgsType const& arArgs,
                                 TESObjectREFR* apOwnerRef, BSModelDB::HandleListHead* apHandleList,
                                 bool abFirstPerson, TBO_InstanceData const* apOverrideInstanceData,
                                 bool aForceHiResLOD) const;   // src: PC_PDB_2019 0x14003bc90

    const BSTDataBuffer<1, BSDataBufferHeapAllocator>* pValues;        // 0x18
    unsigned short usItemIndex; // 0x20
};

namespace BGSMod
{
namespace Attachment
{
// The stack of loaded objects a model load fills; it owns one reference per entry.
// src: PC_PDB_2019 LoadData and the retained LoadDataT constructor
class LoadData
{
public:
    LoadData(NiNode* apParent, BSModelDB::DBTraits::ArgsType const* apArgs,
             TESObjectREFR* apOwner, BSModelDB::HandleListHead* apHandleList)
        : pArgs(apArgs)
    {
        for (unsigned int index = 0; index < sizeof(pStackA) / sizeof(*pStackA); ++index)
            pStackA[index] = 0;
        pHandleList = apHandleList;
        pOwner = apOwner;
        pParent = apParent;
        apParent->IncRefCount();
        uiStackCount = 0;
        uiIterator = 0;
    }

    void ReleaseModels()
    {
        if (pParent)
            pParent->DecRefCount();
        NiAVObject** end = pStackA + sizeof(pStackA) / sizeof(*pStackA);
        int remaining = sizeof(pStackA) / sizeof(*pStackA) - 1;
        do
        {
            NiAVObject* object = *--end;
            if (object)
                object->DecRefCount();
        }
        while (--remaining >= 0);
    }

    BSModelDB::DBTraits::ArgsType const* pArgs;   // 0x0
    NiAVObject* pStackA[100];          // 0x8
    BSModelDB::HandleListHead* pHandleList;       // 0x328
    TESObjectREFR* pOwner;                        // 0x330
    NiNode* pParent;                   // 0x338
    unsigned int uiStackCount;                    // 0x340
    unsigned int uiIterator;                      // 0x344
};
}
}

// src: PC_PDB_2019 0x14003bc90
unsigned int BGSObjectInstanceExtra::LoadAndAttach3D(NiNode* apParent, BSModelDB::DBTraits::ArgsType const& arArgs,
                                                     TESObjectREFR* apOwnerRef, BSModelDB::HandleListHead* apHandleList,
                                                     bool abFirstPerson, TBO_InstanceData const* apOverrideInstanceData,
                                                     bool aForceHiResLOD) const
{
    // src: reasoned names for the attachment counters and material application.
    // Q14: Keep the material operation with the attachment state.
    struct ApplyInstanceMaterials
    {
        void operator()(NiAVObject* object, const TBO_InstanceData* instanceData) const
        {
            BGSModelMaterialSwap::SwapMaterials(object, nullptr, nullptr, instanceData, nullptr);
        }
    };

    struct AttachmentState
    {
        int modCount;
        unsigned int attached;
        ApplyInstanceMaterials applyMaterials;
    };
    AttachmentState state;
    state.attached = 0;

    struct ModCountCapture
    {
        int* pModCount;
    };
    struct ModCountFunctor
    {
        ModCountCapture* pCapture;
    };
    struct AttachCapture
    {
        BGSMod::Attachment::LoadData* pLoadData;
        bool* pHiResLOD;
        bool* pFirstPerson;
    };
    struct AttachFunctor
    {
        AttachCapture* pCapture;
    };
    struct AttachedCapture
    {
        unsigned int* pAttached;
        BGSMod::Attachment::LoadData* pLoadData;
    };
    struct AttachedFunctor
    {
        AttachedCapture* pCapture;
    };
    // Q14: Keep the three callback records together for the out-of-line visitors.
    struct LoadFunctors
    {
        ModCountCapture modCountCapture;
        AttachedFunctor attachedFunctor;
        AttachFunctor attachFunctor;
        ModCountFunctor modCountFunctor;
        AttachedCapture attachedCapture;
        AttachCapture attachCapture;
    };
    LoadFunctors functors;

    if (apParent != nullptr)
    {
        BGSMod::Attachment::LoadData loadData(apParent, &arArgs, apOwnerRef, apHandleList);

        state.modCount = 0;
        functors.modCountCapture.pModCount = &state.modCount;
        functors.modCountFunctor.pCapture = &functors.modCountCapture;
        FUN_140040b60(this, &functors.modCountFunctor);

        if (state.modCount != 0)
        {
            bool bhiResLOD = aForceHiResLOD;
            if (apOwnerRef != nullptr)
                bhiResLOD = (apOwnerRef == DAT_1459d6fd0) | aForceHiResLOD;

            functors.attachCapture.pLoadData = &loadData;
            functors.attachCapture.pHiResLOD = &bhiResLOD;
            functors.attachCapture.pFirstPerson = &abFirstPerson;
            functors.attachFunctor.pCapture = &functors.attachCapture;
            FUN_1400408a0(this, &functors.attachFunctor);
        }

        {
            InstanceDataHolder spinstanceData(apOverrideInstanceData);
            InstanceDataHolder& spinstanceDataRef = spinstanceData;   // Q14: Assign through the selection reference.
            BSTSmartPointer<TBO_InstanceData, BSTSmartPointerIntrusiveRefCount> pinstancedata;
            if (spinstanceData == nullptr && apOwnerRef != nullptr)
            {
                spinstanceDataRef = apOwnerRef->spExtraList.pPtr->GetInstanceData();
                if (spinstanceData == nullptr)
                {
                    TESBoundObject* pBoundObject = apOwnerRef->data.pObjectReference;
                    if (pBoundObject != nullptr && (pValues != nullptr || usItemIndex != 0xFFFF))
                        pBoundObject->ApplyMods(pinstancedata, this);
                    spinstanceDataRef = pinstancedata;
                }
            }

            if (spinstanceData != nullptr)
            {
                state.applyMaterials(apParent, spinstanceData);
                if (loadData.uiStackCount != 0)
                {
                    unsigned int index = loadData.uiStackCount - 1;
                    if (index != 0)
                    {
                        do
                        {
                            --index;
                            state.applyMaterials(loadData.pStackA[index], spinstanceData);
                        }
                        while (index != 0);
                    }

                    unsigned int forwardIndex = 0;
                    if (loadData.uiStackCount != 0)
                    {
                        do
                        {
                            state.applyMaterials(loadData.pStackA[forwardIndex], spinstanceData);
                            ++forwardIndex;
                        }
                        while (forwardIndex < loadData.uiStackCount);
                    }
                }
            }

            functors.attachedCapture.pAttached = &state.attached;
            functors.attachedCapture.pLoadData = &loadData;
            functors.attachedFunctor.pCapture = &functors.attachedCapture;
            FUN_1400412b0(this, &functors.attachedFunctor);
        }
        loadData.ReleaseModels();
    }

    return state.attached;
}
