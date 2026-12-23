// src/f4staging/f4blk_140370000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"

// @f4 0x14037a020
namespace f4m_14037a020 {
struct Member38
{
	char data[0x38];
};

struct Member70
{
	char data[0x38];
};

struct Membera8
{
	char data[0x38];
};

struct Membere0
{
	char data[0x38];
};

struct Member118
{
	char data[0x38];
};

struct Member150
{
	char data[0x38];
};

struct Member188
{
	char data[0x38];
};

struct Member1c0
{
	char data[0x38];
};

struct Member1f8
{
	char data[0x38];
};

struct Member230
{
	char data[0x38];
};

struct Member268
{
	char data[0x38];
};

struct Member2a0
{
	char data[0x8];
};

struct Object
{
	char pad00[0x38];
	Member38 k38;
	Member70 k70;
	Membera8 ka8;
	Membere0 ke0;
	Member118 k118;
	Member150 k150;
	Member188 k188;
	Member1c0 k1c0;
	Member1f8 k1f8;
	Member230 k230;
	Member268 k268;
	Member2a0 k2a0;
};
void FUN_1403799e0(void* apThis);

void FUN_14037a020(Object* apThis)
{
	FUN_1403799e0(&apThis->k2a0);
	FUN_1403799e0(&apThis->k268);
	FUN_1403799e0(&apThis->k230);
	FUN_1403799e0(&apThis->k1f8);
	FUN_1403799e0(&apThis->k1c0);
	FUN_1403799e0(&apThis->k188);
	FUN_1403799e0(&apThis->k150);
	FUN_1403799e0(&apThis->k118);
	FUN_1403799e0(&apThis->ke0);
	FUN_1403799e0(&apThis->ka8);
	FUN_1403799e0(&apThis->k70);
	FUN_1403799e0(&apThis->k38);
	FUN_1403799e0(apThis);
}
}   // namespace f4m_14037a020

// @f4 0x14037a170
namespace f4m_14037a170 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void* DAT_1459d64c8;

void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_14037a020(void*);

void FUN_14037a170()
{
    void* value = DAT_1459d64c8;
    if (value != 0) {
        FUN_14037a020(value);
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, value, 0);
    }
    DAT_1459d64c8 = 0;
}
}   // namespace f4m_14037a170

// @f4 0x14037a1d0
namespace f4m_14037a1d0 {
// Per-thread marker naming the kind of object currently being authored.
extern __declspec(thread) int DAT_146a8c9c0;

class TESObjectREFR;

// src: PDB 1.10.155
struct NiPoint3A
{
    float x, y, z, w;
};

// src: PDB 1.10.155
struct OBJ_REFR
{
    NiPoint3A angle;                 // 0x00
    NiPoint3A location;              // 0x10
    TESObjectREFR* pObjectReference; // 0x20
};

// The form vtable, base component slots.  src: CommonLibF4
class BaseFormComponent_14037a1d0
{
public:
    virtual ~BaseFormComponent_14037a1d0();
    virtual uint32_t GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void CopyComponent(BaseFormComponent_14037a1d0* apCopy, void* apOwner);
    virtual void CopyComponent(BaseFormComponent_14037a1d0* apCopy);
};

// The in-game flags of a form; bit 0x20 marks a reference the collection tracks as an
// attraction.  src: PDB 1.10.155 (16-bit flags member at 0x18)
union InGameFormFlags_14037a1d0
{
    uint16_t flags;
    struct
    {
        unsigned char unk00 : 5;
        unsigned char bAttraction : 1; // 0x20
        unsigned char unk01 : 2;
    };
};

// src: PDB 1.10.155, slot order src: CommonLibF4
class TESForm : public BaseFormComponent_14037a1d0
{
public:
    virtual void InitializeData();
    virtual void ClearData();
    virtual bool Load();
    virtual bool LoadPartial();
    virtual bool LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange();
    virtual void RemoveChange();
    virtual bool FindInFileFast();
    virtual bool CheckSaveGame();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void InitLoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void InitItemImpl();
    virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType();
    virtual void GetFormDetailedString();
    virtual bool GetKnown();
    virtual bool GetRandomAnim();
    virtual bool GetPlayable();
    virtual bool IsHeadingMarker();
    virtual bool IsHeadtrackMarker();

