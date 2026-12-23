// src/f4staging/f4blk_1403b0000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <emmintrin.h>
#include <intrin.h>
#include "BSSpinLock.h"

// @f4 0x1403b1010
namespace f4m_1403b1010 {
struct FUN_1403b1010_Target
{
    uint8_t unk00[0x40];
    uint8_t flags_40;
    uint8_t flags_41;
    uint8_t unk42[0x0e];
    void* ptr_50;
};

extern "C" void FUN_1403b1010(FUN_1403b1010_Target* self, float xmm1_val)
{
    if ((self->flags_40 & 1) != 0)
    {
        if ((self->flags_41 & 1) == 0)
        {
            void* rax_val = self->ptr_50;
            if (rax_val != nullptr)
            {
                float* target = reinterpret_cast<float*>(static_cast<uint8_t*>(rax_val) + 0x54);
                *target = xmm1_val;
            }
        }
    }
}
}   // namespace f4m_1403b1010

// @f4 0x1403b1040
namespace f4m_1403b1040 {
struct TargetStruct
{
    uint8_t unk00[0x40];
    uint8_t flag;
    uint8_t unk41[0xf];
    int32_t* unk50;
};

extern "C" int32_t FUN_1403b1040(TargetStruct* self)
{
    if (!(self->flag & 1))
    {
        if (self->unk50 != nullptr)
        {
            return *self->unk50;
        }
    }

    return 0;
}
}   // namespace f4m_1403b1040

// @f4 0x1403b1060
namespace f4m_1403b1060 {
struct TargetStruct
{
    uint8_t unk00[0x40];
    uint8_t flag;
    uint8_t unk41[0xf];
    int32_t* unk50;
};

extern "C" int32_t FUN_1403b1060(TargetStruct* self)
{
    if (!(self->flag & 1))
    {
        if (self->unk50 != nullptr)
        {
            return self->unk50[1];
        }
    }

    return 0;
}
}   // namespace f4m_1403b1060

// @f4 0x1403b1080
namespace f4m_1403b1080 {
uint32_t FUN_1403b1080(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint8_t value1 = *reinterpret_cast<const uint8_t*>(arg1 + 0x40);
    if (!((value1 & 1) != 0)) {
        const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x50);
        if (!(value2 == 0)) {
            const uint32_t value3 = *reinterpret_cast<const uint32_t*>(value2);
            *reinterpret_cast<uint32_t*>(arg2) = value3;
            const uint32_t value5 = *reinterpret_cast<const uint32_t*>(value2 + 0x4);
            *reinterpret_cast<uint32_t*>(arg3) = value5;
            return value5;
        }
        *reinterpret_cast<uint32_t*>(arg2) = 0;
        *reinterpret_cast<uint32_t*>(arg3) = 0;
        return 0;
    }
    *reinterpret_cast<uint32_t*>(arg2) = 0;
    *reinterpret_cast<uint32_t*>(arg3) = 0;
    return 0;
}
}   // namespace f4m_1403b1080

// @f4 0x1403b10b0
namespace f4m_1403b10b0 {
struct Obj_1403b10b0 {
    uint8_t unk00[0x40];
    uint8_t flags;
    uint8_t unk41[0xf];
    void* unk50;
};

struct Data_1403b10b0_Data {
    uint8_t unk00[0x1c];
    float value;
};

extern "C" float FUN_1403b10b0_Data_GetValue(Data_1403b10b0_Data* data)
{
    return data->value;
}

extern "C" float FUN_1403b10b0(Obj_1403b10b0* self)
{
    if (self->flags & 1)
    {
        return 0.0f;
    }

    void* ptr = self->unk50;
    if (ptr != nullptr)
    {
        return FUN_1403b10b0_Data_GetValue((Data_1403b10b0_Data*)ptr);
    }

    return 0.0f;
}
}   // namespace f4m_1403b10b0

// @f4 0x1403b10d0
namespace f4m_1403b10d0 {
struct Obj_1403b10d0 {
    uint8_t unk00[0x40];
    uint8_t flags;
    uint8_t unk41[0xf];
    void* unk50;
};

struct SubObj_1403b10d0 {
    uint8_t unk00[0x20];
    float value;
};

extern "C" float FUN_1403b10d0(Obj_1403b10d0* self)
{
    if (self->flags & 1)
    {
        return 0.0f;
    }

    void* ptr = self->unk50;
    if (ptr != nullptr)
    {
        return ((SubObj_1403b10d0*)ptr)->value;
    }

    return 0.0f;
}
}   // namespace f4m_1403b10d0

