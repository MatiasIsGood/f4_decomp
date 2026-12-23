// src/f4staging/f4blk_140110000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x1401140b0
#pragma push_macro("SLOT")
#pragma push_macro("SLOTS16")
#pragma push_macro("SLOTS2")
#pragma push_macro("SLOTS32")
#pragma push_macro("SLOTS4")
#pragma push_macro("SLOTS64")
#pragma push_macro("SLOTS8")
namespace f4m_1401140b0 {
class Actor;
class AIProcess;
class BGSPrimitive;
class BSExtraData;
class NiAVObject;
class TESForm;
class TESBoundObject;
class TESObjectCELL;
class TESObjectREFR;
class TESWorldSpace;
class TBO_InstanceData;
class TESContainer;
class HandleManager;

class NiPoint3 {
public:
    float x, y, z;

    NiPoint3& operator=(const NiPoint3& point)
    {
        x = point.x;
        y = point.y;
        z = point.z;
        return *this;
    }
};

class __declspec(align(16)) NiMatrix3 {
    struct Row {
        float x, y, z, w;

        Row& operator=(const Row& row)
        {
            Set(row.x, row.y, row.z, row.w);
            return *this;
        }

        void Set(float newX, float newY, float newZ, float newW)
        {
            x = newX;
            y = newY;
            z = newZ;
            w = newW;
        }
    };

public:
    NiMatrix3& operator=(const NiMatrix3& matrix)
    {
        for (unsigned int i = 0; i < 3; ++i)
            rows[i] = matrix.rows[i];
        return *this;
    }

private:
    Row rows[3];
};

class NiUpdateData {
public:
    NiUpdateData() : deltaTime(0.0f), updateContext(nullptr), controllerContext(nullptr), flags(0) {}

private:
    float deltaTime;
    void* updateContext;
    void* controllerContext;
    uint32_t flags;
};

class NiAVObject {
public:
    static void* operator new(size_t size) throw();
    void Update(NiUpdateData& update);

    NiMatrix3& LocalRotate() { return localRotate; }
    NiPoint3& LocalTranslate() { return localTranslate; }

private:
    unsigned char objectState[0x30];
    NiMatrix3 localRotate;
    NiPoint3 localTranslate;
    float localScale;
    unsigned char sceneState[0x120 - 0x70];
};

class BSFadeNode : public NiAVObject {
public:
    BSFadeNode();

private:
    unsigned char nodeState[0x1c0 - sizeof(NiAVObject)];
};

template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : value(0) {}
    explicit BSUntypedPointerHandle(uint32_t rawValue) : value(rawValue) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& other) : value(other.value) {}

private:
    uint32_t value;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    explicit BSPointerHandle(uint32_t value) : Handle(value) {}
};

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static BSPointerHandle<T> CreateHandle(T* object);
};

typedef BSPointerHandle<TESObjectREFR> ObjectRefHandle;
typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> ObjectRefHandleManager;

class ExtraDataList {
public:
    void IncRefCount() { _InterlockedIncrement(&refCount); }
    void DecRefCount();
    TESForm* GetStartingWorldOrCell();
    void SetStartingWorldOrCellForRef(TESObjectREFR* reference);
    void SetPortalLinkedRoomRef(int index, ObjectRefHandle room);
    BSExtraData* AddExtra(BSExtraData* extra);
    TBO_InstanceData* CreateInstanceData(TESBoundObject* base, bool initialize);
    bool HasExtraData() const { return head != nullptr; }

private:
    long refCount;
    BSExtraData* head;
};

struct BSTSmartPointerIntrusiveRefCount {
    template <class T> static void Acquire(T* object) { object->IncRefCount(); }
    template <class T> static void Release(T* object) { object->DecRefCount(); }
};

template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer(const BSTSmartPointer& other) : object(other.object)
    {
        if (object)
            RefCount::Acquire(object);
    }

    ~BSTSmartPointer()
    {
        if (object)
            RefCount::Release(object);
    }

    const BSTSmartPointer& operator=(T* object);
    operator bool() const { return object != nullptr; }
    T* operator->() const { return object; }

private:
    T* object;
};

typedef BSTSmartPointer<ExtraDataList> ExtraDataPtr;

void* AllocateDefaultAlignedBytes(size_t size);

enum EXTRA_DATA_TYPE : uint8_t { kExtraPrimitive = 0x67 };

