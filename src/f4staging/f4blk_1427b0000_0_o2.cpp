// src/f4staging/f4blk_1427b0000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <string.h>
#include "BSFixedString.h"
#include "NiRefObject.h"
#include "NiTransform.h"
#include "NiPoint3.h"
#include "BSScrapArray.h"
#include "BSTArray_inst.h"
#include <memory>
#include <new>
#include "BSTArray.h"

// @f4 0x1427b0290
namespace f4m_1427b0290 {
// Does nothing (an empty override or callback).
void FUN_1427b0290()
{
}
}   // namespace f4m_1427b0290

// @f4 0x1427b02a0
namespace f4m_1427b02a0 {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

extern "C" long volatile DAT_145fff094;
extern "C" long volatile DAT_145fff098;

enum BS_TASK_STATE : int;

class IOTask {
public:
    virtual void GenerateKey_1427b02a0();

protected:
    union {
        uint64_t iKey;
        struct {
            uint16_t sequence;
            uint16_t serialLow;
            uint16_t serialHigh;
            uint8_t type;
            uint8_t priority;
        } keyFields;
    };
    IOTask* pLeft;
    IOTask* pRight;
    IOTask** ppRoot;
    uint64_t uiParentAndBlack;
    volatile int iRefCount;
    BS_TASK_STATE eState;
    const bool bPausable;
};

class CellLoaderTask : public IOTask {
public:
    void GenerateKey_1427b02a0() override;
};

// src: PC_PDB_2019 0x1427b02a0
void CellLoaderTask::GenerateKey_1427b02a0()
{
    const unsigned int sequence = _InterlockedIncrement(&DAT_145fff094);
    const unsigned char priority = keyFields.priority;
    const unsigned int serial = _InterlockedIncrement(&DAT_145fff098);
    iKey = (int64_t(serial) << 16) + (uint64_t(priority) << 56) + static_cast<unsigned short>(sequence);
}
}   // namespace f4m_1427b02a0

// @f4 0x1427b02e0
namespace f4m_1427b02e0 {
// mov byte ptr [rip -> DAT_14671ec30], cl. // src: reasoned name

extern "C" { extern unsigned char DAT_14671ec30; }

void FUN_1427b02e0(char v)
{
    DAT_14671ec30 = v;
}
}   // namespace f4m_1427b02e0

// @f4 0x1427b02f0
namespace f4m_1427b02f0 {
// mov byte ptr [rip -> DAT_14671ec31], cl. // src: reasoned name

extern "C" { extern unsigned char DAT_14671ec31; }

void FUN_1427b02f0(char v)
{
    DAT_14671ec31 = v;
}
}   // namespace f4m_1427b02f0

// @f4 0x1427b0300
namespace f4m_1427b0300 {
extern float DAT_1438c41e8;

float FUN_1427b0300()
{
    return DAT_1438c41e8;
}
}   // namespace f4m_1427b0300

// @f4 0x1427b0310
namespace f4m_1427b0310 {
extern float DAT_1438c4178;

void FUN_1427b0310(float value)
{
    DAT_1438c4178 = value;
}
}   // namespace f4m_1427b0310

