// src/f4staging/f4blk_1409b0000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "NiPoint3.h"
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"
#include "TESForm.h"

// @f4 0x1409b4000
namespace f4m_1409b4000 {
struct Actor;  // src: PDB 1.10.155

// BSTArray<BSPointerHandle<Actor>, BSTArrayHeapAllocator>, the candidate partner list.
struct PartnerArray;  // src: reasoned

// CombatTacticalUtilities::FindPartner  // src: PDB 1.10.155
extern "C" bool FUN_1409b5e40(Actor* arActor, float range, uint32_t flags, PartnerArray* arPartnerArray);

// Packed movement request: the high word carries the search range, bits 32/33 the partner options.
struct CombatRequestFlags
{
    int64_t Flags;
};

// CombatSharedPath::FindPartner  // src: PDB 1.10.155
extern "C" bool FUN_1409b4000(Actor* arActor, CombatRequestFlags aParameters, PartnerArray* arPartnerArray)
{
    const float range = static_cast<float>(static_cast<unsigned int>((aParameters.Flags >> 48) & 0xFFFF));
    const uint32_t lowOption = static_cast<uint32_t>((static_cast<uint64_t>(aParameters.Flags) >> 32) & 1) * 2;
    const uint32_t highOption = static_cast<uint32_t>((static_cast<uint64_t>(aParameters.Flags) >> 33) & 1);
    const uint32_t options = (2 * (lowOption | highOption)) | 1;
    return FUN_1409b5e40(arActor, range, options, arPartnerArray);
}
}   // namespace f4m_1409b4000

// @f4 0x1409b40f0
namespace f4m_1409b40f0 {
class BSPathingLockData;
struct BSTSmartPointerIntrusiveRefCount {};
template <class T, class RefCount> class BSTSmartPointer {
public:
    T *pObject;
};

class BSPathingLocation {
public:
    BSPathingLocation &operator=(const BSPathingLocation &arLoc);
    char pad00[0x2b];
    unsigned char uiClientData;
    char pad2c[4];
};

struct BSPathingStart {
    BSPathingLocation Location;
    float Tangent;
};

struct BSPathingActorAttributes {
    float fRadius;
    float fHeight;
    float fFloatHeight;
    char pad0c[4];
    BSTSmartPointer<BSPathingLockData, BSTSmartPointerIntrusiveRefCount> spLockData;
    char pad18[8];
};

class BSPathingRequest {
public:
    virtual ~BSPathingRequest();
    long refCount;
    char pad0c[4];
    BSPathingStart Start;
    char padGoal[0xc0 - 0x48];
    BSPathingActorAttributes ActorAttributes;
    char padAvoidance[0x140 - 0xe0];
    void SetActorAvoidanceParametersIgnoreOneActor(unsigned int aiActorID);
    void SetActorLockData(const BSTSmartPointer<BSPathingLockData, BSTSmartPointerIntrusiveRefCount> &aspLockData);
};

class CombatPathingSearchArea;
class CombatPathingRequest : public BSPathingRequest {
public:
    char pad140[0x10];
    float fSearchDistance;
    char pad154[4];
    const CombatPathingSearchArea *pSearchArea;
    void AddSearchArea(const CombatPathingSearchArea *apSearchArea, unsigned short ausSearchAreaID);
};

class CombatArea {
public:
    static unsigned short GetShapeID();
};

class TESForm {
public:
    virtual ~TESForm();
    char pad08[0x14 - 8];
    unsigned int formID;
};
class Actor : public TESForm {};

class CombatPath {
public:
    virtual ~CombatPath();
    virtual void DeleteThis();
    long refCount;
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual CombatPathingRequest *GetRequest();
};

template <class T> class CombatFlagsT {
public:
    template <class F>
    CombatFlagsT(const F &arFlags) : Flags(arFlags.iFlags) {}
    T Flags;
};
struct CombatPathFlag {
    CombatPathFlag(__int64 aiFlags) : iFlags(aiFlags) {}
    __int64 iFlags;
};

class CombatPathUtilities {
public:
    static CombatPath *CreatePath(Actor *apActor, const BSPathingLocation &arLocation, float afRadius,
                                  CombatFlagsT<__int64> aParameters);
};

namespace CombatSharedPath {
CombatPath *CreatePartnerPath(const Actor &arActor, Actor &arPartner, const CombatPathingRequest &arRequest,
                              const BSPathingLocation &arStart, const BSPathingLocation &arDestination,
                              float afSearchDistance);
}

static __forceinline void AssignLocation(BSPathingLocation &arDst, const BSPathingLocation &arSrc) {
    unsigned char uiClientData = arDst.uiClientData;
    arDst = arSrc;
    arDst.uiClientData = uiClientData;
}

// src: PC_PDB_2019 0x1409b40f0
CombatPath *CombatSharedPath::CreatePartnerPath(const Actor &arActor, Actor &arPartner,
                                                const CombatPathingRequest &arRequest,
                                                const BSPathingLocation &arStart,
                                                const BSPathingLocation &arDestination, float afSearchDistance) {
    CombatPath *pPath = CombatPathUtilities::CreatePath(&arPartner, arDestination, -1.0f, CombatPathFlag(0x400415));
    AssignLocation(pPath->GetRequest()->Start.Location, arStart);
    float fRadius = arRequest.ActorAttributes.fRadius;
    float fPathRadius = pPath->GetRequest()->ActorAttributes.fRadius;
    pPath->GetRequest()->ActorAttributes.fRadius = fPathRadius > fRadius ? fPathRadius : fRadius;
    unsigned int uiActorID = arActor.formID;
    pPath->GetRequest()->SetActorAvoidanceParametersIgnoreOneActor(uiActorID);
    pPath->GetRequest()->SetActorLockData(arRequest.ActorAttributes.spLockData);
    pPath->GetRequest()->fSearchDistance = afSearchDistance;
    const CombatPathingSearchArea *pSearchArea = arRequest.pSearchArea;
    unsigned short usShapeID = CombatArea::GetShapeID();
    pPath->GetRequest()->AddSearchArea(pSearchArea, usShapeID);
    return pPath;
}
}   // namespace f4m_1409b40f0