class BSExtraData {
public:
    virtual ~BSExtraData();

protected:
    explicit BSExtraData(EXTRA_DATA_TYPE type) : next(nullptr), flags(0), type(type) {}

private:
    BSExtraData* next;
    uint16_t flags;
    EXTRA_DATA_TYPE type;
};

class ExtraPrimitive : public BSExtraData {
public:
    static void* operator new(size_t size) throw() { return AllocateDefaultAlignedBytes(size); }

    explicit ExtraPrimitive(BGSPrimitive* primitive) : BSExtraData(kExtraPrimitive), primitive(primitive) {}
    virtual ~ExtraPrimitive();

private:
    BGSPrimitive* primitive;
};

enum ENUM_FORM_ID : uint8_t {
    kLight = 0x22,
    kNPC = 0x2d,
    kProjectile = 0x33,
    kHazard = 0x34,
    kActorReference = 0x41,
    kExplosion = 0x5a,
};

// These stand in for unrelated virtual functions preceding the operations used here.
#define SLOT(p) virtual void Reserved##p();
#define SLOTS2(p) SLOT(p##a) SLOT(p##b)
#define SLOTS4(p) SLOTS2(p##a) SLOTS2(p##b)
#define SLOTS8(p) SLOTS4(p##a) SLOTS4(p##b)
#define SLOTS16(p) SLOTS8(p##a) SLOTS8(p##b)
#define SLOTS32(p) SLOTS16(p##a) SLOTS16(p##b)
#define SLOTS64(p) SLOTS32(p##a) SLOTS32(p##b)

class TESForm {
public:
    SLOTS8(A) SLOTS4(B) SLOT(C)
    virtual bool AddChange(int flags);

    bool IsCreated() const;
    void SetFireOff(bool off);
    void SetDestructible(bool destructible);
    void SetDisabled(bool disabled);
    void SetInGameFormFlags(unsigned short flags, bool set);
    void SetTemporary();

    ENUM_FORM_ID GetFormType() const { return formType; }
    uint32_t GetFormID() const { return formID; }
    void SetFormFlags(uint32_t flags) { formFlags |= flags; }
    void ClearFormFlags(uint32_t flags) { formFlags &= ~flags; }

private:
    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    ENUM_FORM_ID formType;
};

class TESBoundObject : public TESForm {};

class TESObjectLIGH : public TESBoundObject {
public:
    bool IsInitiallyOff() const { return (lightFlags >> 5) & 1; }

private:
    unsigned char lightComponents[0x154 - sizeof(TESBoundObject)];
    uint32_t lightFlags;
};

class TESActorBaseData {
public:
    bool GetUsesLeveledTemplate(unsigned int mask) const;
    void CalcTemplateForRef(TESObjectREFR* reference, bool loading);
    bool IgnoresStealthMeter() const { return (actorFlags >> 6) & 1; }

private:
    void* componentVtable;
    uint32_t actorFlags;
};

class TESActorBase : public TESBoundObject {
    unsigned char boundObjectState[0x68 - sizeof(TESBoundObject)];

public:
    TESActorBaseData actorData;
};

class TESNPC : public TESActorBase {};

class TESObjectCELL : public TESForm {
public:
    bool IsInterior() const { return cellFlags & 1; }
    void RemoveReference(TESObjectREFR* reference);
    void AddReference(TESObjectREFR* reference, bool loading);

private:
    unsigned char cellComponents[0x40 - sizeof(TESForm)];
    uint16_t cellFlags;
};

class TESWorldSpace : public TESForm {
public:
    TESObjectCELL* GetCellFromKey(unsigned int key) const;
    void AddToSky(TESObjectREFR* reference);
    void AddPersistentRef(TESObjectREFR* reference);
};

class TESObjectREFR : public TESForm {
public:
    SLOTS64(D) SLOTS8(E)
    virtual void SetSkyStaticRef(bool skyStatic);
    SLOTS16(F) SLOTS4(G)
    virtual void SetStartingPosition(const NiPoint3& position);
    SLOTS16(H) SLOTS8(I) SLOTS4(J)
    virtual void Set3D(NiAVObject* object, bool update);
    SLOTS2(K) SLOT(L)
    virtual NiAVObject* Get3D() const;
    SLOTS16(M) SLOTS8(N) SLOTS4(O) SLOT(P)
    virtual void SetObjectReference(TESBoundObject* base);
    SLOTS16(Q) SLOTS4(R)
    virtual void SetParentCell(TESObjectCELL* cell);