    // members
    void* pSourceFiles;        // 0x08
    uint32_t iFormFlags;       // 0x10
    uint32_t iFormID;          // 0x14
    InGameFormFlags_14037a1d0 sInGameFormFlags; // 0x18
    uint8_t cFormType;                          // 0x1A
};

// src: PDB 1.10.155
class TESObjectREFR : public TESForm
{
public:
    uint8_t pad0[0xa0]; // 0x20
    OBJ_REFR data;      // 0xc0
};

// One collection of loaded references.  src: PDB 1.10.155
struct LoadedReferenceMap
{
    uint8_t pad0[0x38];
};

// src: PDB 1.10.155
struct BGSLoadedReferenceCollection
{
    LoadedReferenceMap ItemsMap;             // 0x000
    LoadedReferenceMap WeaponsMap;           // 0x038
    LoadedReferenceMap AmmoMap;              // 0x070
    LoadedReferenceMap ContainersMap;        // 0x0a8
    LoadedReferenceMap ActorsMap;            // 0x0e0
    LoadedReferenceMap AttractionMap;        // 0x118
    LoadedReferenceMap TeleportDoorMap;      // 0x150
    LoadedReferenceMap FurnitureMap;         // 0x188
    LoadedReferenceMap IdleMarkerMap;        // 0x1c0
    LoadedReferenceMap MovableStaticsMap;    // 0x1f8
    LoadedReferenceMap HeadtrackTargetsMap;  // 0x230
    LoadedReferenceMap PoweredItemsMap;      // 0x268
    LoadedReferenceMap DestructibleObjectsMap; // 0x2a0

    void AddReference(TESObjectREFR* apRef);
};

// src: PC_PDB_2019 0x14014f1f0 TESContainer::ContainerCanHoldType
bool FUN_14014f1f0(uint32_t aFormType);
// src: PC_PDB_2019 0x140379a70 LoadedReferenceMap::AddReference
void FUN_140379a70(LoadedReferenceMap* apMap, TESObjectREFR* apRef);
// src: PC_PDB_2019 0x14037a440 BGSLoadedReferenceCollection::GetFormTypeMap
LoadedReferenceMap* FUN_14037a440(BGSLoadedReferenceCollection* self, uint32_t aFormType);
// src: PC_PDB_2019 0x14037a9a0 IsPoweredItem
bool FUN_14037a9a0(TESObjectREFR* apRef);
// src: PC_PDB_2019 0x14047fc20 TESObjectREFR::GetTeleport
void* FUN_14047fc20(TESObjectREFR* apRef);

// Saves the thread's object marker and sets the reference marker for the scope.
struct MarkerScope
{
    int saved;
    MarkerScope() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = 0x56; }
};

// src: PC_PDB_2019 0x14037a1d0
void BGSLoadedReferenceCollection::AddReference(TESObjectREFR* apRef)
{
    MarkerScope marker;

    uint32_t cFormType = apRef->data.pObjectReference->cFormType;

    if (FUN_14014f1f0(cFormType))
        FUN_140379a70(&ItemsMap, apRef);

    LoadedReferenceMap* formTypeMap = FUN_14037a440(this, cFormType);
    if (formTypeMap != nullptr)
        FUN_140379a70(formTypeMap, apRef);

    if (cFormType == 0x20) // kDOOR
    {
        if (FUN_14047fc20(apRef) != nullptr)
            FUN_140379a70(&TeleportDoorMap, apRef);
    }
    else if (cFormType == 0x26) // kMSTT
    {
        FUN_140379a70(&MovableStaticsMap, apRef);
    }

    TESObjectREFR* pActor = apRef->cFormType == 0x41 ? apRef : nullptr; // kACHR
    unsigned char inGameFlags = (unsigned char)(apRef->sInGameFormFlags.flags >> 5);
    if (pActor == nullptr && (inGameFlags & 1) != 0)
        FUN_140379a70(&AttractionMap, apRef);

    if (apRef->data.pObjectReference->IsHeadtrackMarker())
        FUN_140379a70(&HeadtrackTargetsMap, apRef);

    if (FUN_14037a9a0(apRef))
        FUN_140379a70(&PoweredItemsMap, apRef);

    if (((apRef->iFormFlags >> 24) & 1) != 0)
        FUN_140379a70(&DestructibleObjectsMap, apRef);

    DAT_146a8c9c0 = marker.saved;
}
}   // namespace f4m_14037a1d0