// @f4 0x1409b4350
namespace f4m_1409b4350 {
class Actor;
template <unsigned A, unsigned B> class BSUntypedPointerHandle
{
public:
    uint32_t id;
};

template <class T, class Base>
class BSPointerHandle : public Base
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& o) { this->id = o.id; }
    BSPointerHandle& operator=(const BSPointerHandle& o) { this->id = o.id; return *this; }
};

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;
extern const ActorHandle DAT_1438cce04;    // invalid handle

struct HandleArray_1409b4350
{
    ActorHandle* data;      // allocator data
    uint32_t capacity;
    uint32_t pad;
    uint32_t size;
    const ActorHandle& First() const { return size ? data[0] : DAT_1438cce04; }
    ActorHandle FirstValue() const { return size ? data[0] : DAT_1438cce04; }
};

class CombatPath
{
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18();
    virtual unsigned int GetObjectClassType() const;
    char pad08[0x68 - 8];
    HandleArray_1409b4350 partners;     // 0x68
};

class CombatCoveredPath : public CombatPath
{
public:
    char pad80[0xa0 - 0x80];
    HandleArray_1409b4350 coveredPartners;   // 0xa0
};

template <class P>
class CombatSharedPathT
{
public:
    static unsigned int GetClassType();
};

namespace CombatSharedPath {
ActorHandle GetPartner(const CombatPath& arPath);
}

// src: PC_PDB_2019 0x1409b4350
ActorHandle CombatSharedPath::GetPartner(const CombatPath& arPath)
{
    return arPath.GetObjectClassType() == CombatSharedPathT<CombatPath>::GetClassType() ? arPath.partners.First()
        : (arPath.GetObjectClassType() == CombatSharedPathT<CombatCoveredPath>::GetClassType() ? static_cast<const CombatCoveredPath&>(arPath).coveredPartners.FirstValue() : ActorHandle(DAT_1438cce04));
}
}   // namespace f4m_1409b4350