    static void* operator new(size_t size) throw();
    TESObjectREFR();
    explicit TESObjectREFR(ExtraDataPtr extra);
    TESForm* GetSpace() const;
    bool GetPermanentlyPersistent() const;
    void SetRefPersists(bool persistent);
    bool MustRefPersist(bool checkBase);
    void SetExtra(ExtraDataPtr extra);
    bool MustBeVisibleDistant();
    void SetVisibleDistant(bool visible);
    void SetLocationOnReference(const NiPoint3& position);
    void SetAngleOnReference(const NiPoint3& angles);
    void CalcLooseModRank();
    void UpdateCachedAttractFormFlag();
    void InitScripts();
    bool IsLeveledCreature() const;
    bool InitInventoryIfRequired(bool reset);
    void SetDroppedRef(bool dropped);
    bool IsSkyStaticRef() const;
    NiMatrix3& GetOrientation(NiMatrix3& result) const;
    bool IsFlightAvoidanceArea() const;

    TESObjectCELL* GetParentCell() const { return parentCell; }
    TESBoundObject* GetObjectReference() const { return objectReference; }
    const NiPoint3& GetLocation() const { return location; }
    ExtraDataList* GetExtraDataList() const { return extraList.operator->(); }

private:
    unsigned char referenceInterfaces[0xb8 - sizeof(TESForm)];
    TESObjectCELL* parentCell;
    NiPoint3 angles;
    float anglePadding;
    NiPoint3 location;
    float locationPadding;
    TESBoundObject* objectReference;
    unsigned char referenceState[0x100 - 0xe8];
    ExtraDataPtr extraList;
    unsigned char referenceTail[0x110 - 0x108];
};

class Actor : public TESObjectREFR {
public:
    SLOTS64(S) SLOTS4(T)
    virtual void SetActorStartingPosition();
    SLOTS8(U) SLOTS4(V) SLOTS2(W) SLOT(X)
    virtual void InitMovementController();

    explicit Actor(bool initialize);
    Actor(ExtraDataPtr extra, bool initialize);
    TESActorBase* GetActorBase() const;
    TESNPC* GetNPC() const;
    void CalculateGuard();
    void CalculateMount();
    void SetNotShowOnStealthMeter(bool hidden);
    bool ShouldCutNavmesh() const;
    bool HasEditorLocation();
    AIProcess* GetCurrentProcess() const { return currentProcess; }

private:
    unsigned char actorState[0x300 - sizeof(TESObjectREFR)];
    AIProcess* currentProcess;
    unsigned char actorTail[0x490 - 0x308];
};

#undef SLOTS64
#undef SLOTS32
#undef SLOTS16
#undef SLOTS8
#undef SLOTS4
#undef SLOTS2
#undef SLOT

static_assert(sizeof(TESForm) == 0x20, "form size");
static_assert(sizeof(TESObjectREFR) == 0x110, "reference size");
static_assert(sizeof(Actor) == 0x490, "actor size");
static_assert(sizeof(ExtraPrimitive) == 0x20, "primitive extra size");
static_assert(sizeof(BSFadeNode) == 0x1c0, "fade node size");

struct INSTANCE_FILTER {
    bool IsEmpty() const { return !level && !minimumRank && !maximumRank && !keywordCount; }

    uint32_t level;
    uint8_t minimumRank;
    uint8_t maximumRank;
    unsigned char filterData[0x20 - 6];
    uint32_t keywordCount;
};

namespace BGSMod {
namespace Template {
class Items {
public:
    static bool CreateInstanceDataForReference(TESObjectREFR* reference, const INSTANCE_FILTER* filter, bool useDefault);
};
}
}

struct NEW_REFR_DATA {
    virtual void OnReferenceCreated(TESObjectREFR* reference);

    NiPoint3 position;
    NiPoint3 rotation;
    TESBoundObject* baseObject;
    TESObjectCELL* cell;
    TESWorldSpace* worldSpace;
    TESObjectREFR* existingReference;
    BGSPrimitive* primitive;
    uint64_t portalLinkedRoom;
    ExtraDataPtr extraList;
    const INSTANCE_FILTER* instanceFilter;
    BSExtraData* instanceExtra;
    bool requestOptions[2];
    bool forcePersistent;
    bool clearCreationFlag;
    bool initScripts;
    bool initiallyDisabled;
};