// @f4 0x1427b0320
namespace f4m_1427b0320 {
struct FormIdEntry {
  unsigned id;
  FormIdEntry *next;
  void set(unsigned value, FormIdEntry *following) {
    id = value;
    next = following;
  }
};
extern void FUN_141b107a0(unsigned *result, unsigned id, unsigned seed);
struct FormIdSet {
  unsigned state, capacity, freeCount, lastFree;
  FormIdEntry *end;
  void *allocator;
  FormIdEntry *entries;
  void FUN_1400b3e50();
  static unsigned hash(unsigned id) {
    unsigned result;
    FUN_141b107a0(&result, id, 0);
    return result;
  }
  FormIdEntry *getFree(FormIdEntry *table, unsigned mask) {
    FormIdEntry *slot = 0;
    unsigned remaining = freeCount;
    if (!remaining)
      return 0;
    while (!slot) {
      lastFree = (lastFree - 1) & mask;
      FormIdEntry *probe = table + lastFree;
      if (!probe->next)
        slot = probe;
    }
    --freeCount;
    return slot;
  }
};
extern FormIdSet DAT_1438c4200;
extern unsigned char DAT_14671ec32;

struct FormId {
  unsigned value;
};
void FUN_1427b0320(FormId form, bool remove) {
  const unsigned id = (form.value & 0x00ffffff) | 0xfe000000;
  if (remove) {
    size_t keyHash = DAT_1438c4200.hash(id);
    bool removed = false;
    FormIdEntry *table = DAT_1438c4200.entries;
    if (table) {
      FormIdEntry *entry = table + ((DAT_1438c4200.capacity - 1) & keyHash);
      if (entry->next) {
        FormIdEntry *previous = 0;
        do {
          if (entry->id == id) {
            removed = true;
            FormIdEntry *following = entry->next;
            if (following == DAT_1438c4200.end) {
              if (previous)
                previous->next = DAT_1438c4200.end;
              entry->next = 0;
            } else {
              entry->next = 0;
              memcpy_s(entry, sizeof(*entry), following, sizeof(*following));
              following->next = 0;
            }
            ++DAT_1438c4200.freeCount;
            break;
          }
          previous = entry;
          entry = entry->next;
        } while (entry != DAT_1438c4200.end);
      }
    }
    DAT_14671ec32 |= static_cast<unsigned char>(removed);
  } else {
    size_t keyHash = FormIdSet::hash(id);
    int result = 0;
    for (;;) {
      FormIdEntry *table = DAT_1438c4200.entries;
      if (table) {
        const size_t mask = DAT_1438c4200.capacity - 1;
        FormIdEntry *bucket = table + (mask & keyHash);
        if (!bucket->next) {
          bucket->set(id, DAT_1438c4200.end);
          --DAT_1438c4200.freeCount;
          result = 1;
          break;
        }
        FormIdEntry *found = bucket;
        do {
          if (found->id == id) {
            result = -1;
            break;
          }
          found = found->next;
        } while (found != DAT_1438c4200.end);
        if (result)
          break;
        FormIdEntry *slot =
            DAT_1438c4200.getFree(table, DAT_1438c4200.capacity - 1);
        if (slot) {
          FormIdEntry *home = table + ((DAT_1438c4200.capacity - 1) &
                                       size_t(DAT_1438c4200.hash(bucket->id)));

          if (bucket == home) {
            slot->set(id, bucket->next);
            bucket->next = slot;
          } else {
            while (home->next != bucket)
              home = home->next;
            memcpy_s(slot, sizeof(*slot), bucket, sizeof(*bucket));
            home->next = slot;
            bucket->set(id, DAT_1438c4200.end);
          }

          result = 1;
          break;
        }
      }
      DAT_1438c4200.FUN_1400b3e50();
    }
    DAT_14671ec32 |= static_cast<unsigned char>(result == 1);
  }
}
}   // namespace f4m_1427b0320

// @f4 0x1427b05f0
namespace f4m_1427b05f0 {
int32_t FUN_1428b8ba0(void* a, void* b, void* c, void* d, void* e);

// True when FUN_1428b8ba0 with two null trailing arguments returns non-zero.
bool FUN_1427b05f0(void* a, void* b, void* c)
{
    return FUN_1428b8ba0(a, b, c, 0, 0) != 0;
}
}   // namespace f4m_1427b05f0

// @f4 0x1427b0630
namespace f4m_1427b0630 {
class NiCollisionObject;
class NiExtraDataContainer;
class NiNode;
class NiTimeController;

template <class T>
class NiPointer
{
public:
    T* m_pObject;
};

template <class T, class Owner>
class NiTFlags
{
public:
    T uiUnknown00;  // meaning unknown
};

class NiObject : public NiRefObject {};

class NiObjectNET : public NiObject
{
public:
    BSFixedString m_kName;
    NiPointer<NiTimeController> m_spControllers;
    NiExtraDataContainer* pExtra;
};

class NiBound
{
public:
    NiPoint3 m_kCenter;
    float m_fRadius;
};

class NiAVObject : public NiObjectNET
{
public:
    NiNode* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
    NiBound m_kWorldBound;
    NiTransform m_kPreviousWorld;
    NiPointer<NiCollisionObject> m_spCollisionObject;
    NiTFlags<unsigned __int64, NiAVObject> m_uFlags;
    unsigned __int64 uiUserData;
    float fFadeAmount;
    unsigned char eMultType;
    unsigned char cMeshLODFadingLevel;
    unsigned char ucCurrentMeshLODLevel;
    unsigned char ucPreviousMeshLODLevel;
};

class NiFrustum
{
public:
    float fUnknown00;  // meaning unknown
    float fUnknown04;  // meaning unknown
    float fUnknown08;  // meaning unknown
    float fUnknown0C;  // meaning unknown
    float fUnknown10;  // meaning unknown
    float fUnknown14;  // meaning unknown
};

class NiCamera : public NiAVObject
{
public:
    float m_aafWorldToCam[4][4];  // World-to-camera matrix.
    NiFrustum m_kViewFrustum;
};

namespace Umbra
{
    enum MatrixFormat : int;