// @f4 0x1403b10f0
namespace f4m_1403b10f0 {
uint32_t FUN_1403b10f0(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint8_t value1 = *reinterpret_cast<const uint8_t*>(arg1 + 0x40);
    if (!((value1 & 1) != 0)) {
        const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x50);
        if (!(value2 == 0)) {
            const uint32_t value3 = *reinterpret_cast<const uint32_t*>(value2 + 0x1c);
            *reinterpret_cast<uint32_t*>(arg2) = value3;
            const uint32_t value5 = *reinterpret_cast<const uint32_t*>(value2 + 0x20);
            *reinterpret_cast<uint32_t*>(arg3) = value5;
            return value5;
        }
        *reinterpret_cast<uint32_t*>(arg2) = 0;
        *reinterpret_cast<uint32_t*>(arg3) = 0;
        return 0;
    }
    *reinterpret_cast<uint32_t*>(arg2) = 0;
    *reinterpret_cast<uint32_t*>(arg3) = 0;
    return 0;
}
}   // namespace f4m_1403b10f0

// @f4 0x1403b1120
namespace f4m_1403b1120 {
struct CellCoordData_1403b1120
{
    int32_t x;          
    int32_t y;          
    char pad08[0x14];
    float fX;           
    float fY;           
};

struct TESObjectCELL_1403b1120
{
    char pad00[0x40];
    uint8_t flags;      
    char pad41[0xf];
    CellCoordData_1403b1120* pCoord; 
};

void FUN_1403b1120(TESObjectCELL_1403b1120* pCell, int32_t x, int32_t y)
{
    if ((pCell->flags & 1) != 0)
        return;

    CellCoordData_1403b1120* pCoord = pCell->pCoord;
    if (pCoord == 0)
        return;

    pCoord->x = x;
    pCoord->y = y;
    pCoord->fX = (float)(x << 12);
    pCoord->fY = (float)(y << 12);
}
}   // namespace f4m_1403b1120

// @f4 0x1403b1160
namespace f4m_1403b1160 {
extern int32_t FUN_1403791c0(const void *owner, int32_t index);
// src: reasoned lookup of a captured value with an optional owner override.
int32_t GetCapturedOverrideComponent(const void *capture, int32_t index) {
  const uint8_t *data = static_cast<const uint8_t *>(capture);
  if (data[0x40] & 1) {
    const void *entry = *reinterpret_cast<void *const *>(data + 0x50);
    if (entry) {
      if (*reinterpret_cast<const uint32_t *>(static_cast<const uint8_t *>(entry) + 0x58) & 1) {
        const void *owner = *reinterpret_cast<void *const *>(data + 0xD8);
        if (owner)
          return FUN_1403791c0(owner, index);
      }
      return *reinterpret_cast<const int32_t *>(static_cast<const uint8_t *>(entry) + 0x28 + static_cast<int64_t>(index) * 4);
    }
  }
  return 0;
}
}   // namespace f4m_1403b1160