class TESDataHandler {
public:
    ObjectRefHandle CreateReferenceAtLocation(NEW_REFR_DATA& data);
    ObjectRefHandle CreateProjectileAtLocation(TESBoundObject* base, const NiPoint3& position, const NiPoint3& rotation,
                                                TESObjectCELL* cell, TESWorldSpace* worldSpace);
    ObjectRefHandle CreateHazardAtLocation(TESBoundObject* base, const NiPoint3& position, TESObjectCELL* cell,
                                           TESWorldSpace* worldSpace, bool forcePersistent);
    ObjectRefHandle CreateExplosionAtLocation(TESBoundObject* base, const NiPoint3& position, const NiPoint3& rotation,
                                               TESObjectCELL* cell, TESWorldSpace* worldSpace);
};

class BGSDestructibleObjectForm {
public:
    static bool IsDestructible(TESForm* base);
};

class TES {
public:
    bool IsCellLoaded(TESObjectCELL* cell, bool ignoreBuffered);
};

struct BGSChangeFlags {
    uint32_t value;
};

class BGSSaveLoadGame {
public:
    bool GetChange(TESForm* form, BGSChangeFlags flags);
};

enum RESET_3D_FLAGS { kUpdatePlacement3D = 0x41 };

class AIProcess {
public:
    void Set3DUpdateFlag(RESET_3D_FLAGS flags);
};

class bhkNPCollisionObject {
public:
    static void ResetSim(NiAVObject* object, bool reset);
};

enum MEM_CONTEXT { kReferenceMemoryContext = 0x64, kActorMemoryContext = 0x65 };
extern __declspec(thread) MEM_CONTEXT DAT_146a8c9c0;
struct SaveLoadControlFlags {
    uint32_t flags;

    bool IsRestoringReferences() const volatile { return (flags >> 3) & 1; }
};
extern __declspec(thread) volatile SaveLoadControlFlags DAT_146a8c8bc;

class AutoMemContext {
public:
    explicit AutoMemContext(MEM_CONTEXT context) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~AutoMemContext() { DAT_146a8c9c0 = previous; }

private:
    MEM_CONTEXT previous;
};

extern TESBoundObject* DAT_1459d6f08; // Portal marker base.
extern TESBoundObject* DAT_1459d6ef0;
extern TESBoundObject* DAT_1459d6ef8;
extern TESBoundObject* DAT_1459d6ee8;
extern TESBoundObject* DAT_1459d6f38;
extern TESBoundObject* DAT_1459d6f18;
extern TESBoundObject* DAT_1459d6f20;
extern TESBoundObject* DAT_1459d6f30;
extern TESBoundObject* DAT_1459d6fb0; // Workshop wire base.
extern TES* DAT_145aa4288;
extern BGSSaveLoadGame* DAT_145a73360;
extern const NiPoint3 DAT_145c08da0; // Zero position.

extern "C" bool FUN_1403f4da0(TESObjectREFR* reference); // Query the persistent-reference flag.
extern "C" void FUN_140153fa0(TESForm* form, bool obstacle); // Set the navmesh obstacle flag.
extern "C" TESContainer* FUN_1404011f0(TESObjectREFR* reference); // Query the container component.

inline Actor* AsActor(TESObjectREFR* reference)
{
    return reference->GetFormType() == kActorReference ? static_cast<Actor*>(reference) : nullptr;
}

// src: shared game symbol, WorldToCellCoord.
inline float FloorWorldCoordinate(float value)
{
    const float integral = static_cast<float>(static_cast<int>(value));
    return value - integral >= 0.0f ? integral : integral - 1.0f;
}

inline int WorldToCellCoord(float value)
{
    return static_cast<int>(FloorWorldCoordinate(value)) >> 12;
}

inline unsigned int CellKey(int16_t x, int16_t y)
{
    return (static_cast<uint32_t>(x) << 16) | static_cast<uint16_t>(y);
}