// @f4 0x14037a320
namespace f4m_14037a320 {
// addr: 0x14037a320
// src: reasoned from PC_PDB_2019 0x14037a320

// The form-type discriminator carried by a form at offset 0x1a.
enum ENUM_FORM_ID_14037a320 : int
{
    kFormType_Door = 0x20,
    kFormType_MovableStatic = 0x26,
    kFormType_Activator = 0x41,
};

class TESObjectREFR_14037a320;
class DoorTeleportData_14037a320;
struct TESForm_14037a320;

// The slots the collection reaches through the base object's vtable.
struct TESFormVTable_14037a320
{
    void* reserved[31];
    bool (*isHeadtrackTarget)(TESForm_14037a320* self);
};

struct TESForm_14037a320
{
    TESFormVTable_14037a320* vtable;      // 0x00
    char pad08[0x13 - 0x08];
    uint8_t flags13;            // 0x13
    char pad14[0x18 - 0x14];
    uint16_t flags18raw;        // 0x18
    uint8_t formType;           // 0x1a
    bool HasAttraction() const { return ((flags18raw >> 5) & 1) != 0; }
    char pad1b[0xc0 - 0x1b];
};

struct OBJ_REFR_14037a320
{
    char pad0[0x20];
    TESForm_14037a320* object;            // 0x20 (absolute 0xe0 in the reference)
};

class TESObjectREFR_14037a320
{
public:
    TESForm_14037a320 base;
    OBJ_REFR_14037a320 data;
    char padF0[0x100 - 0xf0];

};

class DoorTeleportData_14037a320
{
public:
    char opaque;
};

class TESContainer_14037a320
{
public:
    char opaque;
};

class LoadedReferenceMap_14037a320
{
public:
    char entries[56];
};

class BGSLoadedReferenceCollection_14037a320
{
public:
    LoadedReferenceMap_14037a320 ItemsMap;
    LoadedReferenceMap_14037a320 WeaponsMap;
    LoadedReferenceMap_14037a320 AmmoMap;
    LoadedReferenceMap_14037a320 ContainersMap;
    LoadedReferenceMap_14037a320 ActorsMap;
    LoadedReferenceMap_14037a320 AttractionMap;
    LoadedReferenceMap_14037a320 TeleportDoorMap;
    LoadedReferenceMap_14037a320 FurnitureMap;
    LoadedReferenceMap_14037a320 IdleMarkerMap;
    LoadedReferenceMap_14037a320 MovableStaticsMap;
    LoadedReferenceMap_14037a320 HeadtrackTargetsMap;
    LoadedReferenceMap_14037a320 PoweredItemsMap;
    LoadedReferenceMap_14037a320 DestructibleObjectsMap;

    void FUN_14037a320(TESObjectREFR_14037a320* apRef);
};

bool FUN_14014f1f0(ENUM_FORM_ID_14037a320 type);
bool FUN_140379b50(LoadedReferenceMap_14037a320* map, TESObjectREFR_14037a320* ref);
LoadedReferenceMap_14037a320* FUN_14037a440(BGSLoadedReferenceCollection_14037a320* self, ENUM_FORM_ID_14037a320 type);
DoorTeleportData_14037a320* FUN_14047fc20(const TESObjectREFR_14037a320* ref);
bool FUN_14037a9a0(TESObjectREFR_14037a320* apRef);

// src: PC_PDB_2019 0x14037a320
void BGSLoadedReferenceCollection_14037a320::FUN_14037a320(TESObjectREFR_14037a320* apRef)
{
    ENUM_FORM_ID_14037a320 formType = static_cast<ENUM_FORM_ID_14037a320>(apRef->data.object->formType);

    if (FUN_14014f1f0(formType))
        FUN_140379b50(&ItemsMap, apRef);

    if (LoadedReferenceMap_14037a320* map = FUN_14037a440(this, formType))
        FUN_140379b50(map, apRef);

    if (formType == kFormType_Door)
    {
        if (FUN_14047fc20(apRef))
            FUN_140379b50(&TeleportDoorMap, apRef);
    }
    else if (formType == kFormType_MovableStatic)
    {
        FUN_140379b50(&MovableStaticsMap, apRef);
    }

    if (apRef->base.HasAttraction() &&
        !(apRef->base.formType == kFormType_Activator ? apRef : nullptr))
        FUN_140379b50(&AttractionMap, apRef);

    if (apRef->data.object->vtable->isHeadtrackTarget(apRef->data.object))
        FUN_140379b50(&HeadtrackTargetsMap, apRef);

    if (FUN_14037a9a0(apRef))
        FUN_140379b50(&PoweredItemsMap, apRef);

    if (apRef->base.flags13 & 1)
        FUN_140379b50(&DestructibleObjectsMap, apRef);
}
}   // namespace f4m_14037a320