// @f4 0x1403b11a0
namespace f4m_1403b11a0 {
struct NiColor {
    float r, g, b;
    void setPacked(unsigned color) {
        const float scale = 1.0f / 255.0f;
        r = static_cast<unsigned char>(color) * scale;
        g = static_cast<unsigned char>(static_cast<unsigned short>(color) >> 8) * scale;
        b = static_cast<unsigned char>(color >> 16) * scale;
    }
};

struct InteriorData {
    unsigned char lighting[0x28];
    unsigned colors[7];
    float fresnelPower;
    unsigned char fogSettings[0x10];
    unsigned inherit;
};
struct BGSLightingTemplate;
struct TESObjectCELL {
    unsigned char formState[0x40];
    unsigned char cellFlags;
    unsigned char cellState[0xf];
    InteriorData* interior;
    unsigned char cellObjects[0x80];
    BGSLightingTemplate* lightingTemplate;
};
struct Sky;
struct World {
    unsigned char worldState[0x98];
    Sky* sky;
};
extern World* DAT_145aa4288;
extern NiColor DAT_145c0a048;
extern void FUN_140653d40(Sky*, BGSLightingTemplate*, unsigned, float, NiColor*, NiColor*, float*);

void FUN_1403b11a0(const TESObjectCELL* cell, NiColor* ambient, NiColor& specular, float& fresnel) {
    if ((cell->cellFlags & 1) && cell->interior) {
        const InteriorData* data = cell->interior;
        if ((data->inherit & 1) && cell->lightingTemplate) {
            FUN_140653d40(DAT_145aa4288->sky, cell->lightingTemplate, 0, 0.0f, ambient, &specular, &fresnel);
            return;
        }
        for (unsigned i = 0; i < 6; ++i)
            ambient[i].setPacked(data->colors[i]);
        specular.setPacked(data->colors[6]);
        fresnel = data->fresnelPower;
    } else {
        ambient[5] = DAT_145c0a048;
        ambient[4] = ambient[5];
        ambient[3] = ambient[5];
        ambient[2] = ambient[5];
        ambient[1] = ambient[5];
        ambient[0] = ambient[5];
        specular = DAT_145c0a048;
        fresnel = 1.0f;
    }
}
}   // namespace f4m_1403b11a0

// @f4 0x1403b14b0
namespace f4m_1403b14b0 {
struct LightingTemplate;
struct ExtraDataList;
struct Land;
struct NavMeshArray;
struct ObjectReference;
struct WaterEntry;
struct WaterUpdate;
struct WorldSpace;
struct LoadedCellData;

struct DirectionalAmbientLighting
{
    uint32_t axisColors[6];
    uint32_t specularTint;
    float fresnelPower;
};

struct InteriorLighting
{
    uint32_t ambientColor;
    uint32_t directionalColor;
    uint32_t nearFogColor;
    float nearFogDistance;
    float farFogDistance;
    uint32_t directionalRotationXY;
    uint32_t directionalRotationZ;
    float directionalFade;
    float clipDistance;
    float fogPower;
    DirectionalAmbientLighting ambientLighting;
    uint32_t farFogColor;
    float fogClamp;
    float lightFadeStart;
    float lightFadeEnd;
    uint32_t inheritanceFlags;
};

struct SpinLock
{
    uint32_t threadId;
    uint32_t lockCount;
};

struct CellReferenceArray
{
    ObjectReference** entries;
    uint32_t capacity;
    uint32_t allocatorPadding;
    uint32_t count;
};

struct CellWaterSet
{
    uint64_t tableReserved;
    uint32_t hashReserved;
    uint32_t capacity;
    uint32_t freeSlots;
    uint32_t lastFreeSlot;
    const WaterEntry* chainEnd;
    uint64_t allocatorReserved;
    WaterEntry* entries;
};

struct Cell
{
    void* formVtable;
    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formId;
    uint16_t inGameFormFlags;
    uint8_t formType;
    void* fullNameVtable;
    const char* fullName;
    SpinLock grassCreateLock;
    SpinLock grassTaskLock;
    uint16_t cellFlags;
    uint16_t cellGameFlags;
    uint8_t cellState;
    bool autoWaterLoaded;
    bool detached;
    ExtraDataList* extraData;
    InteriorLighting* interior;
    Land* land;
    float waterHeight;
    NavMeshArray* navMeshes;
    CellReferenceArray references;
    WaterUpdate* autoWater;
    CellWaterSet waterSet;
    SpinLock waterLock;
    WorldSpace* worldSpace;
    LoadedCellData* loadedData;
    LightingTemplate* lightingTemplate;
};

float FUN_1403791e0(const LightingTemplate* lightingTemplate);

static_assert(offsetof(Cell, cellFlags) == 0x40, "cell flags offset");
static_assert(offsetof(Cell, interior) == 0x50, "cell lighting offset");
static_assert(offsetof(Cell, lightingTemplate) == 0xD8, "lighting template offset");
static_assert(offsetof(InteriorLighting, inheritanceFlags) == 0x58, "inheritance flags offset");

float FUN_1403b14b0(const Cell* cell)
{
    const uint16_t interiorCell = 1;
    const uint32_t inheritAmbientLighting = 1;
    float fresnelPower = 1.0f;

    if ((cell->cellFlags & interiorCell) && cell->interior)
    {
        const InteriorLighting* interior = cell->interior;
        if ((interior->inheritanceFlags & inheritAmbientLighting) && cell->lightingTemplate)
            return FUN_1403791e0(cell->lightingTemplate);

        fresnelPower = interior->ambientLighting.fresnelPower;
    }
    return fresnelPower;
}
}   // namespace f4m_1403b14b0

