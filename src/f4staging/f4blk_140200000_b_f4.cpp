// src/f4staging/f4blk_140200000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include "NiPoint3.h"
#include <intrin.h>

// @f4 0x14020b6e0
namespace f4m_14020b6e0 {
class NiMatrix3 {
public:
    float entry[3][4];
};

class NiTransform {
public:
    NiTransform() : m_fScale(1.0f) {}

    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    volatile long m_uiRefCount;
};

class BSHandleRefObject : public NiRefObject {
public:
    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount() {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3FF) == 0) {
            DeleteThis();
        }
    }
};

template <class T> class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(T* object) : m_pObject(object) {
        if (m_pObject) {
            m_pObject->IncRefCount();
        }
    }
    NiPointer(const NiPointer& other) : m_pObject(other.m_pObject) {
        if (m_pObject) {
            m_pObject->IncRefCount();
        }
    }
    ~NiPointer() {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    T& operator*() const { return *m_pObject; }

    T* m_pObject;
};

extern uint32_t DAT_1438cce04;

template <int INDEX_BITS, int AGE_SHIFT> class BSUntypedPointerHandle {};

template <class T, class T_Handle = BSUntypedPointerHandle<21, 5> > class BSPointerHandle {
public:
    BSPointerHandle() : m_handle(DAT_1438cce04) {}

    uint32_t m_handle;
};

class TESObjectREFR;
typedef BSPointerHandle<TESObjectREFR> ObjectRefHandle;

class HandleManager;