// @f4 0x14037a440
namespace f4m_14037a440 {
void* FUN_14037a440(char* self, int32_t idx) {
    void* res = 0;
    switch (idx) {
    case 44:
        res = self + 0x70;
        break;
    case 43:
        res = self + 0x38;
        break;
    case 45:
        res = self + 0xe0;
        break;
    case 31:
        res = self + 0xa8;
        break;
    case 42:
    case 55:
        res = self + 0x188;
        break;
    case 49:
        res = self + 0x1c0;
        break;
    case 38:
        res = self + 0x1f8;
        break;
    }
    return res;
}
}   // namespace f4m_14037a440

// @f4 0x14037a860
namespace f4m_14037a860 {
// src: PC_PDB_2019 0x14037a860

class TESObjectREFR;

typedef bool (*BGSEnumRefFunc)(TESObjectREFR* apRef, __int64 aiData);

class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();

private:
    uint64_t m_uiState[2];
};

// One of the collection's per-kind tables: the lock that guards it and the
// scatter table that holds the references of that kind. Enumerating is const,
// so the lock and the table stay writable from a const collection.
class LoadedReferenceMap
{
public:
    mutable BSReadWriteLock Lock;   // 0x00
    mutable uint8_t Table[40];      // 0x10
};

class BGSLoadedReferenceCollection
{
public:
    void EnumTeleportDoorsCloseToPoint(NiPoint3 const& aPoint1, float afRadius1, NiPoint3 const& aPoint2, float afRadius2, BGSEnumRefFunc apfnEnumFunc, __int64 aiEnumData) const;

    LoadedReferenceMap ItemsMap;          // 0x000
    LoadedReferenceMap WeaponsMap;        // 0x038
    LoadedReferenceMap AmmoMap;           // 0x070
    LoadedReferenceMap ContainersMap;     // 0x0a8
    LoadedReferenceMap ActorsMap;         // 0x0e0
    LoadedReferenceMap AttractionMap;     // 0x118
    LoadedReferenceMap TeleportDoorMap;   // 0x150
};

namespace
{
    // Passed to the scatter table's enumeration: the two points and radii to test
    // against, plus the caller's callback and its data.
    struct RunEnumRefsFunc
    {
        NiPoint3 const* pPoint1;      // 0x00
        float fRadius1;               // 0x08
        NiPoint3 const* pPoint2;      // 0x10
        float fRadius2;               // 0x18
        BGSEnumRefFunc pfnEnumFunc;   // 0x20
        __int64 iEnumData;            // 0x28
    };
}

void FUN_14037b900(void* apTable, void const* apFunc);

void BGSLoadedReferenceCollection::EnumTeleportDoorsCloseToPoint(NiPoint3 const& aPoint1, float afRadius1, NiPoint3 const& aPoint2, float afRadius2, BGSEnumRefFunc apfnEnumFunc, __int64 aiEnumData) const
{
    LoadedReferenceMap const* pMap = &TeleportDoorMap;
    BSReadWriteLock* pLock = &pMap->Lock;

    {
        RunEnumRefsFunc func;
        func.pPoint1 = &aPoint1;
        func.fRadius1 = afRadius1;
        func.pPoint2 = &aPoint2;
        func.fRadius2 = afRadius2;
        func.pfnEnumFunc = apfnEnumFunc;
        func.iEnumData = aiEnumData;

        pLock->LockForRead();

        FUN_14037b900(&pMap->Table, &func);
    }

    if (!pLock)
        return;

    pLock->UnlockRead();
}
}   // namespace f4m_14037a860