// @f4 0x1409b4440
namespace f4m_1409b4440 {
struct Node_1409b4440
{
    uint8_t unk00;
    uint8_t unk01;
    uint8_t type;
    uint8_t flags;
};

typedef bool (*MatchFunc)(Node_1409b4440* a_node, Node_1409b4440* a_other);

extern MatchFunc** DAT_145a5cf50;

struct NodeRef_1409b4440
{
    Node_1409b4440* node;
};

uint32_t FUN_1409b4440(NodeRef_1409b4440* a_this, Node_1409b4440* a_node)
{
    if ((a_node->flags & 0x80) ||
        DAT_145a5cf50[a_node->type][a_this->node->type](a_node, a_this->node) != (bool)(a_node->flags & 1))
    {
        return 1;
    }
    return 0;
}
}   // namespace f4m_1409b4440

// @f4 0x1409b44b0
namespace f4m_1409b44b0 {
struct CombatCondition
{
    uint16_t value;
    uint8_t type;
    uint8_t flags;
};

struct CombatConditionInput
{
    const CombatCondition* condition;
};

typedef bool (*CompareCondition)(const CombatCondition* actual, const CombatCondition* expected);
extern CompareCondition** DAT_145a5cf50;

int FUN_1409b44b0(const CombatConditionInput* input, const CombatCondition* condition)
{
    const uint8_t unconditional = 0x80;
    const uint8_t expectedResult = 1;
    if (!(condition->flags & unconditional))
    {
        const CombatCondition* expected = input->condition;
        const size_t expectedType = expected->type;
        const size_t type = condition->type;
        CompareCondition* comparisons = DAT_145a5cf50[type];
        if (comparisons[expectedType](condition, expected) == (condition->flags & expectedResult))
            return 0;
    }

    return 1;
}
}   // namespace f4m_1409b44b0

// @f4 0x1409b4520
namespace f4m_1409b4520 {
// src: reasoned name. A collision pair handler (the dispatch tables hold one per pair of shape types).
typedef void (*CollisionPairHandler)();

extern CollisionPairHandler** DAT_145a5cf50;  // a collision pair dispatch table, indexed by the two shape types

// src: reasoned name. The head of a collision shape: its type index at +2 and flags at +3.
struct CollisionShapeHeader {
    uint16_t unk00;  // 00
    uint8_t type;    // 02
    uint8_t flags;   // 03
};

// src: reasoned name. A query holding the shape tested against.
struct CollisionPairQuery {
    CollisionShapeHeader* other;  // 00
};

// Looks up the pair handler for the two shape types and asks it about the pair.
inline bool Handle_145a5cf50(CollisionShapeHeader* shape, CollisionShapeHeader* other)
{
    return reinterpret_cast<bool (*)(CollisionShapeHeader*, CollisionShapeHeader*)>(
        DAT_145a5cf50[shape->type][other->type])(shape, other);
}

// src: reasoned name (one instance of a collision filter template). 1 unless the shape takes part (flag 0x80) and the pair handler disagrees with its expected answer (flag bit 0).
uint32_t FUN_1409b4520(CollisionPairQuery* query, CollisionShapeHeader* shape)
{
    if (shape->flags & 0x80) {
        if (Handle_145a5cf50(shape, query->other) != (shape->flags & 1)) {
            return 0;
        }
    }
    return 1;
}
}   // namespace f4m_1409b4520

// @f4 0x1409b4590
namespace f4m_1409b4590 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1438ccfd8;  // the host singleton