// @f4 0x1403b14f0
namespace f4m_1403b14f0 {
struct SubObject_1403b14f0
{
    uint8_t unk00[0x28];
    uint8_t unk28[0x30];
    uint8_t flags58;                 
};

struct Owner_1403b14f0
{
    uint8_t unk00[0x40];
    uint8_t flags40;                 
    uint8_t unk41[0x0f];
    SubObject_1403b14f0* sub;        
    uint8_t unk58[0x80];
    void* extra;                     
};

void* FUN_1403b14f0(Owner_1403b14f0* owner)
{
    if ((owner->flags40 & 1) != 0)
    {
        SubObject_1403b14f0* sub = owner->sub;
        if (sub != 0)
        {
            if ((sub->flags58 & 1) != 0 && owner->extra != 0)
                return (uint8_t*)owner->extra + 0xb8;
            return (uint8_t*)sub + 0x28;
        }
    }
    return 0;
}
}   // namespace f4m_1403b14f0

// @f4 0x1403b1530
namespace f4m_1403b1530 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;   // thread memory context

struct ScopedMemoryContext_1403b1530
{
    explicit ScopedMemoryContext_1403b1530(uint32_t context) throw() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScopedMemoryContext_1403b1530() throw() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

struct Child_1403b1530;
void* AllocateDefaultAlignedBytes(size_t size) throw();
Child_1403b1530* FUN_14039c450(void* memory) throw();

struct Owner_1403b1530
{
    char pad00[0x10];
    uint32_t flags;         // 0x10
    char pad14[0x40 - 0x14];
    uint8_t flags40;        // 0x40
    char pad41[0x58 - 0x41];
    Child_1403b1530* child; // 0x58

    Child_1403b1530* FUN_1403b1530();
};

void FUN_1403a0810(Child_1403b1530* child, Owner_1403b1530* owner) throw();

static inline bool Bit13(uint32_t f) { return (f >> 13) & 1; }
Child_1403b1530* Owner_1403b1530::FUN_1403b1530()
{
    Child_1403b1530* result = 0;
    if (!(flags40 & 1) && !(flags & 0x400) && !Bit13(flags))
    {
        if (!child)
        {
            ScopedMemoryContext_1403b1530 context(0x69);
            void* memory = AllocateDefaultAlignedBytes(0x48);
            Child_1403b1530* created = 0;
            if (memory)
                created = FUN_14039c450(memory);
            child = created;
            FUN_1403a0810(created, this);
        }
        result = child;
    }
    return result;
}
}   // namespace f4m_1403b1530

// @f4 0x1403b1690
namespace f4m_1403b1690 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    void* unk68;
};

void* FUN_1403b1690(UnkObject* self) {
    return self->unk68;
}
}   // namespace f4m_1403b1690

// @f4 0x1403b16a0
namespace f4m_1403b16a0 {
struct Object;

struct Object
{
    uint8_t pad0[0x68];
    void* m68; // +0x68
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_140124690(void*);
void FUN_14074b700(void*);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void FUN_1403b16a0(Object* apArg1, void* apArg2)
{
    if (apArg1->m68 != 0)
    {
        void* value = apArg1->m68;
        FUN_14074b700(apArg1->m68);
        FUN_140124690(value);
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, value, 0);
        apArg1->m68 = apArg2;
        return;
    }
    apArg1->m68 = apArg2;
}
}   // namespace f4m_1403b16a0