// @f4 0x14037a8e0
namespace f4m_14037a8e0 {
// addr: 0x14037a8e0
// src: modding community (BGSLoadedReferenceCollection, BSReadWriteLock)

struct BSReadWriteLock14037a8e0
{
    uint32_t writerThread;
    uint32_t lockCount;
};

struct NiPoint314037a8e0
{
    float x;
    float y;
    float z;
};

struct CloseToPointVisitor14037a8e0
{
    const NiPoint314037a8e0* point;
    float radius;
    bool (*callback)(void*, int64_t);
    int64_t userData;
};

struct LockedReferenceMap14037a8e0
{
    BSReadWriteLock14037a8e0 lock;
    char pad08[0x08];
    char map[1];
};

struct BGSLoadedReferenceCollection14037a8e0
{
    char pad000[0x1c0];
    LockedReferenceMap14037a8e0 idleMarkers;
};

void FUN_141b10930(BSReadWriteLock14037a8e0* lock);
void FUN_141b10bf0(BSReadWriteLock14037a8e0* lock);
void FUN_14037b9b0(void* map, const CloseToPointVisitor14037a8e0& visitor);

// Enumerates idle markers near a point while holding the idle marker map's read lock.
void FUN_14037a8e0(
    const BGSLoadedReferenceCollection14037a8e0* self,
    const NiPoint314037a8e0& point,
    float radius,
    bool (*callback)(void*, int64_t),
    int64_t userData)
{
    LockedReferenceMap14037a8e0* locked = const_cast<LockedReferenceMap14037a8e0*>(&self->idleMarkers);
    BSReadWriteLock14037a8e0* lock = &locked->lock;
    {
        CloseToPointVisitor14037a8e0 visitor = { &point, radius, callback, userData };
        FUN_141b10930(lock);
        FUN_14037b9b0(locked->map, visitor);
    }
    if (lock)
        FUN_141b10bf0(lock);
}
}   // namespace f4m_14037a8e0

// @f4 0x14037a940
namespace f4m_14037a940 {
// addr: 0x14037a940
// src: modding community (BGSLoadedReferenceCollection, BSReadWriteLock)

struct BSReadWriteLock14037a940
{
    uint32_t writerThread;
    uint32_t lockCount;
};

struct NiPoint314037a940
{
    float x;
    float y;
    float z;
};

struct CloseToPointVisitor14037a940
{
    const NiPoint314037a940* point;
    float radius;
    bool (*callback)(void*, int64_t);
    int64_t userData;
};

struct LockedReferenceMap14037a940
{
    BSReadWriteLock14037a940 lock;
    char pad08[0x08];
    char map[1];
};

struct BGSLoadedReferenceCollection14037a940
{
    char pad000[0x188];
    LockedReferenceMap14037a940 furniture;
};

void FUN_141b10930(BSReadWriteLock14037a940* lock);
void FUN_141b10bf0(BSReadWriteLock14037a940* lock);
void FUN_14037b9b0(void* map, const CloseToPointVisitor14037a940& visitor);

// Enumerates furniture near a point while holding the furniture map's read lock.
void FUN_14037a940(
    const BGSLoadedReferenceCollection14037a940* self,
    const NiPoint314037a940& point,
    float radius,
    bool (*callback)(void*, int64_t),
    int64_t userData)
{
    LockedReferenceMap14037a940* locked = const_cast<LockedReferenceMap14037a940*>(&self->furniture);
    BSReadWriteLock14037a940* lock = &locked->lock;
    {
        CloseToPointVisitor14037a940 visitor = { &point, radius, callback, userData };
        FUN_141b10930(lock);
        FUN_14037b9b0(locked->map, visitor);
    }
    if (lock)
        FUN_141b10bf0(lock);
}
}   // namespace f4m_14037a940

// @f4 0x14037a9a0
namespace f4m_14037a9a0 {
// addr: 0x14037a9a0
// src: reasoned

class Base14037a9a0
{
};

class ActorValue : public Base14037a9a0
{
public:
    char pad[0x340];
    void* a340;
    void* a348;
    void* a350;
};

template <class T>
class BSTSingletonImplicit : public Base14037a9a0
{
public:
    static T& QInstance();
};

class Sub14037a9a0 : public Base14037a9a0
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual float Query(void* key);
};

class TESObjectREFR : public Base14037a9a0
{
public:
    char pad[0x58];
    Sub14037a9a0 sub58;
    bool IsSpline() const;
};