// src: shared game symbol, CreateReferenceAtLocation.
ObjectRefHandle TESDataHandler::CreateReferenceAtLocation(NEW_REFR_DATA& data)
{
    AutoMemContext memoryContext(kReferenceMemoryContext);
    TESObjectREFR* reference = nullptr;
    if (data.cell && !data.cell->IsInterior())
        data.cell = nullptr;

    TESObjectCELL* cell = data.cell;
    if (cell)
        data.worldSpace = nullptr;

    if (data.baseObject && (cell || data.worldSpace)) {
        if (TESWorldSpace* worldSpace = data.worldSpace) {
            const int x = WorldToCellCoord(data.position.x);
            const int y = WorldToCellCoord(data.position.y);
            cell = worldSpace->GetCellFromKey(CellKey(static_cast<int16_t>(x), static_cast<int16_t>(y)));
        }

        bool persistent;
        if (TESObjectREFR* existingReference = data.existingReference) {
            if (!DAT_146a8c8bc.IsRestoringReferences()) {
                TESForm* oldSpace = existingReference->GetSpace();
                if (oldSpace && !AsActor(data.existingReference) && !data.existingReference->GetExtraDataList()->GetStartingWorldOrCell()) {
                    TESForm* newSpace = data.cell ? static_cast<TESForm*>(data.cell) : data.worldSpace;
                    if (oldSpace != newSpace)
                        data.existingReference->GetExtraDataList()->SetStartingWorldOrCellForRef(data.existingReference);
                }
                TESObjectCELL* previousCell = data.existingReference->GetParentCell();
                if (previousCell && cell != previousCell && !data.existingReference->GetPermanentlyPersistent())
                    data.existingReference->AddChange(8);
            }

            persistent = FUN_1403f4da0(data.existingReference);
            data.existingReference->SetRefPersists(false);
            if (TESObjectCELL* previousCell = data.existingReference->GetParentCell())
                previousCell->RemoveReference(data.existingReference);
            reference = data.existingReference;
            if (!reference->GetObjectReference())
                reference->SetObjectReference(data.baseObject);
            if (data.forcePersistent || reference->MustRefPersist(true))
                persistent = true;
        } else {
            switch (data.baseObject->GetFormType()) {
            case kNPC: {
                AutoMemContext actorMemoryContext(kActorMemoryContext);
                if (!data.extraList) {
                    reference = new Actor(true);
                } else {
                    reference = new Actor(data.extraList, true);
                    data.extraList = nullptr;
                }
                data.rotation.x = data.rotation.y = 0.0f;
                break;
            }
            case kProjectile:
                return CreateProjectileAtLocation(data.baseObject, data.position, data.rotation, data.cell, data.worldSpace);
            case kHazard:
                return CreateHazardAtLocation(data.baseObject, data.position, data.cell, data.worldSpace, data.forcePersistent);
            case kExplosion:
                return CreateExplosionAtLocation(data.baseObject, data.position, data.rotation, data.cell, data.worldSpace);
            default:
                if (!data.extraList) {
                    reference = new TESObjectREFR;
                } else {
                    reference = new TESObjectREFR(data.extraList);
                    data.extraList = nullptr;
                }
                break;
            }

            if (data.extraList)
                reference->SetExtra(data.extraList);
            ObjectRefHandleManager::CreateHandle(reference);
            if (data.baseObject == DAT_1459d6f08 && data.portalLinkedRoom)
                reference->GetExtraDataList()->SetPortalLinkedRoomRef(0, ObjectRefHandle(static_cast<uint32_t>(data.portalLinkedRoom)));
            reference->SetObjectReference(data.baseObject);
            if (data.primitive)
                reference->GetExtraDataList()->AddExtra(new ExtraPrimitive(data.primitive));
            if (reference->MustBeVisibleDistant())
                reference->SetVisibleDistant(true);
            persistent = data.forcePersistent || reference->MustRefPersist(true);
            if (data.baseObject->GetFormType() == kLight) {
                reference->SetFireOff(static_cast<TESObjectLIGH*>(data.baseObject)->IsInitiallyOff());
                reference->SetFormFlags(0x100);
            }
        }

        reference->SetLocationOnReference(data.position);
        reference->SetAngleOnReference(data.rotation);
        if (Actor* actor = AsActor(reference)) {
            if (!actor->GetActorBase()->IsCreated() && actor->GetActorBase()->actorData.GetUsesLeveledTemplate(~0u)) {
                actor->SetParentCell(cell);
                actor->GetActorBase()->actorData.CalcTemplateForRef(actor, false);
                actor->SetParentCell(nullptr);
            } else {
                actor->CalculateGuard();
                actor->CalculateMount();
                actor->SetNotShowOnStealthMeter(actor->GetNPC() && actor->GetNPC()->actorData.IgnoresStealthMeter());
            }
            if (actor->ShouldCutNavmesh())
                FUN_140153fa0(actor, true);
            actor->InitMovementController();
        }
        if (reference->GetFormID() >= 0xff000000)
            reference->AddChange(0);
        if (BGSDestructibleObjectForm::IsDestructible(reference->GetObjectReference()))
            reference->SetDestructible(true);
        if (data.instanceExtra) {
            reference->GetExtraDataList()->AddExtra(data.instanceExtra);
        } else {
            const INSTANCE_FILTER* filter = data.instanceFilter;
            BGSMod::Template::Items::CreateInstanceDataForReference(reference, filter, !filter || filter->IsEmpty());
        }
        reference->GetExtraDataList()->CreateInstanceData(reference->GetObjectReference(), true);
        reference->CalcLooseModRank();
        reference->UpdateCachedAttractFormFlag();
        if (data.initScripts)
            reference->InitScripts();
        if (data.initiallyDisabled)
            reference->SetDisabled(true);
        data.OnReferenceCreated(reference);

        if (!cell) {
            reference->Set3D(nullptr, true);
            reference->SetRefPersists(true);
            if (!data.existingReference)
                reference->SetInGameFormFlags(0x40, true);
            data.worldSpace->AddPersistentRef(reference);
            if (!reference->IsLeveledCreature() && FUN_1404011f0(reference))
                reference->InitInventoryIfRequired(false);
        } else {
            if (DAT_145aa4288->IsCellLoaded(cell, false)) {
                TESBoundObject* base = data.baseObject;
                if (base == DAT_1459d6ef0 || base == DAT_1459d6ef8 || base == DAT_1459d6ee8 || base == DAT_1459d6f38 ||
                    base == DAT_1459d6f18 || base == DAT_1459d6f20 || base == DAT_1459d6f30)
                    reference->Set3D(new BSFadeNode, true);
            }
            reference->SetParentCell(cell);
            if (FUN_1404011f0(reference))
                reference->InitInventoryIfRequired(false);
            reference->SetParentCell(nullptr);
            reference->SetDroppedRef(true);
            cell->AddReference(reference, false);
            if (reference->IsSkyStaticRef()) {
                reference->SetSkyStaticRef(true);
                if (!data.existingReference)
                    reference->SetInGameFormFlags(0x40, true);
            } else {
                reference->SetRefPersists(persistent);
                if (persistent && !data.existingReference)
                    reference->SetInGameFormFlags(0x40, true);
            }

            if (NiAVObject* object = reference->Get3D()) {
                object->LocalTranslate() = reference->GetLocation();
                NiMatrix3 orientation;
                object->LocalRotate() = reference->GetOrientation(orientation);
                bhkNPCollisionObject::ResetSim(object, true);
                NiUpdateData update;
                object->Update(update);
                if (Actor* actor = AsActor(reference)) {
                    BGSChangeFlags changes = {0x08000020};
                    if (actor->GetCurrentProcess() && !DAT_145a73360->GetChange(reference, changes))
                        actor->GetCurrentProcess()->Set3DUpdateFlag(kUpdatePlacement3D);
                }
            }
        }

        if (reference->IsFlightAvoidanceArea() && data.worldSpace) {
            reference->SetFormFlags(0x2000);
            reference->SetSkyStaticRef(true);
            data.worldSpace->AddToSky(reference);
        }
        reference->SetStartingPosition(DAT_145c08da0);
        if (Actor* actor = AsActor(reference)) {
            if (!actor->HasEditorLocation())
                actor->SetActorStartingPosition();
            actor->InitMovementController();
        }
    }

    if (!data.existingReference && reference && data.clearCreationFlag)
        reference->ClearFormFlags(0x200000);
    if (data.baseObject == DAT_1459d6fb0 && reference)
        reference->SetTemporary();
    if (reference && reference->GetExtraDataList()->HasExtraData())
        reference->AddChange(0x400);
    return ObjectRefHandleManager::CreateHandle(reference);
}
}   // namespace f4m_1401140b0
#pragma pop_macro("SLOT")
#pragma pop_macro("SLOTS16")
#pragma pop_macro("SLOTS2")
#pragma pop_macro("SLOTS32")
#pragma pop_macro("SLOTS4")
#pragma pop_macro("SLOTS64")
#pragma pop_macro("SLOTS8")