    class Matrix4x4
    {
    public:
        // Four columns of the camera matrix.
        float fUnknown00[4][4];  // meaning unknown
    };

    class Frustum
    {
    public:
        float fUnknown00;  // meaning unknown
        float fUnknown04;  // meaning unknown
        float fUnknown08;  // meaning unknown
        float fUnknown0C;  // meaning unknown
        float fUnknown10;  // meaning unknown
        float fUnknown14;  // meaning unknown
        int iUnknown18;  // meaning unknown
    };

    class CameraTransform
    {
    public:
        CameraTransform(const Matrix4x4&, const Frustum&, MatrixFormat);

        unsigned char m_mem[512];  // Camera transform storage.
    };
}

extern Umbra::CameraTransform& FUN_1428a8b10(Umbra::CameraTransform*, const Umbra::CameraTransform&);
extern float DAT_1438c41a0;
extern float DAT_1438c41b8;
extern bool DAT_14671ec30;
extern bool DAT_14671ec31;

namespace BSPrecomputedVisibility
{
    // src: PC_PDB_2019 0x1427b0630
    void SetupUmbraCameraTransform(NiCamera* apCamera, Umbra::CameraTransform& arOUTUmbraCameraTransform)
    {
        const NiFrustum& rViewFrustum = apCamera->m_kViewFrustum;
        const NiTransform& rWorld = apCamera->m_kWorld;
        float fNear = rViewFrustum.fUnknown10;
        if (DAT_14671ec30)
            fNear += DAT_1438c41a0;
        Umbra::Frustum frust = {
            fNear * rViewFrustum.fUnknown00, fNear * rViewFrustum.fUnknown04,
            fNear * rViewFrustum.fUnknown08, fNear * rViewFrustum.fUnknown0C,
            fNear, rViewFrustum.fUnknown14, 0
        };
        const NiPoint4* pEntry = rWorld.m_Rotate.m_pEntry;
        const NiPoint3 entry0 = {pEntry[0].v.x, pEntry[0].v.y, pEntry[0].v.z};  // Q14: Preserve grouped rotation loads.
        const NiPoint3 entry1 = {pEntry[1].v.x, pEntry[1].v.y, pEntry[1].v.z};  // Q14: Preserve grouped rotation loads.
        const NiPoint3 entry2 = {pEntry[2].v.x, pEntry[2].v.y, pEntry[2].v.z};  // Q14: Preserve grouped rotation loads.
        // Umbra uses the camera basis in reverse order and keeps the world translation.
        Umbra::Matrix4x4 cameraToWorld = {{
            {entry2.x, entry2.y, entry2.z, 0.0f},
            {entry1.x, entry1.y, entry1.z, 0.0f},
            {entry0.x, entry0.y, entry0.z, 0.0f},
            {rWorld.m_Translate.x, rWorld.m_Translate.y, rWorld.m_Translate.z, 1.0f},
        }};
        if (DAT_14671ec31)
            cameraToWorld.fUnknown00[3][2] -= DAT_1438c41b8;

        // The constructor takes the matrix format for column-major storage.
        FUN_1428a8b10(&arOUTUmbraCameraTransform,
                     Umbra::CameraTransform(cameraToWorld, frust, static_cast<Umbra::MatrixFormat>(0)));
    }
}
}   // namespace f4m_1427b0630

// @f4 0x1427b0800
namespace f4m_1427b0800 {
struct FormEntry {
    uint32_t key;
    uint32_t unk04;
    FormEntry* next;
};

extern FormEntry* DAT_1438c4220;
extern uint32_t DAT_1438c4204;
extern FormEntry* DAT_1438c4210;

void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);