void FUN_140006840(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool FUN_1409b4590(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        FUN_140006840(DAT_1438ccfd8->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_1409b4590

// @f4 0x1409b4610
namespace f4m_1409b4610 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1438ccfd0;  // the host singleton

void FUN_140006a20(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool FUN_1409b4610(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        FUN_140006a20(DAT_1438ccfd0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_1409b4610

// @f4 0x1409b46a0
namespace f4m_1409b46a0 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_1409b46a0(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1409b46a0

// @f4 0x1409b46c0
namespace f4m_1409b46c0 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool FUN_1409b46c0(void* object) {
    FUN_140004050(DAT_1438ccfd8, object);
    return true;
}
}   // namespace f4m_1409b46c0

// @f4 0x1409b4710
namespace f4m_1409b4710 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1409b4710(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1409b4710

// @f4 0x1409b4760
namespace f4m_1409b4760 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1409b4760(ManagedObject* const& object)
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
}   // namespace f4m_1409b4760

// @f4 0x1409b47d0
namespace f4m_1409b47d0 {
struct Object_1409b47d0 {
    virtual void unk00();
    virtual void unk08();

    void Release()
    {
        if ((_InterlockedDecrement(&packedRefCount) & 0x3ff) == 0)
            unk08();
    }

    long packedRefCount;
};

struct Reference_1409b47d0 {
    uint64_t field00; uint64_t unk08; uint64_t unk10; uint64_t unk18;
    Object_1409b47d0 handleRef;
};

struct PathSource_1409b47d0 {
    uint64_t field00; uint64_t unk08; uint64_t unk10; uint64_t unk18; uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38; uint64_t unk40; uint64_t unk48; uint64_t unk50; uint64_t unk58; uint64_t unk60; uint64_t unk68; uint64_t unk70; uint64_t unk78; uint64_t unk80; uint64_t unk88;
    const void* points;
    uint64_t unk98;
    uint32_t pointCount;
};

struct Params_1409b47d0 {
    uint64_t field00; uint64_t unk08; uint64_t unk10; uint64_t unk18; uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38;
    PathSource_1409b47d0* source;
    uint64_t unk48; uint64_t unk50; uint64_t unk58; uint64_t unk60; uint64_t unk68; uint64_t unk70; uint64_t unk78; uint64_t unk80; uint64_t unk88;
    float radius;
};

struct Filter_1409b47d0 {
    Params_1409b47d0* params;
};

struct __declspec(align(16)) ReferenceHolder_1409b47d0 {
    Reference_1409b47d0* pointer;
};

void FUN_140023740(const uint32_t* handle, Reference_1409b47d0** reference);
float FUN_1410b6b10(Reference_1409b47d0* reference, const void* points);

static inline const void* PointsOrNull_1409b47d0(const PathSource_1409b47d0* source)
{
    return source->pointCount == 0 ? 0 : source->points;
}

static inline bool IsBeyondRadius_1409b47d0(const Filter_1409b47d0* self, Reference_1409b47d0* reference)
{
    float distance = FUN_1410b6b10(reference, PointsOrNull_1409b47d0(self->params->source));
    float radius = self->params->radius;
    return distance > radius * radius;
}

// src: PC_PDB_2019 0x1409b47d0
int FUN_1409b47d0(Filter_1409b47d0* self, const uint32_t* ahPartner, uint8_t* arbRemove)
{
    uint32_t isOutside = 0;
    uint32_t target = *ahPartner;
    ReferenceHolder_1409b47d0 sppartner;
    sppartner.pointer = 0;
    FUN_140023740(&target, &sppartner.pointer);

    Reference_1409b47d0* reference = sppartner.pointer;
    if (!reference || IsBeyondRadius_1409b47d0(self, reference))
        isOutside = 1;
    *arbRemove = (uint8_t)isOutside;

    if (reference)
        reference->handleRef.Release();
    return 1;
}
}   // namespace f4m_1409b47d0

// @f4 0x1409b48a0
namespace f4m_1409b48a0 {
struct Reference_1409b47d0;
struct Reference_140853bf0;

struct Object_1409b48a0 {
    virtual void unk00();
    virtual void unk08();

    void Release()
    {
        if ((_InterlockedDecrement(&packedRefCount) & 0x3ff) == 0)
            unk08();
    }

    long packedRefCount;
};

struct Reference_1409b48a0 {
    uint64_t field00; uint64_t unk08; uint64_t unk10; uint64_t unk18;
    Object_1409b48a0 handleRef;
};

struct PathSource_1409b48a0 {
    uint64_t field00; uint64_t unk08; uint64_t unk10; uint64_t unk18; uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38; uint64_t unk40; uint64_t unk48; uint64_t unk50; uint64_t unk58; uint64_t unk60; uint64_t unk68; uint64_t unk70; uint64_t unk78; uint64_t unk80; uint64_t unk88;
    const void* points;
    uint64_t unk98;
    uint32_t pointCount;
};

struct Params_1409b48a0 {
    uint64_t field00; uint64_t field08; uint64_t field10; uint64_t field18; uint64_t field20; uint64_t field28; uint64_t field30; uint64_t field38; uint64_t field40; uint64_t field48; uint64_t field50; uint64_t field58; uint64_t field60; uint64_t field68; uint64_t field70;
    PathSource_1409b48a0* source;
    uint64_t field80; uint64_t field88; uint64_t field90; uint64_t field98; uint64_t fieldA0; uint64_t fieldA8; uint64_t fieldB0; uint64_t fieldB8; uint64_t fieldC0;
    float radius;
};

struct Filter_1409b48a0 {
    Params_1409b48a0* params;
};

struct __declspec(align(16)) ReferenceHolder_1409b48a0 {
    Reference_1409b48a0* pointer;
};
void FUN_140023740(const uint32_t*,Reference_1409b47d0**);
float FUN_1410b6b10(Reference_1409b47d0*,const void*);

static inline const void* PointsOrNull_1409b48a0(const PathSource_1409b48a0* source)
{
    return source->pointCount == 0 ? 0 : source->points;
}

static inline bool IsBeyondRadius_1409b48a0(const Filter_1409b48a0* self, Reference_1409b48a0* reference)
{
    float distance = FUN_1410b6b10((Reference_1409b47d0*)((Reference_140853bf0*)reference), PointsOrNull_1409b48a0(self->params->source));
    float radius = self->params->radius;
    return distance > radius * radius;
}

// src: PC_PDB_2019 0x1409b48a0
int FUN_1409b48a0(Filter_1409b48a0* self, const uint32_t* ahPartner, uint8_t* arbRemove)
{
    uint32_t isOutside = 0;
    uint32_t target = *ahPartner;
    ReferenceHolder_1409b48a0 sppartner;
    sppartner.pointer = 0;
    FUN_140023740(&target, (Reference_1409b47d0**)((Reference_140853bf0**)&sppartner.pointer));

    Reference_1409b48a0* reference = sppartner.pointer;
    if (!reference || IsBeyondRadius_1409b48a0(self, reference))
        isOutside = 1;
    *arbRemove = (uint8_t)isOutside;

    if (reference)
        reference->handleRef.Release();
    return 1;
}
}   // namespace f4m_1409b48a0

// @f4 0x1409b4d80
namespace f4m_1409b4d80 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1458cd0a0;  // the host singleton

void FUN_14000eea0(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool FUN_1409b4d80(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        FUN_14000eea0(DAT_1458cd0a0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_1409b4d80

// @f4 0x1409b4dd0
namespace f4m_1409b4dd0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1409b4dd0(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1409b4dd0

// @f4 0x1409b4e20
namespace f4m_1409b4e20 {
extern volatile long DAT_145c08e70;   // live NiRefObject count
extern float DAT_145ac7a08;

// src: RTTI (vtable ??_7NiRefObject@@6B@)
class NiRefObject
{
public:
    NiRefObject() : refCount(0) { _InterlockedIncrement(&DAT_145c08e70); }
    virtual ~NiRefObject() throw();

    long refCount;   // 0x08
};

template <int A, int B>
class BSUntypedPointerHandle
{
public:
    uint32_t bits;
};

class Actor;

template <class T, class U>
class BSPointerHandle
{
public:
    uint32_t bits;
};

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle_1409b4e20;

template <class T>
class CombatFlagsT
{
public:
    T Flags;
};

class AITimer
{
public:
    AITimer() : fStart(DAT_145ac7a08), fEnd(3.402823466e+38f) {}
    float fStart;
    float fEnd;
};

class CombatSuppressiveFireBehavior;

template <class T>
class CombatBlackboardKey
{
public:
    int id;
};

class CombatBlackboard
{
public:
    template <class T>
    void Set(const CombatBlackboardKey<T>& key, const T& value) throw();
};

struct ActorCombat
{
    char pad[0x58];
    CombatBlackboard* pCombatBlackboard;
};

class Actor
{
public:
    ActorHandle_1409b4e20 GetActorHandle() throw();

    char pad[0x328];
    ActorCombat* combat;        // 0x328
};

extern CombatBlackboardKey<CombatSuppressiveFireBehavior*> DAT_145a5d0b0;

// src: RTTI (vtable ??_7CombatSuppressiveFireBehavior@@6B@)
class CombatSuppressiveFireBehavior : public NiRefObject
{
public:
    enum TYPE { TYPE_0 };

    CombatSuppressiveFireBehavior(Actor* apSuppressor, Actor* apRequester, const NiPoint3& arThreatLocation, TYPE aeType, CombatFlagsT<int> aFlags);
    virtual ~CombatSuppressiveFireBehavior();

    float tx, ty, tz;           // 0x10
    ActorHandle_1409b4e20 hSuppressor;    // 0x1c
    ActorHandle_1409b4e20 hRequester;     // 0x20
    AITimer WaitTimer;          // 0x24
    TYPE eType;                 // 0x2c
    CombatFlagsT<int> Flags;    // 0x30
};

// src: PC_PDB_2019 0x1409b4e20
CombatSuppressiveFireBehavior::CombatSuppressiveFireBehavior(Actor* apSuppressor, Actor* apRequester, const NiPoint3& arThreatLocation, TYPE aeType, CombatFlagsT<int> aFlags)
    : tx(arThreatLocation.x), ty(arThreatLocation.y), tz(arThreatLocation.z), hSuppressor(apSuppressor->GetActorHandle()), hRequester(apRequester->GetActorHandle()), eType(aeType), Flags(aFlags)
{
    ActorCombat* combat = apSuppressor->combat;
    if (combat)
        combat->pCombatBlackboard->Set<CombatSuppressiveFireBehavior*>(DAT_145a5d0b0, this);
    if (apSuppressor == apRequester)
        Flags.Flags &= ~1;
}
}   // namespace f4m_1409b4e20

// @f4 0x1409b4ef0
namespace f4m_1409b4ef0 {
extern void* DAT_142d0fde0[];
void FUN_1409b4f20(void* apThis);
void FUN_14108a530(void* apThis);

void FUN_1409b4ef0(void** apThis)
{
	*apThis = DAT_142d0fde0;
	FUN_1409b4f20(apThis);
	FUN_14108a530(apThis);
}
}   // namespace f4m_1409b4ef0

// @f4 0x1409b4f20
namespace f4m_1409b4f20 {
// addr: 0x1409b4f20
// src: RTTI (CombatSuppressiveFireBehavior); PC_PDB_2019 0x1409b4f20 (CombatSuppressiveFireBehavior::ClearSuppressor); Gamebryo (NiPointer<T>)

struct HandleRef_1409b4f20 {
    virtual void V00();
    virtual void DeleteThis();
    volatile long m_uiRefCount;
};

struct Blackboard_1409b4f20;
struct Controller_1409b4f20 {
    char pad00[0x58];
    Blackboard_1409b4f20* blackboard;
};

struct Actor_1409b4f20 {
    char pad00[0x20];
    HandleRef_1409b4f20 handleRef;
    char pad01[0x328 - 0x20 - sizeof(HandleRef_1409b4f20)];
    Controller_1409b4f20* controller;
};

struct NiPointer_1409b4f20 {
    Actor_1409b4f20* m_pObject;
};
struct Pair_1409b4f20 {
    NiPointer_1409b4f20 sp;
    void* extra;
};

struct CombatSuppressiveFireBehavior_1409b4f20 {
    char pad00[0x1c];
    uint32_t handle;
};

extern uint32_t DAT_1438cce04;
extern char DAT_145a5d0b0[];

bool FUN_140023740(const uint32_t& handle, NiPointer_1409b4f20& out) throw();
void FUN_1409b8160(Blackboard_1409b4f20* bb, const void* key) throw();

void FUN_1409b4f20(CombatSuppressiveFireBehavior_1409b4f20* self) {
    if (self->handle) {
        Pair_1409b4f20 pr;
        uint32_t h = self->handle;
        pr.sp.m_pObject = 0;
        FUN_140023740(h, pr.sp);
        Actor_1409b4f20* actor = pr.sp.m_pObject;
        if (actor) {
            if (actor->controller) {
                FUN_1409b8160(actor->controller->blackboard, DAT_145a5d0b0);
            }
        }
        self->handle = DAT_1438cce04;
        if (actor) {
            HandleRef_1409b4f20* ref = &actor->handleRef;
            if ((_InterlockedDecrement(&ref->m_uiRefCount) & 0x3ff) == 0) {
                ref->DeleteThis();
            }
        }
    }
}
}   // namespace f4m_1409b4f20

// @f4 0x1409b4fc0
namespace f4m_1409b4fc0 {
class HandleManager;

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};

// src: PC_PDB_2019 (BGSEquipIndex)
class BGSEquipIndex
{
public:
    uint32_t uiIndex;
};

// src: RTTI (Actor: its TESObjectREFR base is at 0)
class Actor : public TESObjectREFR
{
public:
    bool IsStartingAttack(BGSEquipIndex aEquipIndex) const;    // src: PC_PDB_2019 0x140e00b50
};

// src: PC_PDB_2019 (NiPointer<Actor>)
// Q14: this stand-in has no destructor; the reference it holds is dropped by the caller.
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<Actor,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x140023740
    static bool GetSmartPointer(BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer);
};

// src: PC_PDB_2019 (CombatHandlePtrProxy<Actor>: the looked-up object at 00, a plain pointer to it at 08)
template <class T>
class CombatHandlePtrProxy
{
public:
    // src: reasoned name (looks the object up by a copy of its handle; the pointer comes back holding one reference)
    explicit CombatHandlePtrProxy(BSPointerHandle<T> ahHandle)
    {
        BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(ahHandle, spObject);
    }

    NiPointer<T> spObject;              // 00
    T* pObject;                         // 08
};

// src: reasoned name (the current AI clock in seconds)
extern float DAT_145ac7a08;
// src: reasoned name (the equip index the attack check uses)
extern BGSEquipIndex DAT_1436e000c;

// src: PC_PDB_2019 (AITimer; 8 bytes)
// src: reasoned name (the two times the timer keeps)
class AITimer
{
public:
    float fStartTime;           // 00
    float fTargetTime;          // 04
};

// src: PC_PDB_2019 (CombatSharedObject; 0x10 bytes)
// src: reasoned name (a counted object shared by combat members; the count at 08)
class CombatSharedObject
{
public:
    virtual ~CombatSharedObject();

    uint32_t uiRefCount;        // 08
};

// src: PC_PDB_2019 (CombatSuppressiveFireBehavior; 0x38 bytes)
class CombatSuppressiveFireBehavior : public CombatSharedObject
{
public:
    bool CheckReady() const;

    NiPoint3 ThreatLocation;                // 10
    BSPointerHandle<Actor> hSuppressor;     // 1c
    BSPointerHandle<Actor> hRequester;      // 20
    AITimer WaitTimer;                      // 24
    uint32_t eType;                         // 2c
    int Flags;                              // 30
};

// src: PC_PDB_2019 0x1409b4fc0
bool CombatSuppressiveFireBehavior::CheckReady() const
{
    // One member is needed when the suppressor also made the request, two otherwise.
    uint32_t uiNeeded = (hSuppressor.m_handle.m_handle == hRequester.m_handle.m_handle) ? 1 : 2;
    // Q14: the result is assigned in every branch; with it preset to true and only cleared when the wait is not
    // over, the 'true' return is placed after the 'false' return.
    bool bReady;
    if (!hSuppressor.m_handle.m_handle || uiRefCount < uiNeeded) {
        // No suppressor yet, or not enough members: nothing to wait for.
        bReady = true;
    } else if (DAT_145ac7a08 - WaitTimer.fStartTime >= WaitTimer.fTargetTime) {
        // The wait is over. A suppressor that made the request itself must not be starting an attack.
        bReady = true;
        if (hSuppressor.m_handle.m_handle == hRequester.m_handle.m_handle) {
            CombatHandlePtrProxy<Actor> suppressor(hSuppressor);
            // Q14: the looked-up pointer is copied out and its reference dropped by hand; with an owning holder
            // that drops it in its destructor, the saved registers for the actor and the result are exchanged.
            Actor* spsuppressor = suppressor.spObject;
            bReady = spsuppressor && !spsuppressor->IsStartingAttack(DAT_1436e000c);
            if (spsuppressor)
                spsuppressor->DecRefCount();
        }
    } else {
        // Still waiting.
        bReady = false;
    }
    return bReady;
}
}   // namespace f4m_1409b4fc0
