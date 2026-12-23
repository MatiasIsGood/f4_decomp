// src/f4staging/f4blk_140630000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <string.h>
#include "Setting.h"
#include "havok_base.h"
#include "NiRefObject.h"

// @f4 0x14063b030
namespace f4m_14063b030 {
struct Local10;
struct Result0;
struct Object;
struct Result1;

struct Local10
{
	char pad00[0x8];
};

struct Result0
{
	unsigned int u0;
};

struct Object
{
	unsigned char u0;
};

struct Result1
{
	char pad00[0x40];
	unsigned int u40;
};

Result0* FUN_141d7f7c0(unsigned __int64, void*);
Result1* FUN_141d7f710(unsigned __int64);

unsigned int FUN_14063b030(Object* apThis, unsigned __int64 auiArg1)
{
	Local10 kLocal10;
	if (auiArg1)
	{
	Result0* r0 = FUN_141d7f7c0(auiArg1, &kLocal10);
	if (r0->u0 != 0x7fffffff)
	{
	Result1* r1 = FUN_141d7f710(auiArg1);
	if (r1)
	{
	if (apThis->u0)
	{
	r1->u40 = r1->u40 | 0x20000;
	return 0;
	}
	r1->u40 = r1->u40 & 0xfffdffff;
	}
	}
	}
	return 0;
}
}   // namespace f4m_14063b030