bool FUN_1427b0800(uint32_t formId)
{
    uint32_t key = (formId & 0xffffff) | 0xfe000000;
    uint32_t hash;
    FUN_141b107a0(&hash, key, 0);
    FormEntry* found = 0;
    FormEntry* table = DAT_1438c4220;
    if (table) {
        FormEntry* e = table + ((DAT_1438c4204 - 1) & hash);
        if (e && e->next) {
            FormEntry* sentinel = DAT_1438c4210;
            do {
                if (e->key == key) {
                    found = e;
                    break;
                }
                e = e->next;
            } while (e && e != sentinel);
        }
    }
    return found == 0;
}
}   // namespace f4m_1427b0800

// @f4 0x1427b08d0
namespace f4m_1427b08d0 {
// The memory manager's deallocation entry.  src: symbol
// (?Deallocate@MemoryManager@@QEAAXPEAX_N@Z)
extern "C" void FUN_141b0f2e0(void* manager, void* memory, bool flag);

// Reads the pointer the gate vector holds.  src: symbol
// (?getPtr@GateStateVector@Umbra@@QEBAPEAXXZ)
extern "C" void* FUN_1428aeb00(void* stateVector);

// Initialises the memory manager once.  src: reasoned name
extern "C" void FUN_141b0f450(void* manager, uint32_t* state);

// The memory manager and its initialisation guard.  src: reasoned name
extern "C" uint8_t DAT_1438cc980[];
extern "C" uint32_t DAT_1438cce00;

// The Umbra gate-state vector and the gate count that goes with it.
// src: symbol (Umbra::GateStateVector)
extern "C" void* DAT_14671ec40;
extern "C" uint32_t DAT_14671ec38;

// Releases the Umbra gate-state vector and its storage.  src: reasoned name
void FUN_1427b08d0(void)
{
    if (DAT_14671ec40 != NULL) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);

        void* gates = FUN_1428aeb00(DAT_14671ec40);
        FUN_141b0f2e0(DAT_1438cc980, gates, true);

        void* storage = DAT_14671ec40;
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);

        FUN_141b0f2e0(DAT_1438cc980, storage, false);

        DAT_14671ec40 = NULL;
        DAT_14671ec38 = 0;
    }
}
}   // namespace f4m_1427b08d0

// @f4 0x1427b09d0
namespace f4m_1427b09d0 {
struct Object {
    uint8_t pad0[0x108];
    uint64_t flags;
};

struct Closure {
    void** a;
    void** b;
    uint8_t* c;
    void** d;
    void** e;
};

extern "C" bool FUN_1427b2210(void* a, Object* obj, void* b, uint8_t flag, void* d, void* e);
extern "C" void FUN_142809ce0(Object* obj);

int FUN_1427b09d0(Closure* self, Object* obj)
{
    void* e = *self->e;
    void* d = *self->d;
    uint8_t flag = *self->c;
    void* b = *self->b;
    void* a = *self->a;
    bool result = FUN_1427b2210(a, obj, b, flag, d, e);
    if (flag)
    {
        if (result)
            obj->flags |= 0x40000000000ULL;
        else
            obj->flags &= 0xfffffbffffffffffULL;
    }
    if (result)
        FUN_142809ce0(obj);
    return 1;
}
}   // namespace f4m_1427b09d0

// @f4 0x1427b0aa0
namespace f4m_1427b0aa0 {
// src: reasoned
class NiAVObject { public: char pad[0x108]; unsigned __int64 flags; };
struct Lam {
    void** p0; void** p1; unsigned char* p2; void** p3; void** p4;
};
bool FUN_1427b28d0(void* a, NiAVObject* obj, void* b, unsigned char c, void* d, void* e);
void FUN_142809ce0(NiAVObject* obj);
int FUN_1427b0aa0(Lam* self, NiAVObject* obj)
{
    void* e = *self->p4;
    void* d = *self->p3;
    unsigned char b = *self->p2;
    void* p1 = *self->p1;
    void* p0 = *self->p0;
    bool r = FUN_1427b28d0(p0, obj, p1, b, d, e);
    if (b) {
        if (r) {
            obj->flags |= 0x40000000000ULL;
        } else {
            obj->flags &= 0xfffffbffffffffffULL;
            return 1;
        }
    }
    if (r)
        FUN_142809ce0(obj);
    return 1;
}
}   // namespace f4m_1427b0aa0