// @f4 0x140114e60
namespace f4m_140114e60 {
class NiPoint3 {
public:
    float x, y, z;
    NiPoint3& operator=(const NiPoint3& p) {
        x = p.x; y = p.y; z = p.z;
        return *this;
    }
};
class TESBoundObject {
public:
    char formData[0x1a];
    unsigned char formType;
};
class BGSProjectile : public TESBoundObject {};
class TESObjectREFR;
class TESObjectCELL;
class TESWorldSpace;
class InstanceData {
public:
    virtual ~InstanceData();
    long refCount;
    void DecRefCount() {
        unsigned remaining = _InterlockedDecrement(&refCount);
        if (remaining == 0)
            delete this;
    }
};
struct WeaponInstance {
    void* object;
    InstanceData* instance;
    ~WeaponInstance() {
        InstanceData* old = instance;
        if (old)
            old->DecRefCount();
    }
};
class ProjectileLaunchData {
public:
    ProjectileLaunchData();
    NiPoint3 origin, contactNormal;
    BGSProjectile* projectileBase;
    TESObjectREFR* shooter;
    class CombatController* shooterCombatController;
    WeaponInstance fromWeapon;
    class TESAmmo* fromAmmo;
    unsigned equipIndex;
    float zAngle, xAngle, yAngle;
    TESObjectREFR* homingTarget;
    TESObjectCELL* parentCell;
    class MagicItem* spell;
    int castingSource;
    class AlchemyItem* poison;
    int area;
    float power, scale, coneOfFireRadiusMult;
    int targetLimb;
    bool alwaysHit, noDamageOutsideCombat, autoAim, useOrigin, deferInitialization, tracer,
         forceConeOfFire, intentionalMiss, allow3D, penetrates, ignoreNearCollisions;
};
extern unsigned DAT_1438cce04;
template<int Bits, int Age> class BSUntypedPointerHandle {
public:
    unsigned value;
    BSUntypedPointerHandle() : value(DAT_1438cce04) {}
};
template<class T, class H = BSUntypedPointerHandle<21,5> > class BSPointerHandle : public H {};
class Projectile {
public:
    static BSPointerHandle<Projectile> Launch(const ProjectileLaunchData&);
};
extern TESObjectCELL* FUN_140066950(TESWorldSpace const*, unsigned);
static inline float FloorToFloat(float value) {
    float t = static_cast<float>(static_cast<int>(value));
    return value - t >= 0.0f ? t : t - 1.0f;
}
class TESDataHandler {
public:
    BSPointerHandle<TESObjectREFR> CreateProjectileAtLocation(TESBoundObject*, const NiPoint3&, const NiPoint3&, TESObjectCELL*, TESWorldSpace*);
};

// src: PC_PDB_2019 0x140114e60
BSPointerHandle<TESObjectREFR> TESDataHandler::CreateProjectileAtLocation(
        TESBoundObject* apObject, const NiPoint3& aLocation, const NiPoint3& aDirection,
        TESObjectCELL* apInterior, TESWorldSpace* apWorld) {
    BSPointerHandle<TESObjectREFR> result;
    if (apObject && apObject->formType == 0x33) {
        TESObjectCELL* cell;
        if (apWorld) {
            short x = static_cast<short>(static_cast<int>(FloorToFloat(aLocation.x)) >> 12);
            short y = static_cast<short>(static_cast<int>(FloorToFloat(aLocation.y)) >> 12);
            cell = FUN_140066950(apWorld, (static_cast<unsigned>(x) << 16) | static_cast<unsigned short>(y));
        } else {
            cell = apInterior;
        }
        if (cell) {
            ProjectileLaunchData data;
            data.origin = aLocation;
            data.projectileBase = static_cast<BGSProjectile*>(apObject);
            data.xAngle = aDirection.x;
            data.zAngle = aDirection.z;
            data.parentCell = cell;
            result.value = Projectile::Launch(data).value;
        }
    }
    return result;
}
}   // namespace f4m_140114e60
