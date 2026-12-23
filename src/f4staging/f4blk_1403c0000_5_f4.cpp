// src/f4staging/f4blk_1403c0000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <new>
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x1403c5280
namespace f4m_1403c5280 {
extern __declspec(thread) unsigned DAT_146a8c9c0;
struct MemoryContext {
  unsigned previous;
  MemoryContext(unsigned id) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = id; }
  ~MemoryContext() { DAT_146a8c9c0 = previous; }
};

class NiPoint3 {
public:
  float x, y, z;
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
};
struct __declspec(align(16)) hknpWorldCinfo {
  char bodySettings[0x72];
  unsigned char m_leavingBroadPhaseBehavior;
  char solverSettings[0x8d];
  hknpWorldCinfo();
  ~hknpWorldCinfo();
  void setBroadPhaseSize(float);
};
struct hknpEventSignal;
struct hknpEventHandlerInput;
struct hknpEvent;
class FOCollisionListener;
class hknpModifier;
class hknpModifierManager;
class hknpWorld : public hkReferencedObject {
public:
  char simulationState[0x150 - sizeof(hkReferencedObject)];
  hknpModifierManager *m_modifierManager;
};
extern char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
extern void FUN_141b0f450(char *, unsigned *);
extern void *FUN_141b0efd0(void *, size_t, unsigned, bool);
static inline void *Allocate(size_t size, unsigned alignment) {
  if (DAT_1438cce00 != 2)
    FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
  return FUN_141b0efd0(DAT_1438cc980, size, alignment, alignment != 0);
}
class bhkTrapListener {
  void *vtable;
};
class BGSZoneTargetListener {
  char listenerData[16];
};
class TESTrapListener : public BGSZoneTargetListener, public bhkTrapListener {
  char trapData[16];

public:
  static void *operator new(size_t n) throw() { return Allocate(n, 0); }
  TESTrapListener();
};
class bhkWorld;
struct WorldDispatch {
  void *inherited[40];
  bool (*Update)(bhkWorld *, unsigned);
};
class bhkWorld {
public:
  WorldDispatch *dispatch;
  char systemData[0x58];
  hkRefPtr<hknpWorld> spWorldNP;
  char worldData[0x10a];
  bool bEnabled;
  char remaining[13];
  static void *operator new(size_t n) throw() { return Allocate(n, 16); }
  bhkWorld(const hknpWorldCinfo &);
  void AddTrapListener(bhkTrapListener *);
  void SetOrigin(const NiPoint3 &);
};
class bhkWorldM : public bhkWorld {
  char exteriorState[0x30];

public:
  bhkWorldM(const hknpWorldCinfo &, const hkVector4f &, const hkVector4f &);
};
static_assert(sizeof(bhkWorld) == 0x180, "bhkWorld size");
static_assert(sizeof(bhkWorldM) == 0x1b0, "bhkWorldM size");
static_assert(sizeof(TESTrapListener) == 0x28, "TESTrapListener size");
class NavMeshObstacleManager {
public:
  void SubscribeToBodyRemoval(bhkWorld &);
};
extern unsigned DAT_1436e9c48;
extern float DAT_1459d6d0c, DAT_1459d6c00;
extern bool DAT_1458d08b0;
extern NavMeshObstacleManager *DAT_1458d0af8;
extern FOCollisionListener *DAT_1458d0ad0;
extern hknpModifier *DAT_1459d6df8, *DAT_1459d6df0, *DAT_1459d6e00;
extern void FUN_140632080(bhkWorld *);
extern hknpEventSignal &FUN_1414c1b50(hknpWorld *, int);
struct hknpCollisionFlags : hkFlags<void, int> {
  hknpCollisionFlags(int value) : hkFlags<void, int>(value) {}
};
class hknpModifierManager {
public:
  enum Priority { Normal = 1 };
  void addModifier(hknpCollisionFlags, hknpModifier *, Priority);
};
template <class T> class BSTSingletonSDMOpStaticBuffer {};
template <class T, class Policy> class BSTSDMTraits {};
template <class T>
class BSTSingletonSDMBase
    : public BSTSDMTraits<T, BSTSingletonSDMOpStaticBuffer<T>>,
      public BSTSingletonSDMOpStaticBuffer<T> {};
template <class T> class BSTSingletonSDM : public BSTSingletonSDMBase<T> {};
class FOCollisionListener : public BSTSingletonSDM<FOCollisionListener> {
public:
  virtual ~FOCollisionListener();
  void OnContactImpulseEvent(const hknpEventHandlerInput &, const hknpEvent &);
};
typedef void (FOCollisionListener::*ContactMethod)(
    const hknpEventHandlerInput &, const hknpEvent &);
