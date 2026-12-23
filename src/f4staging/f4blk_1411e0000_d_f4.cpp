// src/f4staging/f4blk_1411e0000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include <float.h>
#include <intrin.h>
#include "NiRefObject.h"

// @f4 0x1411ed7e0
namespace f4m_1411ed7e0 {
class CombatPathingRequest;
class HandleManager;

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle {
    uint32_t handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : private Handle {
public:
    BSPointerHandle(const BSPointerHandle& other) : Handle(other) {}
};

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        if (((_InterlockedExchangeAdd(&refCountAndHandle, -1) - 1) & 0x3ff) == 0)
            DeleteThis();
    }

private:
    long refCountAndHandle;
};

class TESForm {
protected:
    virtual ~TESForm();

private:
    uint8_t formData[0x18];
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
    uint8_t referenceData[0xe0];
};

class MagicTarget {
protected:
    virtual ~MagicTarget();

private:
    uint8_t magicTargetData[0x10];
};

template <class T>
class NiPointer {
public:
    NiPointer() : object(nullptr) {}

    T* get() const { return object; }
    void ReleaseKnownReference() { object->DecRefCount(); }

private:
    T* object;
};

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static __declspec(noalias) bool GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

extern "C" char DAT_1438cc980[];
extern "C" unsigned int DAT_1438cce00;
extern "C" void FUN_141b0f450(char* manager, unsigned int* state); // MemoryManager::UpdateInitState

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
}

class BSPathingSolution {
public:
    ~BSPathingSolution();

    static void operator delete(void* memory)
    {
        GetMemoryManager().Deallocate(memory, false);
    }

    void IncRefCount() { _InterlockedIncrement(&refCount); }

    bool DropLastReference() { return _InterlockedDecrement(&refCount) == 0; }

private:
    long refCount;
};

struct BSTSmartPointerIntrusiveRefCount {
    template <class T>
    static void Acquire(T* const& pointer)
    {
        if (pointer)
            pointer->IncRefCount();
    }

    template <class T>
    static void Release(T* pointer)
    {
        if (pointer && pointer->DropLastReference())
            delete pointer;
    }
};

template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : object(nullptr) {}
    ~BSTSmartPointer() { RefCount::Release(object); }

    __forceinline BSTSmartPointer& operator=(const BSTSmartPointer& other)
    {
        T* previous = object;
        if (other.object != previous) {
            T* replacement = other.object;
            RefCount::Acquire(other.object);
            object = replacement;
            RefCount::Release(previous);
        }
        return *this;
    }

    T* operator->() const { return object; }

private:
    T* object;
};

struct IMovementInterface {
    virtual ~IMovementInterface();
};

class IMovementQueryPathingState : public IMovementInterface {
public:
    virtual void ReservedSlot1();
    virtual bool GetCurrentSolution(BSTSmartPointer<BSPathingSolution>& path) const;
    virtual void ReservedSlot3();
    virtual void ReservedSlot4();
    virtual void ReservedSlot5();
    virtual void ReservedSlot6();
    virtual void ReservedSlot7();
    virtual void ReservedSlot8();
    virtual void ReservedSlot9();
    virtual void ReservedSlot10();
    virtual bool IsPathing() const;
};

struct BSFixedString;
extern "C" const BSFixedString DAT_146594838;

class MovementControllerNPC {
public:
    virtual ~MovementControllerNPC();
    virtual void ReservedSlot1();
    virtual void ReservedSlot2();
    virtual const IMovementInterface* GetInterface(const BSFixedString& id) const;
};

class IMovementState {
public:
    virtual ~IMovementState();
    __declspec(noalias) float GetMovementHeading() const;
};

class CombatController {
public:
    bool SetupPathingRequest(CombatPathingRequest* request) const;
};

class ActorState : public IMovementState {};

class Actor : public TESObjectREFR, public MagicTarget, public ActorState {
    uint8_t precedingCombatController[0x328 - 0x130];

public:
    CombatController* combatController;

    __declspec(noalias) const BSTSmartPointer<MovementControllerNPC>& QMovementControllerNPC() const;
};

class BSPathingLocation {
public:
    ~BSPathingLocation();

    void SetHeading(float heading)
    {
        SetHeadingValue(targetHeading, headingFlags, heading);
    }

    void ClearHeading()
    {
        headingFlags &= ~(kUseHeading | kUseRelativeHeading);
        targetHeading = FLT_MAX;
    }

private:
    static void SetHeadingValue(float& target, uint8_t& flags, float heading)
    {
        target = heading;
        flags &= ~kUseRelativeHeading;
        flags |= kUseHeading;
    }

    enum { kUseHeading = 1, kUseRelativeHeading = 2 };
    uint8_t precedingHeadingFlags[0x2b];
    uint8_t headingFlags;
    uint8_t precedingHeading[4];
    float targetHeading;
    uint8_t locationData[4];
};

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    __forceinline void Clear()
    {
        T* element = static_cast<T*>(data);
        if (element) {
            uint32_t elementCount = size;
            if (elementCount) {
                size_t count = elementCount;
                do {
                    element->~T();
                    ++element;
                } while (--count);
            }
            Deallocate();
            size = 0;
        }
    }
};

class BSPathingRequest {
public:
    virtual bool UpdateRequest();

protected:
    uint8_t precedingStartLocation[8];
    BSPathingLocation startLocation;
    uint8_t precedingOptionalStarts[0x120 - 0x48];
    BSTArray<BSPathingLocation> optionalStarts;
    uint8_t requestData[0x140 - 0x138];
};