// @f4 0x1427b0b70
namespace f4m_1427b0b70 {
class NiAVObject;

namespace Umbra {

class OcclusionBuffer;

// src: PC_PDB_2019 (type name), reasoned component names
class Vector3 {
public:
    float x;
    float y;
    float z;
};

}  // namespace Umbra

namespace BSPreCulledObjects {

// src: PC_PDB_2019 (type name), reasoned member names
struct ObjectRecord {
    NiAVObject* object;
    uint32_t flags;
};

}  // namespace BSPreCulledObjects

// src: PC_PDB_2019
struct BSTObjectArenaScrapAlloc;

// src: PC_PDB_2019
template <class T, class Allocator, unsigned int PageSize>
class BSTObjectArena {
    void* Reserve();

public:
    void Add(const T& item)
    {
        if (void* storage = Reserve())
            ::new (storage) T(item);
    }
};

uint32_t FUN_1427b4d10(BSTArray<Umbra::Vector3, BSScrapArrayAllocator>* array,
                        const Umbra::Vector3& item);

int FUN_1428b8ba0(const Umbra::OcclusionBuffer* buffer, const Umbra::Vector3& minimum,
                  const Umbra::Vector3& maximum, uint32_t flags, float* contribution);

// src: reasoned from the sphere and object data consumed by the query
struct VisibilityRecordData {
    NiPoint3 center;
    float radius;
    BSPreCulledObjects::ObjectRecord record;
};

enum { kCulled = 1 };  // src: reasoned from the flag set when visibility fails

// src: PC_PDB_2019 (closure name), reasoned capture names
struct lambda_19e804bac9710f6c4d44edf136a92d57 {
    Umbra::Vector3& minimum;
    Umbra::Vector3& maximum;
    const Umbra::OcclusionBuffer*& occlusionBuffer;
    BSTObjectArena<BSPreCulledObjects::ObjectRecord, BSTObjectArenaScrapAlloc, 512>*& records;
    BSTArray<Umbra::Vector3, BSScrapArrayAllocator>*& visibleBounds;
    bool& anyVisible;

    bool operator()(const VisibilityRecordData& rdata) const;
};

// src: PC_PDB_2019 0x1427b0b70
bool lambda_19e804bac9710f6c4d44edf136a92d57::operator()(const VisibilityRecordData& rdata) const
{
    bool visible;
    if (!(rdata.record.flags & kCulled) && rdata.radius > 0.0f) {
        const float radius = rdata.radius;
        Umbra::Vector3& boundsMin = minimum;
        Umbra::Vector3& boundsMax = maximum;
        boundsMin.x = rdata.center.x - radius;
        boundsMin.y = rdata.center.y - radius;
        boundsMin.z = rdata.center.z - radius;
        boundsMax.x = radius + rdata.center.x;
        boundsMax.y = radius + rdata.center.y;
        boundsMax.z = radius + rdata.center.z;
        visible = FUN_1428b8ba0(std::addressof(*occlusionBuffer), boundsMin, boundsMax, 0, 0) != 0;
    } else {
        visible = false;
    }

    BSPreCulledObjects::ObjectRecord newRecord;
    newRecord.object = rdata.record.object;
    newRecord.flags = rdata.record.flags;
    if (!visible)
        newRecord.flags |= kCulled;

    records->Add(newRecord);
    BSTArray<Umbra::Vector3, BSScrapArrayAllocator>* const noBounds = nullptr;
    if (visible && memcmp(&visibleBounds, &noBounds, sizeof noBounds) != 0) {
        FUN_1427b4d10(visibleBounds, minimum);
        FUN_1427b4d10(visibleBounds, maximum);
    }
    anyVisible = anyVisible || visible;
    return true;
}
}   // namespace f4m_1427b0b70

// @f4 0x1427b0ce0
namespace f4m_1427b0ce0 {
// src: Umbra vector array symbol and coordinate accesses.
struct Umbra_Vector3
{
    float x;
    float y;
    float z;
};

// src: Add symbol for the array of bounding-box corners.
class Umbra_Vector3Array
{
public:
    uint32_t Add(const Umbra_Vector3& point);
};

// src: sibling object visibility callback.
namespace BSPreCulledObjects
{
    struct ObjectRecord
    {
        const void* object;
        uint32_t flags;
    };
}

// src: sibling object visibility callback.
struct VisibilityRenderData
{
    Umbra_Vector3 center;
    float radius;
    BSPreCulledObjects::ObjectRecord record;
};

// src: reasoned name for the output array of object records.
struct VisibilityRecordArray : BSTArrayHeapAllocator, BSTArrayBase
{
};

// src: sibling object visibility callback.
struct UmbraVisibilityQuery;
extern "C" int FUN_1428b8ba0(UmbraVisibilityQuery* query, const Umbra_Vector3& minimum,
                             const Umbra_Vector3& maximum, void* firstOutput, void* secondOutput);

// src: PC_PDB_2019 0x1427b0ce0
struct lambda_bc444eb2347b2f877a69513b65529770
{
    Umbra_Vector3& minimum;
    Umbra_Vector3& maximum;
    UmbraVisibilityQuery*& query;
    VisibilityRecordArray*& records;
    Umbra_Vector3Array*& corners;
    bool& anyVisible;