// @f4 0x1403b1730
namespace f4m_1403b1730 {
extern "C" void FUN_1403c4720(void* self);
extern "C" void FUN_140126bf0(void* self, void** item, bool flag);

struct Cls_1403b1730 {
    uint8_t unk00[0x68];
    void* unk68;
    uint8_t unk70[0x50];
    uint32_t unk_c0;
    volatile long unk_c4;
};

struct RefCounted_1403b1730 {
    uint8_t unk00[0x30];
    volatile long refCount;
};

extern "C" bool FUN_1403b1730(Cls_1403b1730* self, void** item)
{
    bool result = false;
    FUN_1403c4720(self);
    if (self->unk68 != nullptr) {
        void* ptr = *item;
        void* local = ptr;
        if (ptr != nullptr) {
            _InterlockedIncrement(&reinterpret_cast<RefCounted_1403b1730*>(ptr)->refCount);
        }
        FUN_140126bf0(self->unk68, &local, true);
        result = true;
    }
    long eax = self->unk_c4;
    long ecx = eax - 1;
    if (ecx == 0) {
        self->unk_c0 = ecx;
        _mm_mfence();
        _InterlockedCompareExchange(&self->unk_c4, ecx, eax);
        return result;
    }
    _InterlockedDecrement(&self->unk_c4);
    return result;
}
}   // namespace f4m_1403b1730

// @f4 0x1403b1930
namespace f4m_1403b1930 {
class TESFile { public: bool GetMaster() const; };

class TESForm { public:
    TESFile* GetFile(int idx);
};

class NavMesh : public TESForm { public:
    char pad[0x30 - sizeof(void*) * 0];
    volatile long refCount;
};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class R = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer { public:
    BSTSmartPointer(const BSTSmartPointer& o) : pPtr(o.pPtr) { if (pPtr) _InterlockedIncrement(&pPtr->refCount); }
    ~BSTSmartPointer();
    T* pPtr;
};

class NavMeshArray { public:
    void RemoveNavMesh(BSTSmartPointer<NavMesh> spMesh);
};

class TESObjectCELL {
public:
    bool RemoveNavmesh(const BSTSmartPointer<NavMesh>& arspOldMesh);
private:
    void CellRefLockEnter();
public:

    char pad0[0x40];
    uint16_t sCellFlags;        // 0x40
    char pad1[0x68 - 0x42];
    NavMeshArray* pNavMeshes;   // 0x68
    char pad2[0xc0 - 0x70];
    BSSpinLock kSpinLock;       // 0xc0
};

// src: PC_PDB_2019 0x1403b1930
bool TESObjectCELL::RemoveNavmesh(const BSTSmartPointer<NavMesh>& arspOldMesh)
{
    bool removed = false;
    CellRefLockEnter();
    if (pNavMeshes) {
        TESFile* file = arspOldMesh.pPtr->GetFile(-1);
        if ((file && !arspOldMesh.pPtr->GetFile(-1)->GetMaster()) || (sCellFlags & 0x10)) {
            pNavMeshes->RemoveNavMesh(arspOldMesh);
            removed = true;
        }
    }
    kSpinLock.Unlock();
    return removed;
}
}   // namespace f4m_1403b1930

// @f4 0x1403b1a00
namespace f4m_1403b1a00 {
struct RefObject
{
    char field_0[0x30];
    long refCount;
};

struct RefObjectPtr
{
    RefObject* object;

    RefObjectPtr(const RefObjectPtr& other) : object(other.object)
    {
        if (object)
            _InterlockedIncrement(&object->refCount);
    }
    ~RefObjectPtr();
};

struct LockedOwner
{
    char field_0[0x40];
    uint32_t flags;
    char field_44[0x24];
    void* target;
    char field_70[0x50];
    BSSpinLock lock;
};

void FUN_1403c4720(LockedOwner* owner);
void* FUN_140153690(RefObject* object, int index);
bool FUN_140131f50(void* data);
void FUN_140126bf0(void* target, RefObjectPtr source, bool flag);
void FUN_14074b570(void* target, RefObjectPtr object);

bool FUN_1403b1a00(LockedOwner* owner, const RefObjectPtr& object, const RefObjectPtr& source)
{
    bool handled = false;
    FUN_1403c4720(owner);
    if (owner->target)
    {
        if ((FUN_140153690(object.object, -1) && !FUN_140131f50(FUN_140153690(object.object, -1))) ||
            (owner->flags & 0x10))
        {
            FUN_140126bf0(owner->target, source, true);
            FUN_14074b570(owner->target, object);
            handled = true;
        }
    }
    uint32_t lockCount = owner->lock.lockCount;
    if (lockCount - 1 == 0)
    {
        owner->lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&owner->lock.lockCount, 0, lockCount);
    }
    else
    {
        _InterlockedDecrement((long*)&owner->lock.lockCount);
    }
    return handled;
}
}   // namespace f4m_1403b1a00