extern void *FUN_1403d25c0(hknpEventSignal *, FOCollisionListener *,
                           ContactMethod, const char *);
class TESObjectCELL {
  char formData[0x40];
  unsigned short sCellFlags;
  bool IsInterior() const { return (sCellFlags & 1) != 0; }
  static bhkWorld *CreateWorld(NiPoint3 &, TESObjectCELL *);
};

// src: PC_PDB_2019 0x1403c5280
bhkWorld *TESObjectCELL::CreateWorld(NiPoint3 &arCenter,
                                     TESObjectCELL *apCell) {
  MemoryContext context(0x33);
  bool interior = apCell && apCell->IsInterior();
  hknpWorldCinfo hkwInfo;
  float broadPhaseSize = interior ? DAT_1459d6d0c : 147456.0f;
  hkwInfo.setBroadPhaseSize(broadPhaseSize * DAT_1459d6c00);
  hkwInfo.m_leavingBroadPhaseBehavior = 0;
  bhkWorld *world;
  if (interior) {
    world = new bhkWorld(hkwInfo);
  } else {
    float width = static_cast<float>(static_cast<int>(DAT_1436e9c48 << 11)) *
                  DAT_1459d6c00;
    float border = DAT_1459d6c00 * 63488.0f;
    hkVector4f worldSize(width, width, width);
    hkVector4f borderSize(border, border, border);
    world = new bhkWorldM(hkwInfo, worldSize, borderSize);
  }
  FUN_1403d25c0(&FUN_1414c1b50(world->spWorldNP.val(), 3), DAT_1458d0ad0,
                &FOCollisionListener::OnContactImpulseEvent, "FOCollision");
  FUN_140632080(world);
  world->spWorldNP->m_modifierManager->addModifier(0x20000, DAT_1459d6df8,
                                                   hknpModifierManager::Normal);
  world->spWorldNP->m_modifierManager->addModifier(0x8000000, DAT_1459d6df0,
                                                   hknpModifierManager::Normal);
  world->spWorldNP->m_modifierManager->addModifier(2, DAT_1459d6e00,
                                                   hknpModifierManager::Normal);
  world->AddTrapListener(new TESTrapListener);
  DAT_1458d0af8->SubscribeToBodyRemoval(*world);
  NiPoint3 havokOrigin(arCenter.x, arCenter.y, interior ? arCenter.z : 0);
  world->SetOrigin(havokOrigin);
  world->dispatch->Update(world, 0);
  world->bEnabled = !DAT_1458d08b0;
  return world;
}
}   // namespace f4m_1403c5280

// @f4 0x1403c55d0
namespace f4m_1403c55d0 {
class NiPoint3;
class TESObjectCELL;
class TESObjectCELL {
private:
    static void MoveExteriorWorld(NiPoint3 const & arCenter);
};

extern uint64_t * DAT_1458d0a90;
extern float DAT_1459d6c00;
extern __declspec(thread) uint32_t DAT_146a8c9c0;
bool FUN_141db5110(uint8_t *, uint8_t *);

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }
    uint32_t uiPrevious;
};
// src: PC_PDB_2019 0x1403c55d0
void TESObjectCELL::MoveExteriorWorld(NiPoint3 const & arCenter)
{
    uint8_t * a1 = (uint8_t *)&arCenter;
    uint64_t *v3;

    MemoryContextScope ctx0(0x33);
    v3 = DAT_1458d0a90;
    if ((uint8_t *)*v3 != (uint8_t *)0x0) {
        struct { float f0; float f1; float f2; float f3; } m_s18;
        m_s18.f0 = DAT_1459d6c00 * *(float *)a1;
        m_s18.f1 = DAT_1459d6c00 * *(float *)(a1 + 4);
        m_s18.f2 = DAT_1459d6c00 * *(float *)(a1 + 8);
        m_s18.f3 = 0.0f;
        FUN_141db5110((uint8_t *)*v3,(uint8_t *)&m_s18.f0);
    }
    return;
}
}   // namespace f4m_1403c55d0