    bool operator()(const VisibilityRenderData& rdata) const;
};

// src: PC_PDB_2019 0x1427b0ce0
bool lambda_bc444eb2347b2f877a69513b65529770::operator()(const VisibilityRenderData& rdata) const
{
    bool visible;
    if (!(rdata.record.flags & 1) && rdata.radius > 0.0f)
    {
        const float radius = rdata.radius;
        Umbra_Vector3& lower = minimum;
        Umbra_Vector3& upper = maximum;
        UmbraVisibilityQuery* activeQuery = query;
        lower.x = rdata.center.x - radius;
        lower.y = rdata.center.y - radius;
        lower.z = rdata.center.z - radius;
        upper.x = radius + rdata.center.x;
        upper.y = radius + rdata.center.y;
        upper.z = radius + rdata.center.z;
        visible = FUN_1428b8ba0(activeQuery, lower, upper, nullptr, nullptr) != 0;
    }
    else
    {
        visible = false;
    }

    BSPreCulledObjects::ObjectRecord newRecord = {rdata.record.object, rdata.record.flags};
    if (!visible)
        newRecord.flags |= 1;

    VisibilityRecordArray* output = records;
    const uint32_t capacity = output->capacity;
    BSTArrayBase& base = *output;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(output);
    uint32_t index = base.AddUninitialized(allocator, capacity, sizeof(BSPreCulledObjects::ObjectRecord));
    if (index != UINT32_MAX)
        new (static_cast<BSPreCulledObjects::ObjectRecord*>(output->data) + index) BSPreCulledObjects::ObjectRecord(newRecord);

    if (visible && corners)
    {
        minimum = minimum; // Q14: Retain the separate read of the optional array pointer.
        corners->Add(minimum);
        corners->Add(maximum);
    }

    if (anyVisible || visible)
        anyVisible = true;
    else
        anyVisible = visible;
    return true;
}
}   // namespace f4m_1427b0ce0

// @f4 0x1427b0e80
namespace f4m_1427b0e80 {
struct Umbra_Vector3
{
    float x, y, z;
};

struct Umbra_Vector3ArrayScrap
{
    unsigned int Add(const Umbra_Vector3& point);
};

struct UmbraVisibilityQuery;
extern "C" bool FUN_1428b11d0(UmbraVisibilityQuery* query, const Umbra_Vector3& minimum,
                              const Umbra_Vector3& maximum);

namespace BSPreCulledObjects
{
    struct ObjectRecord
    {
        const void* object;
        uint32_t flags;
    };
}

struct BSTObjectArenaScrapAlloc;

template <class T, class Alloc, unsigned int PageSize>
class BSTObjectArena
{
    void* Reserve();

public:
    void Add(T item)
    {
        new (Reserve()) T(item);
    }
};

struct VisibilityRenderData
{
    Umbra_Vector3 center;
    float radius;
    BSPreCulledObjects::ObjectRecord record;
};

class lambda_1b5e2df3ec943d514550d93ec9b8cbb2
{
    typedef BSTObjectArena<BSPreCulledObjects::ObjectRecord, BSTObjectArenaScrapAlloc, 512> ObjectArena;