template <class T, class T_Manager> class BSPointerHandleManagerInterface {
public:
    __declspec(noalias) static bool GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> RefHandleManager;

class BSTArrayHeapAllocator;
template <class T, class Allocator> class BSTArray;

template <class T, class Allocator> uint32_t AddUnique(BSTArray<T, Allocator>& array, const T& item);

class ExtraDataList;

template <class T> class BSTSmartPointer {
public:
    T* operator->() const { return m_ptr; }
    operator T*() const { return m_ptr; }

    T* m_ptr;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    bool IsSpline() const;
    void SetAngleOnReference(const NiPoint3& angle);
    void SetLocationOnReference(const NiPoint3& location);
    void SetAngleOnReferenceZ(float angleZ);
    ObjectRefHandle GetHandle();
    void GetTransform(NiTransform& transform) const;

    char pad30[0xd0];
    BSTSmartPointer<ExtraDataList> extraList;
};

class DynamicNavmesh;
extern DynamicNavmesh* DAT_1458e0ae8;

class DynamicNavmesh {
public:
    static DynamicNavmesh* GetSingleton() { return DAT_1458e0ae8; }
    void UpdateNavmeshTransformsForObject(const TESObjectREFR* const ref, const NiTransform& transform, uint8_t layer);
};

class VatsEffectControl {
public:
    static void Disable(bool instant);
};

template <class Event> class BSTEventSource {
public:
    void Notify(const Event& event);
};

struct RefFoundFunctor {
    bool* found;
    uint32_t* count;
};

void FUN_140226040(ExtraDataList* list, RefFoundFunctor& functor, TESForm* form);

namespace Workshop {
struct ContextData;

struct PlacementItemData {
    void Clear();
};

struct ItemMovedEvent {
    ItemMovedEvent(TESObjectREFR* workshop, TESObjectREFR* item) : workshopRef(workshop), itemRef(item) {}

    NiPointer<TESObjectREFR> workshopRef;
    NiPointer<TESObjectREFR> itemRef;
};

template <class Event> BSTEventSource<Event>& QSource();

bool UpdateAttachedSplines(const ContextData& context, TESObjectREFR* ref);
void CheckSnappedPowerConnections(const ContextData& context, TESObjectREFR& ref, const PlacementItemData& item);
bool PlaceCurrentReference(const ContextData& context);
void RevertMovingStackedItems();
uint8_t GetNavmeshLayer(TESObjectREFR* const ref);
void SetFurnitureUsed(TESObjectREFR& ref, bool used);
void CancelActiveEdit(const ContextData& context);
}  // namespace Workshop

extern bool DAT_1458df5ea;
extern bool DAT_1458df5ee;
extern bool DAT_1458df5f0;
extern bool DAT_1458df5f1;
extern uint32_t DAT_1458df5f4;
extern uint32_t DAT_1458df5f8;
extern uint32_t DAT_1458df5fc;
extern uint32_t DAT_1458df600;
extern BSTArray<ObjectRefHandle, BSTArrayHeapAllocator> DAT_1458df758;
extern TESForm* DAT_1458df790;
extern ObjectRefHandle DAT_1458df96c;
extern uint32_t DAT_1458dfdac;
extern uint32_t DAT_1458dfdb0;
extern uint32_t DAT_1458dfdb4;
extern uint32_t DAT_1458dfdb8;
extern ObjectRefHandle DAT_1458dfdbc;
extern NiPoint3 DAT_1458dfe20;
extern NiPoint3 DAT_1458dfe30;
extern NiPoint3 DAT_1458dfe40;
extern Workshop::PlacementItemData DAT_1458dfe60;
extern NiPoint3 DAT_145c08da0;

// src: PC_PDB_2019 0x14020b6e0
void Workshop::CancelActiveEdit(const ContextData& context)
{
    DAT_1458df5ee = false;
    NiPointer<TESObjectREFR> ref;
    RefHandleManager::GetSmartPointer(DAT_1458df96c, ref);
    if (ref && DAT_1458df96c.m_handle != DAT_1438cce04 && DAT_1458df5f0) {
        if (!DAT_1458df5f1) {
            if (!ref->IsSpline()) {
                ref->SetAngleOnReference(DAT_1458dfe30);
                float angleZ = DAT_1458dfe30.z;
                ref->SetLocationOnReference(DAT_1458dfe20);
                ref->SetAngleOnReferenceZ(angleZ);
                AddUnique(DAT_1458df758, ref->GetHandle());
                UpdateAttachedSplines(context, ref);
                CheckSnappedPowerConnections(context, *ref, DAT_1458dfe60);
            } else {
                DAT_1458df5ea = false;
                DAT_1458dfdb4 = DAT_1458dfdb0;
                DAT_1458df5fc = DAT_1458df5f8;
                DAT_1458dfdb8 = DAT_1458dfdac;
                DAT_1458df600 = DAT_1458df5f4;
                PlaceCurrentReference(context);
            }
        }
        bool found;
        memset(&found, 0, sizeof(found));
        uint32_t count = 0;
        if (DAT_1458df790) {
            ExtraDataList* list = ref->extraList;
            RefFoundFunctor functor = {&found, &count};
            FUN_140226040(list, functor, DAT_1458df790);
        }
        RevertMovingStackedItems();
        DAT_1458df5f1 = false;
        NiTransform transform;
        ref->GetTransform(transform);
        DynamicNavmesh::GetSingleton()->UpdateNavmeshTransformsForObject(ref, transform, GetNavmeshLayer(ref));
        SetFurnitureUsed(*ref, false);
        DAT_1458df96c.m_handle = DAT_1438cce04;
        NiPointer<TESObjectREFR> workshopRef;
        RefHandleManager::GetSmartPointer(DAT_1458dfdbc, workshopRef);
        if (workshopRef) {
            ItemMovedEvent event(workshopRef, ref);
            QSource<ItemMovedEvent>().Notify(event);
        }
    }
    DAT_1458dfe40.x = DAT_145c08da0.x;
    DAT_1458dfe40.z = DAT_145c08da0.z;
    DAT_1458dfe40.y = 300.0f;
    VatsEffectControl::Disable(true);
    DAT_1458dfe60.Clear();
    DAT_1458df5f0 = false;
}
}   // namespace f4m_14020b6e0