// @f4 0x1403c5670
namespace f4m_1403c5670 {
class CellHfCollision;
class ExtraDataList;
class NiAVObject;
class bhkWorld;
extern class bhkWorld * FUN_140094f80(ExtraDataList const *self);
extern class CellHfCollision * FUN_140095130(ExtraDataList const *self);
extern void FUN_14005c390(CellHfCollision *self);
extern bool FUN_141d70d60(class NiAVObject * apObject, bool abRecurse, bool abForce);

class bhkWorld {
    char worldState[0x172];
public:
    bool bEnabled;
};
struct WorldManager { bhkWorld* world; };
extern WorldManager* DAT_1458d0a90;
class NiAVObject {
public:
    virtual ~NiAVObject();
    virtual void DeleteThis();
    long refCount;
};
template<class T> class NiPointer {
    T* ptr;
public:
    NiPointer(const NiPointer& other) : ptr(other.ptr) {
        if (ptr) _InterlockedIncrement(&ptr->refCount);
    }
    ~NiPointer() {
        if (ptr) {
            unsigned count = _InterlockedDecrement(&ptr->refCount);
            if (!count) ptr->DeleteThis();
        }
    }
    operator T*() const { return ptr; }
};
class BSTIteratorBase { public: ~BSTIteratorBase() {} };
template<class T> struct ArrayIterator : BSTIteratorBase {
    T* current;
    ArrayIterator(T* p) : current(p) {}
    T& operator*() const { return *current; }
    bool operator!=(const ArrayIterator& rhs) const { return current != rhs.current; }
    void operator++() { ++current; }
};
template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    ArrayIterator<T> begin() { T* first = nullptr; if (size) first = static_cast<T*>(data); return first; }
    ArrayIterator<T> end() { return !size ? nullptr : static_cast<T*>(data) + size; }
};
struct CellNode {
    char nodeState[0x128];
    NiAVObject** children;
    unsigned short capacity, extent;
    NiAVObject* GetChildAt(unsigned short index) {
        return index < extent ? children[index] : nullptr;
    }
};
struct LOADED_CELL_DATA {
    char cellState[0xc0];
    BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> PreCombinedA;
    char sceneState[0xe8];
    CellNode* spCell3D;
};
class TESObjectCELL {
    char formAndLockState[0x40];
    unsigned short sCellFlags;
    char state[6];
    ExtraDataList* spExtraList;
    char referencesAndWorld[0x80];
    LOADED_CELL_DATA* pLoadedData;
    bool IsInterior() const { return (sCellFlags & 1) != 0; }
    bhkWorld* GetbhkWorld() const { return IsInterior() ? FUN_140094f80(spExtraList) : DAT_1458d0a90->world; }
    void DetachHavok();
public:
    void SetWaterObjectsDisabled(bool);
};

// src: PC_PDB_2019 0x1403c5670
void TESObjectCELL::DetachHavok()
{
    if (IsInterior()) {
        bhkWorld* world = GetbhkWorld();
        if (world) world->bEnabled = false;
    } else {
        CellHfCollision* collision = FUN_140095130(spExtraList);
        if (collision) FUN_14005c390(collision);
        if (GetbhkWorld()) {
            if (pLoadedData && pLoadedData->spCell3D) {
                NiAVObject* child = pLoadedData->spCell3D->GetChildAt(2);
                if (child) FUN_141d70d60(child, true, false);
            }
            if (pLoadedData && pLoadedData->PreCombinedA.size) {
                for (auto object : pLoadedData->PreCombinedA)
                    FUN_141d70d60(object, true, false);
            }
        }
    }
    SetWaterObjectsDisabled(true);
}
}   // namespace f4m_1403c5670

// @f4 0x1403c5c00
namespace f4m_1403c5c00 {
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

template <class T>
class BSTArray
{
public:
    ~BSTArray()
    {
        if (allocator.data)
        {
            allocator.Deallocate();
            base.size = 0;
        }
        FUN_141b10fc0(&base);
        FUN_141b11250(&allocator);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        long lCount = _InterlockedDecrement(&m_uiRefCount);
        CheckDelete(lCount);
    }

    void CheckDelete(const long& lCount)
    {
        if (lCount == 0)
            DeleteThis();
    }

    volatile long m_uiRefCount;
};

template <class T>
class NiPointer
{
public:
    static void DecRef(T*& rpObject)
    {
        if (rpObject)
            rpObject->DecRefCount();
    }

    ~NiPointer()
    {
        T* pObject = m_pObject;
        DecRef(pObject);
    }

    void Release()
    {
        T* pObject = m_pObject;
        if (pObject)
        {
            m_pObject = 0;
            DecRef(pObject);
        }
    }

    T* m_pObject;
};

class BSFixedString
{
public:
    ~BSFixedString();

    void* pData;
};

class BSInstanceTriShape : public NiRefObject
{
};


class CellGrassData
{
public:
    ~CellGrassData();

    unsigned __int64 uiGrassTypeKey;
    BSFixedString GrassModelKey;
    NiPointer<BSInstanceTriShape> pTriShape;
    BSTArray<unsigned int> HandleA;
};

// src: PC_PDB_2019 0x1403c5c00
CellGrassData::~CellGrassData()
{
    pTriShape.Release();
}
}   // namespace f4m_1403c5c00