    Umbra_Vector3& minimum;
    Umbra_Vector3& maximum;
    UmbraVisibilityQuery*& query;
    ObjectArena*& records;
    Umbra_Vector3ArrayScrap*& bounds;
    bool& hasVisibleObjects;

public:
    bool operator()(const VisibilityRenderData& rdata) const;
};

// src: PC_PDB_2019 0x1427b0e80
bool lambda_1b5e2df3ec943d514550d93ec9b8cbb2::operator()(const VisibilityRenderData& rdata) const
{
    bool visible;
    if (!(rdata.record.flags & 1) && rdata.radius > 0.0f)
    {
        const float radius = rdata.radius;
        Umbra_Vector3& lower = minimum;
        Umbra_Vector3& upper = maximum;
        UmbraVisibilityQuery* visibilityQuery = query;
        lower.x = rdata.center.x - radius;
        lower.y = rdata.center.y - radius;
        lower.z = rdata.center.z - radius;
        upper.x = radius + rdata.center.x;
        upper.y = radius + rdata.center.y;
        upper.z = radius + rdata.center.z;
        visible = FUN_1428b11d0(visibilityQuery, lower, upper);
    }
    else
    {
        visible = false;
    }

    BSPreCulledObjects::ObjectRecord newRecord;
    newRecord.object = rdata.record.object;
    newRecord.flags = rdata.record.flags;
    if (!visible)
        newRecord.flags |= 1;
    records->Add(newRecord);

    if (visible && bounds)
    {
        minimum = minimum;
        bounds->Add(minimum);
        bounds->Add(maximum);
    }

    hasVisibleObjects = hasVisibleObjects || visible;
    return true;
}
}   // namespace f4m_1427b0e80

// @f4 0x1427b0fe0
namespace f4m_1427b0fe0 {
// src: PC_PDB_2019 (array element in the Add declaration)
struct Umbra_Vector3
{
    float x;
    float y;
    float z;
};

// src: PC_PDB_2019 0x1427b4d90
class Umbra_Vector3Array
{
public:
    unsigned int Add(const Umbra_Vector3& point);
};

namespace Umbra
{
    class OcclusionBuffer;
}

extern "C" bool FUN_1428b11d0(const Umbra::OcclusionBuffer* query, const Umbra_Vector3& minimum,
                             const Umbra_Vector3& maximum);

namespace BSPreCulledObjects
{
    // src: PC_PDB_2019 (record array element)
    struct ObjectRecord
    {
        const void* object;
        uint32_t flags;
    };
}

// src: reasoned name for the input sphere and its object record
struct VisibilityRenderData
{
    Umbra_Vector3 center;
    float radius;
    BSPreCulledObjects::ObjectRecord record;
};

struct lambda_c57c01cdcf7597103e6d09a2b57f4430
{
    typedef BSTArray<BSPreCulledObjects::ObjectRecord, BSTArrayHeapAllocator> ObjectArray;

    Umbra_Vector3& minimum;
    Umbra_Vector3& maximum;
    const Umbra::OcclusionBuffer*& query;
    ObjectArray* const& records;
    Umbra_Vector3Array* const& bounds;
    bool& hasVisibleObjects;

    bool operator()(const VisibilityRenderData& rdata) const;
};

// src: PC_PDB_2019 0x1427b0fe0
bool lambda_c57c01cdcf7597103e6d09a2b57f4430::operator()(const VisibilityRenderData& rdata) const
{
    const uint32_t kSkipBoundsTest = 1;
    bool visible;
    if (!(rdata.record.flags & kSkipBoundsTest) && rdata.radius > 0.0f)
    {
        const float radius = rdata.radius;
        Umbra_Vector3& lower = minimum;
        Umbra_Vector3& upper = maximum;
        const Umbra::OcclusionBuffer* visibilityQuery = query;
        lower.x = rdata.center.x - radius;
        lower.y = rdata.center.y - radius;
        lower.z = rdata.center.z - radius;
        upper.x = radius + rdata.center.x;
        upper.y = radius + rdata.center.y;
        upper.z = radius + rdata.center.z;
        visible = FUN_1428b11d0(visibilityQuery, lower, upper);
    }
    else
    {
        visible = false;
    }

    BSPreCulledObjects::ObjectRecord newRecord;
    newRecord.object = rdata.record.object;
    newRecord.flags = rdata.record.flags;
    if (!visible)
        newRecord.flags |= kSkipBoundsTest;

    ObjectArray* output = records;
    // Q14: Read the capacity before constructing the allocator functor.
    const uint32_t capacity = output->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(output);
    const uint32_t index = output->AddUninitialized(allocator, capacity, sizeof(newRecord));
    if (index != UINT32_MAX)
        new (static_cast<BSPreCulledObjects::ObjectRecord*>(output->data) + index)
            BSPreCulledObjects::ObjectRecord(newRecord);

    if (visible && bounds)
    {
        // Q14: Preserve separate evaluation of the bounds capture for the first append.
        minimum = minimum;
        bounds->Add(minimum);
        bounds->Add(maximum);
    }

    hasVisibleObjects = hasVisibleObjects || visible;
    return true;
}
}   // namespace f4m_1427b0fe0