// @f4 0x14063b0a0
namespace f4m_14063b0a0 {
struct Node;
struct Context;

struct NodeVtable {
    void* slots_00_1f[4];
    Node* (*getOwner)(Node* self);
    void* slots_28_c7[20];
    void* (*queryChild)(Node* self);
};

struct Node {
    NodeVtable* vtable;
    char pad_08[0xf8];
    Node* child;
    char pad_108[0x20];
    Node** items;
    char pad_130[2];
    unsigned short itemCount;
};

int FUN_14063b030(Context* context, Node* node);

// Visits a node's child, then recurses through the items of its owner.
int FUN_14063b0a0(Node* node, Context* context)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        Node* child = node->child;
        if (child && child->vtable->queryChild(child)) {
            result = FUN_14063b030(context, child);
        }
        if (result == 2) {
            result = 0;
        } else {
            Node* owner = node->vtable->getOwner(node);
            if (owner) {
                unsigned int count = owner->itemCount;
                for (; index < count && result != 1; ++index) {
                    Node* item = owner->items[index];
                    result = FUN_14063b0a0(item, context);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_14063b0a0

// @f4 0x14063b220
namespace f4m_14063b220 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void FUN_14000eea0(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_14063b220(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_14000eea0(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_14063b220

// @f4 0x14063b270
namespace f4m_14063b270 {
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

extern Dispatcher* DAT_1458cd0a0;

void FUN_14000e040(DispatchSink* sink, Record* record);

bool FUN_14063b270(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1458cd0a0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_14000e040(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_14063b270

// @f4 0x14063b2c0
namespace f4m_14063b2c0 {
struct Actor;

struct SpecificItemCollector
{
    void* volatile m0;
    int m8;
    uint8_t padc[0x4];
    __m128 m10;
    __m128 m20;
    __m128 m30;
    int m40;
    uint8_t pad44[0x4];
    int m48;
    unsigned short m4c;
    uint8_t pad4e[0x2];
    unsigned int m50;
    unsigned int m54;
    void* volatile m58;
    int m60;
    unsigned short m64;
    uint8_t pad66[0x2];
    unsigned int m68;
    int m6c;
    void* m70;
    void* m78;
    unsigned char m80;
    uint8_t pad81[0xf];
    volatile int m90;
    float fMinHitFraction;
};

extern __m128 DAT_143828670;
extern unsigned char DAT_142c4a7d8[];
extern unsigned char DAT_142c4a818[];
extern unsigned char DAT_142cbf0b8[];
extern "C" void* __stdcall FUN_140d961b0(void*, void*);

void* FUN_14063b2c0(SpecificItemCollector* apThis, Actor* apMob)
{
    __declspec(align(8)) int ifltr;
    apThis->m0 = DAT_142c4a7d8;
    apThis->m8 = 0;
    (&apThis->m10)[0] = DAT_143828670;
    apThis->m0 = DAT_142c4a818;
    apThis->m78 = 0;
    apThis->m20 = _mm_setzero_ps();
    apThis->m30 = _mm_setzero_ps();
    (&apThis->m40)[0] = 0x7f7fffee;
    apThis->m48 = 0x7fffffff;
    (&apThis->m50)[0] = 0xffffffff;
    apThis->m4c = 0xffff;
    (&apThis->m54)[0] = 0;
    (&apThis->m58)[0] = 0;
    apThis->m60 = 0x7fffffff;
    (&apThis->m68)[0] = 0xffffffff;
    apThis->m64 = 0xffff;
    apThis->m6c = 0;
    apThis->m70 = 0;
    (&apThis->m10)[0] = DAT_143828670;
    apThis->m78 = 0;
    apThis->m20 = _mm_setzero_ps();
    apThis->m40 = 0x7f7fffee;
    apThis->m30 = _mm_setzero_ps();
    (&apThis->m48)[0] = 0x7fffffff;
    (&apThis->m50)[0] = 0xffffffff;
    apThis->m4c = 0xffff;
    (&apThis->m54)[0] = 0;
    apThis->m58 = 0;
    (&apThis->m60)[0] = 0x7fffffff;
    apThis->m68 = 0xffffffff;
    (&apThis->m64)[0] = 0xffff;
    apThis->m6c = 0;
    apThis->m70 = 0;
    (&apThis->m80)[0] = 0;
    (&apThis->m0)[0] = DAT_142cbf0b8;
    apThis->m90 = 0;
    if (apMob != 0)
    {
        FUN_140d961b0(apMob, &ifltr);
        apThis->fMinHitFraction = 0.0f;
        apThis->m90 = ifltr;
    }
    return (void*)(apThis);
}
}   // namespace f4m_14063b2c0

// @f4 0x14063b3e0
namespace f4m_14063b3e0 {
struct hknpBodyIdBaseDiscriminant;
struct hknpBodyId : hkHandle<hkUint32, 0x7fffffffu, hknpBodyIdBaseDiscriminant> {};
struct hknpMaterialIdBaseDiscriminant;
struct hknpMaterialId : hkHandle<hkUint16, 0xffff, hknpMaterialIdBaseDiscriminant> {};

struct hknpCollisionResult {
    struct BodyInfo {
        hknpBodyId m_bodyId;
        hknpMaterialId m_materialId;
        hkUint32 m_shapeKey;
        hkUint32 m_collisionFilterInfo;
        hkUlong m_userData;
    };

    hkVector4f m_position;
    hkVector4f m_normal;
    float m_fraction;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    hkUint32 m_queryType;
    hkUint32 m_hitFlags;
};

class hknpCollisionQueryCollector : public hkBaseObject {
public:
    virtual void reset() = 0;
    virtual void addHit(const hknpCollisionResult& hit) = 0;
    virtual bool hasHit() const = 0;
    virtual int getNumHits() const = 0;
    virtual const hknpCollisionResult* getHits() const = 0;

private:
    hkUint32 m_hints;
    hkSimdFloat32 m_earlyOutThreshold;
};

class hknpClosestHitCollector : public hknpCollisionQueryCollector {
public:
    virtual void addHit(const hknpCollisionResult& hit);

private:
    hknpCollisionResult m_hit;
    bool m_hasHit;
};

class CFilter {
public:
    explicit CFilter(hkUint32 filter) { memcpy(&m_filterBits, &filter, sizeof(filter)); }

    hkUint32 layer() const { return m_filterBits.layer; }
    hkUint32 systemGroup() const { return m_filterBits.systemGroup; }

private:
    struct FilterBits {
        hkUint32 layer : 7;
        hkUint32 flags : 9;
        hkUint32 systemGroup : 16;
    };
    FilterBits m_filterBits;
};

class SpecificItemCollector : public hknpClosestHitCollector {
public:
    void addHit(const hknpCollisionResult& hit) override;

private:
    CFilter m_filter;
    float m_minFraction;
};

// src: PC_PDB_2019 0x14063b3e0
void SpecificItemCollector::addHit(const hknpCollisionResult& hit)
{
    if (!(hit.m_fraction >= m_minFraction)) {
        return;
    }
    const CFilter hitFilter(hit.m_hitBodyInfo.m_collisionFilterInfo);
    if (hitFilter.layer() == m_filter.layer() && hitFilter.systemGroup() != m_filter.systemGroup()) {
        return;
    }
    hknpClosestHitCollector::addHit(hit);
}
}   // namespace f4m_14063b3e0

// @f4 0x14063b420
namespace f4m_14063b420 {
struct Object;
struct Arg1;

struct Object
{
	char pad00[0x90];
	unsigned int u90;
	unsigned int u94;
};

struct Arg1
{
	unsigned int u0;
};



void FUN_14063b420(Object* apThis, Arg1* apArg1)
{
	apThis->u94 = 0;
	unsigned int v0 = apArg1->u0;
	apThis->u90 = v0;
}
}   // namespace f4m_14063b420

// @f4 0x14063b440
namespace f4m_14063b440 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* FUN_14063b440(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_14063b440

// @f4 0x14063b450
namespace f4m_14063b450 {
extern void* DAT_1438ccfd8;

void FUN_140006840(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_14063b450(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006840(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14063b450

// @f4 0x14063b4d0
namespace f4m_14063b4d0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void FUN_140006a20(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_14063b4d0(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006a20(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_14063b4d0

// @f4 0x14063b560
namespace f4m_14063b560 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_14063b560(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_14063b560

// @f4 0x14063b580
namespace f4m_14063b580 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FUN_14063b580(void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_14063b580

// @f4 0x14063b5d0
namespace f4m_14063b5d0 {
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

bool FUN_14063b5d0(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1438ccfd0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_1400041b0(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_14063b5d0

// @f4 0x14063b620
namespace f4m_14063b620 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14063b620(ManagedObject* const& object)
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
}   // namespace f4m_14063b620

// @f4 0x14063b690
namespace f4m_14063b690 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> DAT_145b02960;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *DAT_145b02960.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// scalar deleting destructor of a class derived from hkBaseObject, with a fixed-size Havok class allocator
void* FUN_14063b690(hkBaseObject* self, unsigned int flags)
{
    self->hkBaseObject::~hkBaseObject();
    if (flags & 1)
    {
        hkMemoryRouter::getInstance().heap().blockFree(self, 0x90);
    }
    return self;
}
}   // namespace f4m_14063b690

// @f4 0x14063b7c0
namespace f4m_14063b7c0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void FUN_14000eea0(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_14063b7c0(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_14000eea0(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_14063b7c0

// @f4 0x14063b810
namespace f4m_14063b810 {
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

extern Dispatcher* DAT_1458cd0a0;

void FUN_14000e040(DispatchSink* sink, Record* record);

bool FUN_14063b810(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1458cd0a0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_14000e040(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_14063b810

// @f4 0x14063b860
namespace f4m_14063b860 {
// Reads the value into the record.  src: reasoned name
extern "C" void FUN_14063f290(void* a1, void* aRecord);

// Reads the value and returns it.
// src: reasoned name
float FUN_14063b860(void* a1)
{
    float value = 0.0f;
    void* record = &value;
    FUN_14063f290(a1, &record);
    return value;
}
}   // namespace f4m_14063b860

// @f4 0x14063b8a0
namespace f4m_14063b8a0 {
class hkAabb;
class hkcdVertex;
class hkVector4f;
class hkTransformf;
class hknpShapeSignals;
struct hknpShapeKeyMask;

struct hknpShapeType {
    enum Enum : unsigned char;
};

class hknpShape : public hkReferencedObject {
public:
    enum { IS_COMPOSITE = 4 };

    struct GetShapeKeysConfig {
        unsigned int m_key;
        int m_numKeyBits;
        const hknpShapeKeyMask* m_mask;
        unsigned int m_flags;

        GetShapeKeysConfig() : m_key(~0u), m_numKeyBits(0), m_mask(0), m_flags(0) {}
    };

    virtual hknpShapeType::Enum getType() const;
    virtual int calcSize() const;
    virtual void calcAabb(const hkTransformf&, hkAabb&) const;
    virtual hknpShapeSignals* getMutationSignals();
    virtual int getNumberOfSupportVertices() const;
    virtual const hkcdVertex* getSupportVertices(hkcdVertex*, int) const;
    virtual void getSupportingVertex(const hkVector4f&, hkcdVertex*) const;
    virtual void convertVertexIdsToVertices(const unsigned char*, int, hkcdVertex*) const;
    virtual int getNumberOfFaces() const;
    virtual void getFaceInfo(int, hkVector4f&, int&) const;
    virtual void getFaceVertices();
    virtual void getSupportingFace();
    virtual float calcMinAngleBetweenFaces() const;
    virtual void getSignedDistances();
    virtual void getSignedDistanceContacts();
    virtual hknpShapeKeyMask* createShapeKeyMask() const;
    virtual int getShapeKeys(unsigned int*, int, unsigned int, const GetShapeKeysConfig&) const;

    unsigned short m_flags;
};

template <int BatchSize>
class hknpShapeKeyIterator {
public:
    hknpShapeKeyIterator(const hknpShape& shape, const hknpShape::GetShapeKeysConfig& config)
        : m_shape(&shape), m_config(config)
    {
        fetch(~0u);
    }

    bool isValid() const { return m_index < m_count; }
    unsigned int getKey() const { return m_keys[m_index]; }

    void next()
    {
        ++m_index;
        if (m_count == BatchSize && m_index >= BatchSize)
            fetch(m_keys[BatchSize - 1]);
    }

private:
    void fetch(unsigned int previous)
    {
        m_keys[0] = ~0u;
        m_count = m_shape->getShapeKeys(m_keys, BatchSize, previous, m_config);
        m_index = 0;
    }

    const hknpShape* m_shape;
    hknpShape::GetShapeKeysConfig m_config;
    unsigned int m_keys[BatchSize];
    int m_count;
    int m_index;
};

class CFilter {
public:
    explicit CFilter(unsigned int filter) : m_filter(filter) {}

    int GetLayer() const { return m_filter & 0x7f; }
    int GetBipedPart() const { return (m_filter >> 8) & 0x1f; }

private:
    unsigned int m_filter;
};

class hknpBody {
public:
    unsigned char m_transformAndFlags[0x44];
    unsigned int m_collisionFilterInfo;
    const hknpShape* m_shape;
};

class BGSMaterialType {
public:
    static BGSMaterialType* GetMaterialFromID(unsigned int id);

    unsigned char m_formAndMaterial[0x78];
    float fBuoyancy;
};

namespace bhkUtilFunctions {
    unsigned int GetMaterialForShape(const hknpShape* shape, unsigned int key);
}

extern SettingT<GameSettingCollection> fBuoyancyMultBody;
extern SettingT<GameSettingCollection> fBuoyancyMultExtremity;
extern "C" const float DAT_142c48d60;

namespace TESHavokUtilities {

// src: PC_PDB_2019 0x14063b8a0
float GetTotalBuoyancy(const hknpBody& arBody)
{
    float buoyancy = 0.0f;
    if (arBody.m_shape->m_flags & hknpShape::IS_COMPOSITE) {
        int count = 0;
        for (hknpShapeKeyIterator<64> it(*arBody.m_shape, hknpShape::GetShapeKeysConfig());
             it.isValid(); it.next()) {
            const unsigned int materialId = bhkUtilFunctions::GetMaterialForShape(arBody.m_shape, it.getKey());
            float shapeBuoyancy = 0.0f;
            const BGSMaterialType* material = BGSMaterialType::GetMaterialFromID(materialId);
            if (material)
                shapeBuoyancy = material->fBuoyancy;
            buoyancy += shapeBuoyancy;
            ++count;
        }
        if (count > 0)
            buoyancy /= static_cast<float>(count);
    } else {
        const unsigned int materialId = bhkUtilFunctions::GetMaterialForShape(arBody.m_shape, ~0u);
        buoyancy = 0.0f;
        const BGSMaterialType* material = BGSMaterialType::GetMaterialFromID(materialId);
        if (material)
            buoyancy = material->fBuoyancy;
    }

    const CFilter filter(arBody.m_collisionFilterInfo);
    const int layer = filter.GetLayer();
    float multiplier = DAT_142c48d60;
    if (layer == 8 || layer == 32 || layer == 33) {
        if (buoyancy > 0.0f) {
            switch (filter.GetBipedPart()) {
            case 6: case 7: case 9: case 10: case 12:
            case 13: case 15: case 16: case 22:
                multiplier = fBuoyancyMultExtremity.uValue.f;
                break;
            case 17: case 18: case 19: case 20: case 21:
                multiplier = 0.0f;
                break;
            case 1: case 2: case 3: case 4: case 5:
            case 8: case 11: case 14:
                multiplier = fBuoyancyMultBody.uValue.f;
                break;
            }
        } else {
            multiplier = fBuoyancyMultBody.uValue.f;
        }
    }
    return multiplier * buoyancy;
}

}
}   // namespace f4m_14063b8a0

// @f4 0x14063bac0
namespace f4m_14063bac0 {
struct Result0;

struct Result0
{
	char pad00[0x78];
	float f78;
};

Result0* FUN_1404b3580();

float FUN_14063bac0()
{
	Result0* r0 = FUN_1404b3580();
	Result0* v0 = r0;
	if (v0)
	{
	return v0->f78;
	}
	return 0.0f;
}
}   // namespace f4m_14063bac0

// @f4 0x14063baf0
namespace f4m_14063baf0 {
// src: PC_PDB_2019 0x14063baf0
void* FUN_141d7f280(void* world, const void* bodyId);
void* FUN_140408580(void* obj);

struct BodyId { uint32_t value; };
struct BhkBody { uint8_t pad[0x10]; void* node; };
struct Ref { uint32_t pad; };

Ref* FUN_14063baf0(void* world, BodyId id)
{
    Ref* result = nullptr;
    BhkBody* body = (BhkBody*)FUN_141d7f280(world, &id);
    if (body)
        result = (Ref*)FUN_140408580(body->node);
    return result;
}
}   // namespace f4m_14063baf0

// @f4 0x14063bbe0
namespace f4m_14063bbe0 {
class NiAVObject;
class Actor;

class TESObjectREFR {
public:
    NiAVObject* Get3D() const { return virtuals->Get3D(this); }

    const Actor* AsActor() const {
        const uint8_t kActorReference = 0x41;
        return formType == kActorReference ? reinterpret_cast<const Actor*>(this) : nullptr;
    }

private:
    struct Virtuals {
        void (*precedingSlots[140])();
        NiAVObject* (*Get3D)(const TESObjectREFR*);
    };
    const Virtuals* virtuals;
    unsigned char formState[0x12];
    uint8_t formType;
};

class NiRTTI {
public:
    const char* name;
    const NiRTTI* parent;

    bool DerivesFrom(const NiRTTI& base) const {
        for (const NiRTTI* type = this; type; type = type->parent) {
            if (type == &base) {
                return true;
            }
        }
        return false;
    }
};

extern "C" const NiRTTI DAT_146543d20;

class NiCollisionObject {
public:
    virtual ~NiCollisionObject();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;
};

class NiAVObject {
public:
    unsigned char sceneObjectState[0x100];
    NiCollisionObject* collisionObject;
};

class bhkNPCollisionObjectBase : public NiCollisionObject {
public:
    bool IsDynamicMoving() const { return state.dynamicMoving != 0; }

    void SetDynamicMoving(bool moving) {
        if (moving) {
            state.dynamicMoving = 1;
        } else {
            state.dynamicMoving = 0;
        }
    }
    void MarkMovementChanged() { state.movementChanged = 1; }

private:
    unsigned char collisionState[0x10];
    struct {
        uint16_t : 2;
        uint16_t dynamicMoving : 1;
        uint16_t movementChanged : 1;
    } state;
};

class bhkNPCollisionObject : public bhkNPCollisionObjectBase {
public:
    static bhkNPCollisionObject* GetbhkNPCollisionObject(NiAVObject* object);
};

class bhkNPCollisionProxyObject : public bhkNPCollisionObjectBase {};

namespace bhkUtilFunctions {
bhkNPCollisionObject* FindFirstCollisionObject(NiAVObject* object);
}

namespace TESHavokUtilities {
// src: PC_PDB_2019 0x14063bbe0
bool NotifyReferenceOfDynamicMovement(const TESObjectREFR& reference, bool moving) {
    bool updated = false;
    NiAVObject* object = reference.Get3D();
    bhkNPCollisionObjectBase* collision = nullptr;
    if (reference.AsActor()) {
        collision = bhkUtilFunctions::FindFirstCollisionObject(object);
    } else if (object && object->collisionObject) {
        collision = bhkNPCollisionObject::GetbhkNPCollisionObject(object);
        if (!collision) {
            NiCollisionObject* attached = object->collisionObject;
            if (attached) {
                const NiRTTI* type = attached->GetRTTI();
                if (type && type->DerivesFrom(DAT_146543d20)) {
                    collision = static_cast<bhkNPCollisionProxyObject*>(object->collisionObject);
                }
            }
        }
    }
    if (collision && collision->IsDynamicMoving() != moving) {
        updated = true;
        collision->SetDynamicMoving(moving);
        if (moving) {
            collision->MarkMovementChanged();
        }
    }
    return updated;
}
}
}   // namespace f4m_14063bbe0

// @f4 0x14063bcd0
namespace f4m_14063bcd0 {
struct Task
{
    uint8_t unknown000[0x100];
    void* queue;
};

struct Info
{
    uint32_t state;
    uint32_t flags;
    uint32_t counter;
};

struct Wrapper
{
    Info* info;
};

bool FUN_14063f450(Task* task, Wrapper* wrapper);

bool FUN_14063bcd0(Task* task)
{
    if (task == NULL || task->queue != NULL)
        return true;
    Info info = {};
    Wrapper wrapper = { &info };
    FUN_14063f450(task, &wrapper);
    if (info.state == 0 || info.counter != 0 || info.flags != 0)
        return true;
    return false;
}
}   // namespace f4m_14063bcd0

// @f4 0x14063bd30
namespace f4m_14063bd30 {
// Second argument points at an 8-byte value the callee reads.
void FUN_14063f530(void* owner, void* value);

void FUN_14063bd30(void* owner, void* value)
{
    void* saved = value;
    FUN_14063f530(owner, &saved);
}
}   // namespace f4m_14063bd30

// @f4 0x14063bdc0
namespace f4m_14063bdc0 {
struct FORM;
struct BSTDefaultScatterTable;
struct BSTSmartPointerIntrusiveRefCount;
struct BGSBehaviorRootData;
class BaseFormComponent;
class TESFile;
class BGSSaveFormBuffer;
class BGSLoadFormBuffer;
class BSFixedString;
class BGSLocation;
class NiPoint3;
class NiPoint3A;
class NiTransform;
class NiNode;
class DialogueResponse;
class ActorCause;
class BGSObjectInstance;
class BGSEquipSlot;
class BGSEquipIndex;
class TESBoundObject;
class ExtraDataList;
class MagicCaster;
class MagicTarget;
class TESModel;
class BipedAnim;
class TESObjectWEAP;
class TESContainer;
class TESObjectCELL;
class NiAVObject;
template <class Key, class Value, class Table> class BSTHashMap;
template <class T, class RefManager> class BSTSmartPointer;
template <class T> class BSScrapArray;
template <class T> class BGSObjectInstanceT;
template <int IndexBits, int AgeBits> class BSUntypedPointerHandle;
template <class T, class Handle> class BSPointerHandle;
enum ITEM_REMOVE_REASON;
namespace MagicSystem { enum CastingSource; }

// Virtual slot names come from the symbol map (TESForm and TESObjectREFR vtables);
// slots it does not name are UnknownVirtual<offset>. Parameter names are guesses.
class TESForm
{
public:
    virtual ~TESForm();
    virtual void UnknownVirtual008();
    virtual void UnknownVirtual010();
    virtual void UnknownVirtual018();
    virtual void UnknownVirtual020();
    virtual void UnknownVirtual028();
    virtual void CopyComponent(BaseFormComponent* component);
    virtual void InitializeData();
    virtual void ClearData();
    virtual bool Load(TESFile* file);
    virtual void UnknownVirtual050();
    virtual bool LoadEdit(TESFile* file);
    virtual TESForm* CreateDuplicateForm(bool createEditorID, BSTHashMap<TESForm*, TESForm*, BSTDefaultScatterTable>* map);
    virtual bool AddChange(int flags);
    virtual void UnknownVirtual070();
    virtual void UnknownVirtual078();
    virtual bool CheckSaveGame(BGSSaveFormBuffer* buf) const;
    virtual void SaveGame(BGSSaveFormBuffer* buf);
    virtual void LoadGame(BGSLoadFormBuffer* buf);
    virtual void InitLoadGame(BGSLoadFormBuffer* buf);
    virtual void FinishLoadGame(BGSLoadFormBuffer* buf);
    virtual void Revert(BGSLoadFormBuffer* buf);
    virtual void InitItemImpl();
    virtual void UnknownVirtual0B8();
    virtual void UnknownVirtual0C0();
    virtual void UnknownVirtual0C8();
    virtual void GetFormDetailedString(char* buffer, unsigned int size) const;
    virtual void UnknownVirtual0D8();
    virtual void UnknownVirtual0E0();
    virtual void UnknownVirtual0E8();
    virtual void UnknownVirtual0F0();
    virtual void UnknownVirtual0F8();
    virtual void UnknownVirtual100();
    virtual void UnknownVirtual108();
    virtual bool GetObstacle() const;
    virtual void UnknownVirtual118();
    virtual void UnknownVirtual120();
    virtual void UnknownVirtual128();
    virtual void UnknownVirtual130();
    virtual void UnknownVirtual138();
    virtual void SetDelete(bool deleted);
    virtual void SetAltered(bool altered);
    virtual void UnknownVirtual150();
    virtual void UnknownVirtual158();
    virtual void UnknownVirtual160();
    virtual void UnknownVirtual168();
    virtual void UnknownVirtual170();
    virtual void UnknownVirtual178();
    virtual void UnknownVirtual180();
    virtual void UnknownVirtual188();
    virtual void UnknownVirtual190();
    virtual void UnknownVirtual198();
    virtual void UnknownVirtual1A0();
    virtual const char* GetTextForParsedSubTag(const BSFixedString& tag) const;
    virtual void Copy(TESForm* src);
    virtual bool BelongsInGroup(FORM* group, bool a, bool b);
    virtual void UnknownVirtual1C0();
    virtual void UnknownVirtual1C8();
    virtual void UnknownVirtual1D0();
    virtual void UnknownVirtual1D8();
    virtual void UnknownVirtual1E0();
    virtual void UnknownVirtual1E8();
    virtual void UnknownVirtual1F0();
    virtual void UnknownVirtual1F8();
    virtual void UnknownVirtual200();
    virtual void SetFormID(unsigned int formID, bool updateFile);
    virtual void UnknownVirtual210();
    virtual void UnknownVirtual218();
    virtual void UnknownVirtual220();
    virtual void UnknownVirtual228();
    virtual void UnknownVirtual230();
    virtual void UnknownVirtual238();
    virtual void UnknownVirtual240();
    virtual void UnknownVirtual248();

    void* pSourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t usInGameFormFlags;
    uint8_t cFormType;
};

class TESObjectREFR : public TESForm
{
public:
    struct RemoveItemData;

    virtual void Predestroy();
    virtual void UnknownVirtual258();
    virtual BGSLocation* GetEditorLocation() const;
    virtual bool GetEditorLocation(NiPoint3& position, NiPoint3& rotation, TESForm*& location, TESForm* defaultLocation);
    virtual void UnknownVirtual270();
    virtual void UnknownVirtual278();
    virtual void Update3DPosition(bool warp);
    virtual void UpdateSoundCallBack(bool endSound);
    virtual void UnknownVirtual290();
    virtual void UnknownVirtual298();
    virtual void UnknownVirtual2A0();
    virtual void UnknownVirtual2A8();
    virtual void UnknownVirtual2B0();
    virtual void UnknownVirtual2B8();
    virtual void UnknownVirtual2C0();
    virtual void UnknownVirtual2C8();
    virtual void UnknownVirtual2D0();
    virtual void UnknownVirtual2D8();
    virtual void UnknownVirtual2E0();
    virtual void UnknownVirtual2E8();
    virtual bool UpdateInDialogue(DialogueResponse* response, bool unused);
    virtual void UnknownVirtual2F8();
    virtual void UnknownVirtual300();
    virtual void StopCurrentDialogue(bool force);
    virtual void FadeCurrentDialogue();
    virtual void UnknownVirtual318();
    virtual void UnknownVirtual320();
    virtual void SetActorCause(ActorCause* cause);
    virtual void UnknownVirtual330();
    virtual void UnknownVirtual338();
    virtual float GetActorHeightOrRefBound() const;
    virtual void UnknownVirtual348();
    virtual void UnknownVirtual350();
    virtual void SetStartingPosition(const NiPoint3& position);
    virtual void UpdateRefLight(float delta);
    virtual BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RemoveItem(RemoveItemData& data);
    virtual void UnknownVirtual370();
    virtual void UnknownVirtual378();
    virtual void UnknownVirtual380();
    virtual void UnknownVirtual388();
    virtual void UnknownVirtual390();
    virtual void UnknownVirtual398();
    virtual void UnknownVirtual3A0();
    virtual void RemoveAllObjectsWorn();
    virtual void PostRemoveWornObject(const BGSObjectInstance& object, const BGSEquipSlot* slot);
    virtual void UnknownVirtual3B8();
    virtual void UnknownVirtual3C0();
    virtual void UnknownVirtual3C8();
    virtual void AddObjecttoContainer(TESBoundObject* object, BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> extra, int count, TESObjectREFR* oldContainer, ITEM_REMOVE_REASON reason);
    virtual NiPoint3 GetLookingAtLocation() const;
    virtual MagicCaster* GetMagicCaster(MagicSystem::CastingSource source);
    virtual MagicTarget* GetMagicTarget();
    virtual void UnknownVirtual3F0();
    virtual void UnknownVirtual3F8();
    virtual void UnknownVirtual400();
    virtual void UnknownVirtual408();
    virtual void UnknownVirtual410();
    virtual void UnknownVirtual418();
    virtual bool DetachHavok(NiAVObject* object3D);
    virtual void InitHavok();
    virtual NiAVObject* Load3D(bool backgroundLoading);
    virtual void Release3DRelatedData();
    virtual void Set3D(NiAVObject* object3D, bool queue3DTasks);
    virtual void UnknownVirtual448();
    virtual void UnknownVirtual450();
    virtual NiAVObject* Get3D(bool firstPerson) const;
    virtual NiAVObject* Get3D() const;
    virtual void UnknownVirtual468();
    virtual void UnknownVirtual470();
    virtual void UnknownVirtual478();
    virtual TESModel* GetTESModel() const;
    virtual void UnknownVirtual488();
    virtual void GetPhysicsTransform(NiTransform& transform) const;
    virtual NiPoint3 GetBoundMin() const;
    virtual NiPoint3 GetBoundMax() const;
    virtual void UnknownVirtual4A8();
    virtual void UnknownVirtual4B0();
    virtual bool GetBehaviorRootData(bool firstPerson, BSScrapArray<BGSBehaviorRootData>& data) const;
    virtual void UnknownVirtual4C0();
protected:
    virtual bool InitNonNPCAnimation(NiNode& node);
    virtual bool CheckAndFixSkinAndBoneOrder(NiNode& node);
public:
    virtual void UnknownVirtual4D8();
    virtual void UnknownVirtual4E0();
    virtual void UnknownVirtual4E8();
    virtual void UnknownVirtual4F0();
    virtual void UpdateAnimation(float delta);
    virtual void UnknownVirtual500();
    virtual void UnknownVirtual508();
    virtual void UnknownVirtual510();
    virtual const BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount>& GetCurrentBiped() const;
    virtual void UnknownVirtual520();
    virtual void AttachWeapon(const BGSObjectInstanceT<TESObjectWEAP>& weapon, BGSEquipIndex index);
    virtual void UnknownVirtual530();
    virtual void CreateInventoryList(const TESContainer* container);
    virtual void UnknownVirtual540();
    virtual void UnknownVirtual548();
    virtual void SetObjectReference(TESBoundObject* object);
    virtual void UnknownVirtual558();
    virtual void GetLinearVelocity(NiPoint3& velocity) const;
    virtual void ApplyMovementDelta(float delta, const NiPoint3A& translation, const NiPoint3& rotation);
    virtual void UnknownVirtual570();
    virtual void UnknownVirtual578();
    virtual void Disable();
    virtual void ResetInventory(bool leveledOnly);
    virtual NiAVObject* GetCurrent3D() const;
    virtual void UnknownVirtual598();
    virtual void UnknownVirtual5A0();
    virtual void UnknownVirtual5A8();
    virtual void UnknownVirtual5B0();
    virtual void UnknownVirtual5B8();
    virtual void UnknownVirtual5C0();
    virtual void UnknownVirtual5C8();
    virtual void UnknownVirtual5D0();
    virtual void UnknownVirtual5D8();
    virtual void UnknownVirtual5E0();
    virtual void SaveGameTest();
    virtual void UnknownVirtual5F0();
    virtual void SetParentCell(TESObjectCELL* cell);
    virtual bool IsDead(bool notEssential) const;
};

class Actor : public TESObjectREFR
{
public:
    bool IsKnockedOut() const;
};

class NiObjectNET {};
class NiAVObject : public NiObjectNET {};

class NiObject : public NiRefObject {};
class NiExtraData : public NiObject
{
public:
    const char* m_kName;
};

class NiIntegerExtraData : public NiExtraData
{
public:
    int m_iValue;
};

class BSXFlags : public NiIntegerExtraData
{
public:
    static BSXFlags* Find(NiObjectNET*);
};

namespace TESHavokUtilities
{
// src: PC_PDB_2019 0x14063bdc0
bool Should3DRagDoll(const TESObjectREFR* apRef, NiAVObject* ap3D)
{
    enum { FORM_TYPE_ACTOR = 0x41 };
    bool bRagDoll = false;
    const Actor* pActor = 0;
    if (apRef)
        pActor = apRef->cFormType == FORM_TYPE_ACTOR ? static_cast<const Actor*>(apRef) : 0;
    if (pActor)
    {
        if (apRef->IsDead(false) || pActor->IsKnockedOut())
            bRagDoll = true;
    }
    else
    {
        const BSXFlags* pFlags = BSXFlags::Find(ap3D);
        const int ragDollMask = 0x48;
        const int ragDollFlags = pFlags ? (pFlags->m_iValue & ragDollMask) : 0;
        if (ragDollFlags == ragDollMask)
            bRagDoll = true;
    }
    return bRagDoll;
}
}
}   // namespace f4m_14063bdc0

// @f4 0x14063bf40
namespace f4m_14063bf40 {
struct Output_14063bf40
{
    void* result;                    
    uint32_t state;                  
};

struct CallArgs_14063bf40
{
    void** value4Addr;               
    float* value3Addr;               
    void* value2;                    
    Output_14063bf40* output;        
};

void FUN_14063f370(void* context, CallArgs_14063bf40* args);
void FUN_141d6d8f0(void* result);
void FUN_141d6d8b0(void* result);

void FUN_14063bf40(void* context, void* value2, float value3, void* value4)
{
    CallArgs_14063bf40 args;
    Output_14063bf40 output;

    args.value2 = value2;
    output.result = 0;
    args.value4Addr = &value4;
    args.value3Addr = &value3;
    output.state = 2;
    args.output = &output;

    FUN_14063f370(context, &args);

    if (output.result != 0)
    {
        if (output.state == 0)
            FUN_141d6d8f0(output.result);
        else
            FUN_141d6d8b0(output.result);
    }
}
}   // namespace f4m_14063bf40