namespace PowerUtils { bool ItemCanBePowered(const TESObjectREFR& r); }

bool FUN_14037a9a0(TESObjectREFR* r)
{
    auto has = [](Sub14037a9a0* s, void* key) { return s->Query(key) > 0.0f; };
    if (PowerUtils::ItemCanBePowered(*r) || r->IsSpline())
        return true;
    if (has(&r->sub58, BSTSingletonImplicit<ActorValue>::QInstance().a340)
        || has(&r->sub58, BSTSingletonImplicit<ActorValue>::QInstance().a348)
        || has(&r->sub58, BSTSingletonImplicit<ActorValue>::QInstance().a350))
        return true;
    return false;
}
}   // namespace f4m_14037a9a0

// @f4 0x14037aa70
namespace f4m_14037aa70 {
struct SubObject_14037aa70
{
    uint8_t unk00[0x14];
    uint32_t count;
    float factor;
    uint8_t unk1c[4];
    uint8_t target[0x20];
};

struct Context_14037aa70
{
    uint8_t* flag;
    SubObject_14037aa70* sub;
    void** ref;
};

struct Source_14037aa70
{
    uint8_t unk00[0x18];
    void* handle;
};

struct Workspace_14037aa70
{
    uint8_t unk00[0x10];
};

void* FUN_14008a430(void* handle);
void* FUN_1402f7b50(Workspace_14037aa70* workspace, void* ptr, void* value);
void FUN_14037b140(void* target, uint32_t* count, void* computed, float factor);

int FUN_14037aa70(Context_14037aa70* context, Source_14037aa70* source)
{
    void* found = FUN_14008a430(source->handle);

    if (found != 0 || *context->flag == 0)
    {
        void* ptr = *context->ref;
        SubObject_14037aa70* sub = context->sub;
        uint32_t count = sub->count;
        Workspace_14037aa70 workspace;
        void* computed = FUN_1402f7b50(&workspace, ptr, found);
        FUN_14037b140(&context->sub->target, &count, computed, sub->factor);
    }

    if (*context->flag == 0 && found != 0)
        *context->flag = 0;
    else
        *context->flag = 1;

    return 1;
}
}   // namespace f4m_14037aa70

// @f4 0x14037ab10
namespace f4m_14037ab10 {
struct Record { void* f00; void* f08; void* f10; uint16_t f18; uint8_t type; };
struct Owner {
    void* field00;
    void* field08;
    void* field10;
    void* field18;
    void* field20;
    void* field28;
    void* field30;
    void* field38;
    void* field40;
    void* field48;
    void* field50;
    void* field58;
    void* field60;
    void* field68;
    void* field70;
    void* field78;
    void* field80;
    void* field88;
    void* field90;
    void* field98;
    void* fieldA0;
    void* fieldA8;
    void* fieldB0;
    void* fieldB8;
    void* fieldC0;
    void* fieldC8;
    void* fieldD0;
    void* fieldD8;
    void* fieldE0;
    void* fieldE8;
    void* fieldF0;
    void* fieldF8;
    void* object;
};
bool FUN_14008b100(void*);
bool FUN_14047f770(Owner*, Record*, bool, bool);
bool FUN_14037ab10(Owner* owner, Record* record)
{
    if (record) {
        Record* selected = record->type == 0x41 ? record : 0;
        if (selected && !FUN_14008b100(owner->object)) {
            if (!FUN_14047f770(owner, selected, true, false))
                return false;
        }
    }
    return true;
}
}   // namespace f4m_14037ab10

// @f4 0x14037ae70
namespace f4m_14037ae70 {
extern void* DAT_1438ccfd0;

void FUN_140006a20(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_14037ae70(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006a20(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14037ae70

// @f4 0x14037aef0
namespace f4m_14037aef0 {
extern void* DAT_1438ccfd8;

void FUN_140006840(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_14037aef0(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006840(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14037aef0

// @f4 0x14037af80
namespace f4m_14037af80 {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* DAT_1438ccfd0;

void FUN_1400041b0(DispatchSink* sink, Record* record);

bool FUN_14037af80(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1438ccfd0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_1400041b0(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_14037af80

// @f4 0x14037afd0
namespace f4m_14037afd0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14037afd0(ManagedObject* const& object)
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
}   // namespace f4m_14037afd0