// @f4 0x1403b1e80
namespace f4m_1403b1e80 {
struct NiNode;
struct NodeMethods {
  void *destructor;
  void (*deleteThis)(NiNode *);
  void *sceneMethods[56];
  void (*attachChild)(NiNode *, NiNode *, bool);
};
struct NiNode {
  NodeMethods *methods;
  long references;
  char sceneData[0x128-12];
  NiNode **children;
  unsigned short capacity, size;
  NiNode *child(unsigned short i) { return i < size ? children[i] : 0; }
};
struct BSPortalGraph { char graphState[0x70]; NiNode *root; };
template <class T> struct ArrayIterator {
  T *cursor;
  ArrayIterator(T *p) : cursor(p) {}
  T &operator*() const { return *cursor; }
  ArrayIterator &operator++() { ++cursor; return *this; }
  bool operator!=(const ArrayIterator &other) const { return cursor != other.cursor; }
};
typedef ArrayIterator<NiNode *> Iterator;
struct LoadedCellData {
  char cellState[0xd8];
  NiNode **attachedTransitionCells;
  size_t capacity;
  unsigned count;
  char sceneState[0x1b8-0xec];
  BSPortalGraph *graph;
  NiNode *root;

  bool empty() const { return count == 0; }
  Iterator begin() const { return empty() ? 0 : attachedTransitionCells; }
  Iterator end() const { return empty() ? 0 : attachedTransitionCells + count; }
};
struct TESWorldSpace { char worldData[0x88]; unsigned char flags; };
extern BSPortalGraph *FUN_1404949c0(TESWorldSpace *);
enum CellNode { ActorNode, MarkerNode, LandNode, StaticNode, DynamicNode, OcclusionPlane, PortalNode };
struct TESObjectCELL {
  char form[0x40];
  unsigned char flags;
  char state[0xc8-0x41];
  TESWorldSpace *world;
  LoadedCellData *loaded;
  NiNode *child(unsigned short i) {
    return loaded && loaded->root ? loaded->root->child(i) : 0;
  }
};
extern NiNode *DAT_146721b70;
extern void FUN_141cbcdc0(BSPortalGraph *, NiNode *);
extern void FUN_141cbd140(BSPortalGraph *, NiNode *);
struct VisibilityManager;
extern VisibilityManager *DAT_1458d0aa8;
extern void FUN_1427af460(VisibilityManager *, NiNode *);
// src: cell node indices, loaded cell data and the portal graph layout.
void FUN_1403b1e80(TESObjectCELL *cell) {
  BSPortalGraph *graph = cell->loaded ? cell->loaded->graph : 0;
  if (!graph)
    graph = !(cell->flags & 1) && cell->world ? FUN_1404949c0(cell->world) : 0;
  FUN_141cbcdc0(graph, cell->child(ActorNode));
  FUN_141cbcdc0(graph, DAT_146721b70->size <= OcclusionPlane ? 0 : DAT_146721b70->children[OcclusionPlane]);
  if (!(cell->flags & 1) && cell->world && (cell->world->flags & 0x40)) {
    for (unsigned i = 0; i < 4; ++i) {
      NiNode *root = cell->loaded ? cell->loaded->root : 0;
      NiNode *group = root ? root->child(LandNode) : 0;
      FUN_141cbcdc0(graph, group ? group->children[i] : 0);
    }
  }
  FUN_141cbcdc0(graph, cell->child(DynamicNode));
  if (cell->flags & 1) {
    NiNode *node = cell->child(PortalNode);
    node->methods->attachChild(node, graph->root, true);
  }
  FUN_141cbd140(graph, cell->child(StaticNode));
  if (LoadedCellData *data = cell->loaded) {
    auto &&it = data->begin();
    auto end = data->end();
    for (; it != end; ++it) {
      NiNode *node = *it;
      if (node) {
        _InterlockedIncrement(&node->references);
        FUN_141cbcdc0(graph, node);
        FUN_1427af460(DAT_1458d0aa8, node);
        long remaining = _InterlockedDecrement(&node->references);
        if (!remaining)
          node->methods->deleteThis(node);
      }
    }
  }
}
}   // namespace f4m_1403b1e80