class CombatPathingRequest : public BSPathingRequest {
public:
    bool UpdateRequest() override;

private:
    BSPointerHandle<Actor> hActor;
    uint8_t precedingUpdatingPath[0x160 - 0x144];
    BSTSmartPointer<BSPathingSolution> spUpdatingPath;
};

// src: PC_PDB_2019 0x1411ed7e0
bool CombatPathingRequest::UpdateRequest()
{
    struct ActorReference {
        NiPointer<Actor> owned;
        Actor* snapshot;
    } resolved;
    NiPointer<Actor>& spactor = resolved.owned;
    BSPointerHandle<Actor> handle(hActor);
    bool updated = false;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(handle, spactor);

    if (spactor.get()) {
        if (BSPathingRequest::UpdateRequest()) {
            optionalStarts.Clear();

            // Keep the owning reference while using the actor for movement queries.
            resolved.snapshot = spactor.get();
            Actor* actor = resolved.snapshot;
            const IMovementQueryPathingState* pathing = static_cast<const IMovementQueryPathingState*>(
                actor->QMovementControllerNPC()->GetInterface(DAT_146594838));
            BSTSmartPointer<BSPathingSolution> sppath;
            if (pathing && pathing->IsPathing() && pathing->GetCurrentSolution(sppath)) {
                startLocation.SetHeading(actor->GetMovementHeading());
                spUpdatingPath = sppath;
            } else {
                startLocation.ClearHeading();
            }

            CombatController* controller = spactor.get()->combatController;
            if (!controller || controller->SetupPathingRequest(this))
                updated = true;
        }
        spactor.ReleaseKnownReference();
    }

    return updated;
}
}   // namespace f4m_1411ed7e0

// @f4 0x1411edfd0
namespace f4m_1411edfd0 {
template <unsigned int LOCAL_SIZE>
class BSTSmallArrayHeapAllocator
{
public:
    void* QBuffer() const
    {
        return (uiAllocSize & 0x80000000) ? const_cast<char*>(kLocal.cBuffer) : kLocal.pHeap;
    }
    uint32_t uiAllocSize;   // bit 31: the local buffer is in use
    union Data
    {
        void* pHeap;
        char cBuffer[LOCAL_SIZE];
    } kLocal;
};

template <class T, class Allocator>
class BSTArray : public Allocator
{
public:
    T* QData() const { return static_cast<T*>(this->QBuffer()); }
    uint32_t Add(const T& arItem);
    template <class T2, class A2>
    bool AppendTo(BSTArray<T2, A2>& arDest) const;

    uint32_t uiSize;
};

namespace CombatMathUtilities
{
    class GenericShape
    {
    public:
        unsigned short usID;
        char pad02[0x9e];
    };

    class ShapeCollection
    {
    public:
        BSTArray<GenericShape, BSTSmallArrayHeapAllocator<0x140> > kShapes;

        uint32_t FindShapeIndex(unsigned short ausID) const
        {
            uint32_t uiIndex = 0xFFFFFFFF;
            const uint32_t uiCount = kShapes.uiSize;
            for (uint32_t i = 0; i < uiCount && uiIndex == 0xFFFFFFFF; ++i)
            {
                if (kShapes.QData()[i].usID == ausID)
                    uiIndex = i;
            }
            return uiIndex;
        }
    };
}

class CombatObject : public NiRefObject
{
};

class CombatPathingSearchArea : public CombatObject, public CombatMathUtilities::ShapeCollection
{
public:
    CombatPathingSearchArea();
    void* operator new(size_t uiSize) { return MemoryManager::Instance().Allocate(uiSize, 0, false); }
    void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }

};

template <class T>
class NiPointer
{
public:
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOld = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    T* m_pObject;
};

class BSPathingRequest
{
public:
    virtual ~BSPathingRequest();
    char pad008[0x138];
};

class CombatPathingRequest : public BSPathingRequest
{
public:
    void AddSearchArea(const CombatPathingSearchArea* apSearchArea, unsigned short ausSearchAreaID);

    uint32_t hActor;
    int Flags;
    float fTargetHeight;
    float fSearchRadius;
    float fSearchDistance;
    NiPointer<CombatPathingSearchArea> spSearchArea;
    void* spUpdatingPath;
};

// src: PC_PDB_2019 0x1411edfd0
void CombatPathingRequest::AddSearchArea(const CombatPathingSearchArea* apSearchArea, unsigned short ausSearchAreaID)
{
    if (!apSearchArea)
        return;

    uint32_t uiIndex;
    if (ausSearchAreaID)
    {
        uiIndex = apSearchArea->FindShapeIndex(ausSearchAreaID);
        if (uiIndex >= 0xFFFFFFFF)
            return;
    }
    else
    {
        uiIndex = 0;
    }

    if (!spSearchArea)
        spSearchArea = new CombatPathingSearchArea();

    if (ausSearchAreaID)
    {
        spSearchArea->kShapes.Add(apSearchArea->kShapes.QData()[uiIndex]);
    }
    else
    {
        CombatMathUtilities::ShapeCollection* pShapes = spSearchArea;
        apSearchArea->kShapes.AppendTo(pShapes->kShapes);
    }
}
}   // namespace f4m_1411edfd0
