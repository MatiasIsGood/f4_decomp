// src/f4staging/f4blk_140390000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <string.h>
#include "BSSimpleList.h"

// @f4 0x1403971f0
namespace f4m_1403971f0 {
// src: PC_PDB_2019 0x1403971f0 (declaration types; members are read and written at byte offsets)

extern float DAT_1459d66d0;
extern float DAT_1459d66d4;
extern uint64_t DAT_1459d66c0;
extern uint64_t DAT_1459d66c8;
extern uint64_t DAT_145aa4288;
extern uint8_t DAT_1459d66d8[];
extern uint8_t DAT_1459d66dc[];
void FUN_1400244d0(uint8_t*, uint8_t*);
void FUN_1403986c0(uint64_t, uint8_t*, uint32_t, uint32_t);

void FUN_1403971f0(float a0)
{
    uint64_t h10;
    uint64_t v0;
    uint64_t v1;
    uint64_t t0;
    int32_t r1;
    uint64_t t2;
    uint64_t t3;
    uint32_t t4;
    FUN_1400244d0(DAT_1459d66d8, 0);
    t0 = DAT_1459d66c8;
    DAT_1459d66d0 = a0;
    DAT_1459d66d4 = 0.0f;
    if ((t0 != (uint64_t)0)) {
        h10 = t0;
        _InterlockedIncrement((long*)((uint8_t*)(uint8_t*)t0 + 0x8));
        FUN_1403986c0((DAT_145aa4288 + (uint64_t)0xa0), (uint8_t*)&h10, 0, 0);
        if ((h10 != (uint64_t)0)) {
            r1 = _InterlockedDecrement((long*)((uint8_t*)(uint8_t*)t0 + 0x8));
            if ((r1 == 0)) {
                ((void (*)(uint64_t))*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)h10) + 0x8))(h10);
            }
        }
        v0 = t0;
    } else {
        v0 = (uint64_t)0;
    }
    t2 = DAT_1459d66c0;
    if ((t2 != (uint64_t)0)) {
        DAT_1459d66c8 = t2;
        *(uint32_t*)((uint8_t*)(uint8_t*)t2 + 0x24) = (*(uint32_t*)((uint8_t*)(uint8_t*)t2 + 0x24) & 0xfffffffdu);
        t3 = DAT_1459d66c8;
        *(uint32_t*)((uint8_t*)(uint8_t*)t3 + 0x24) = (*(uint32_t*)((uint8_t*)(uint8_t*)t3 + 0x24) | 4);
        v1 = t3;
    } else {
        DAT_1459d66c8 = (uint64_t)0;
        v1 = (uint64_t)0;
    }
    t4 = *(uint32_t*)DAT_1459d66dc;
    DAT_1459d66c0 = (uint64_t)0;
    if (((t4 + 0xffffffffu) == 0)) {
        *(uint32_t*)DAT_1459d66d8 = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)DAT_1459d66dc, 0, (int32_t)t4);
        return;
    } else {
        _InterlockedDecrement((long*)DAT_1459d66dc);
        return;
    }
}
}   // namespace f4m_1403971f0

// @f4 0x1403972e0
namespace f4m_1403972e0 {
class NiObject_FUN_141b94ee0
{
public:
    NiObject_FUN_141b94ee0() throw();
    virtual ~NiObject_FUN_141b94ee0() throw();

    volatile long refCount;
    uint32_t pad0c;
};

class ImageSpaceModifierTarget
{
public:
    virtual void Dummy0();
    volatile long refCount;
};

template <class T>
class NiPointer_1403972e0
{
public:
    NiPointer_1403972e0(T* p) throw() : object(p) { if (object) _InterlockedIncrement(&object->refCount); }
    ~NiPointer_1403972e0() throw();
    T* object;
};

class ImageSpaceModifierInstance : public NiObject_FUN_141b94ee0
{
public:
    ImageSpaceModifierInstance(float s, ImageSpaceModifierTarget* t, float v) throw()
        : strength(s), target(t), field20(0), field24(0), value(v)
    {
    }
    virtual ~ImageSpaceModifierInstance() throw();

    float strength;     // 0x10
    float pad14;
    NiPointer_1403972e0<ImageSpaceModifierTarget> target;   // 0x18
    uint32_t field20;   // 0x20
    uint32_t field24;   // 0x24
    float value;        // 0x28
};

class ImageSpaceModifierInstanceTemp : public ImageSpaceModifierInstance
{
public:
    ImageSpaceModifierInstanceTemp(float s, ImageSpaceModifierTarget* t, float v) throw();
    virtual ~ImageSpaceModifierInstanceTemp() throw();
};

ImageSpaceModifierInstanceTemp::ImageSpaceModifierInstanceTemp(float s, ImageSpaceModifierTarget* t, float v) throw()
    : ImageSpaceModifierInstance(s, t, v)
{
}
}   // namespace f4m_1403972e0

// @f4 0x140397380
namespace f4m_140397380 {
// Prints what this image space modifier instance is: "  Temp".
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
int FormatTextBuffer(char* buffer, uint64_t size, const char* format, ...);   // name from the shared symbol map

// src: RTTI (ImageSpaceModifierInstanceTemp)
class ImageSpaceModifierInstanceTemp
{
public:
    void FUN_140397380(char* buffer);
};

void ImageSpaceModifierInstanceTemp::FUN_140397380(char* buffer)
{
    FormatTextBuffer(buffer, 0x800, "  Temp");
}
}   // namespace f4m_140397380

// @f4 0x1403973a0
namespace f4m_1403973a0 {
// addr: 0x1403973a0
// src: PC_PDB_2019 0x1403973a0
// src: public symbol name, PC_PDB_2019 0x1403973a0

extern char DAT_142c84808[];
extern char DAT_142c84c58[];

extern void FUN_141b94ee0(void* apObject);
extern void FUN_1427dafc0(const void* apBound, float* apParams);

struct NiBound_1403973a0
{
    float center[3];
    float radius;
};

struct NiAVObject_1403973a0
{
    void* vftable;
    volatile long refCount;
    char pad00[0xa4];
    NiBound_1403973a0 worldBound;
};

struct NiPoint2_1403973a0
{
    float x;
    float y;
};

struct ImageSpaceModData_1403973a0
{
    char pad00[0x34];
    float strength;
    float focusDistance;
    float focusRange;
    float vignetteRadius;
    float vignetteStrength;
    float mode;
    char pad4c[4];
};

struct ImageSpaceModifierInstanceDOF_1403973a0
{
    void* vftable;
    volatile long refCount;
    char pad0c[4];
    float strength;
    NiAVObject_1403973a0* target;
    unsigned __int64 unused;
    float duration;
    char pad2c[4];
    ImageSpaceModData_1403973a0 data;
};

ImageSpaceModifierInstanceDOF_1403973a0* FUN_1403973a0(ImageSpaceModifierInstanceDOF_1403973a0* apThis, float afStrength, int aMode,
    float afDistance, float afRange, float afVignetteRadius, float afVignetteStrength,
    NiAVObject_1403973a0* apTarget, float afDuration)
{
    FUN_141b94ee0(apThis);
    apThis->vftable = DAT_142c84808;
    apThis->strength = afStrength;
    apThis->target = apTarget;
    if (apTarget)
        _InterlockedIncrement(&apTarget->refCount);
    memset(&apThis->unused, 0, sizeof(apThis->unused));
    apThis->duration = afDuration;
    apThis->vftable = DAT_142c84c58;
    memset(&apThis->data, 0, sizeof(apThis->data));

    NiPoint2_1403973a0 kparams;
    if (apTarget)
        FUN_1427dafc0(&apTarget->worldBound, &kparams.x);
    else {
        NiPoint2_1403973a0 params;
        params.x = afDistance;
        params.y = afRange;
        kparams = params;
    }

    apThis->data.strength = afStrength;
    apThis->data.mode = static_cast<float>(aMode);
    apThis->data.focusDistance = kparams.x;
    apThis->data.focusRange = kparams.y;
    apThis->data.vignetteRadius = afVignetteRadius;
    apThis->data.vignetteStrength = afVignetteStrength;
    return apThis;
}
}   // namespace f4m_1403973a0

// @f4 0x140397540
namespace f4m_140397540 {
int FormatTextBuffer(char* buffer, unsigned __int64 size, const char* format, ...);

// src: RTTI (ImageSpaceModifierInstanceDOF vtable slot 42)
class ImageSpaceModifierInstanceDOF
{
public:
    void* vtable;
    uint64_t unk08;
    float strength;
    uint8_t unk14[0x54];
    float distance;
    float range;
    float vignetteRadius;
    float vignetteStrength;

    void FUN_140397540(char* buffer);
};

void ImageSpaceModifierInstanceDOF::FUN_140397540(char* buffer)
{
    FormatTextBuffer(buffer, 0x800, "  DOF  Distance: %f  Range: %f  Str: %f  Vignette Radius: %f  Vignette Strength %f, ",
        distance, range, strength, vignetteRadius, vignetteStrength);
}
}   // namespace f4m_140397540

// @f4 0x1403975b0
namespace f4m_1403975b0 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern unsigned DAT_1438cce00;
extern __declspec(thread) unsigned DAT_146a8c9c0;
void FUN_141b0f450(MemoryManager *, unsigned *);
void *FUN_141b0efd0(MemoryManager *, size_t, size_t, bool);

struct HeapAllocated {
  static void *operator new(size_t size) throw() {
    if (DAT_1438cce00 != 2)
      FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
  }
};
struct NiObject;
void FUN_141b94ee0(NiObject *) throw();
struct __declspec(novtable) NiObject : HeapAllocated {
  NiObject() throw() { FUN_141b94ee0(this); }
  virtual ~NiObject();
  virtual void DeleteThis() throw();
  long refCount;
  void release() throw() {
    if (!_InterlockedDecrement(&refCount))
      DeleteThis();
  }
};
struct Point2 {
  float x, y;
  void set(Point2 p) {
    y = p.y;
    x = p.x;
  }
  Point2() {}
  Point2(float a, float b) : x(a), y(b) {}
};
struct DepthParameters {
  float shaderValues[13];
  float strength;
  Point2 focus;
  float nearRange, farRange, mode;
  float blend;
};
struct ObjectRef {
  void *value;
  ObjectRef() : value(0) {}
};
struct __declspec(novtable) ModifierBase : NiObject {
  float strength;
  ObjectRef target;
  unsigned __int64 timing;
  ModifierBase(float power) throw() : strength(power), target(), timing(0) {}
};
struct __declspec(novtable) TimedModifier : ModifierBase {
  float duration;
  TimedModifier(float power, float seconds) throw()
      : ModifierBase(power), duration(seconds) {}
};
class ImageSpaceModifierInstanceDOF : public TimedModifier {
public:
  virtual ~ImageSpaceModifierInstanceDOF();
  virtual void DeleteThis() throw();
  DepthParameters params;
  ImageSpaceModifierInstanceDOF(float power, float seconds) throw()
      : TimedModifier(power, seconds) {
    memset(&params, 0, sizeof(params));
  }
};
struct ModifierList : HeapAllocated {
  ImageSpaceModifierInstanceDOF *item;
  ModifierList *next;
  ModifierList *last() {
    ModifierList *p = this;
    while (p->next)
      p = p->next;
    return p;
  }
  ModifierList(ImageSpaceModifierInstanceDOF *value) throw() : item(value) {
    _InterlockedIncrement(&value->refCount);
    item = value;
    next = 0;
  }
};
struct AllocationContext {
  unsigned previous;
  AllocationContext(unsigned category) : previous(DAT_146a8c9c0) {
    DAT_146a8c9c0 = category;
  }
  void restore() const { DAT_146a8c9c0 = previous; }
};
struct ModifierRegistry {
  char state[0xa0];
  ModifierList modifiers;
};
extern ModifierRegistry *DAT_145aa4288;

// src: RTTI ImageSpaceModifierInstanceDOF and its active modifier list.
ImageSpaceModifierInstanceDOF *FUN_1403975b0(float distance, float range,
                                             float nearRange, float farRange,
                                             int mode, float strength,
                                             float duration) {
  AllocationContext scope(31);
  ImageSpaceModifierInstanceDOF *result =
      new ImageSpaceModifierInstanceDOF(strength, duration);
  if (result) {
    result->params.mode = float(mode);
    result->params.strength = strength;
    result->params.focus.set(Point2(distance, range));
    result->params.nearRange = nearRange;
    result->params.farRange = farRange;
    _InterlockedIncrement(&result->refCount);
    ModifierList *tail = &DAT_145aa4288->modifiers;
    tail = tail->last();
    if (tail->item)
      tail->next = new ModifierList(result);
    else {
      _InterlockedIncrement(&result->refCount);
      tail->item = result;
    }
    result->release();
  }
  scope.restore();
  return result;
}
}   // namespace f4m_1403975b0

// @f4 0x1403977f0
namespace f4m_1403977f0 {
class MemoryManager;
extern void FUN_141b0f450(char*, unsigned*) throw();
extern void* FUN_141b0efd0(MemoryManager*, size_t, unsigned, bool) throw();
extern unsigned DAT_1438cce00;
extern char DAT_1438cc980[];
extern __declspec(thread) unsigned DAT_146a8c9c0;
class MemoryContext {
    unsigned previous;
public:
    explicit MemoryContext(unsigned id) throw() : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = id; }
    ~MemoryContext() throw() { DAT_146a8c9c0 = previous; }
};
static inline void* Allocate(size_t size) throw() {
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    return FUN_141b0efd0(reinterpret_cast<MemoryManager*>(DAT_1438cc980), size, 0, false);
}
class NiPoint2 {
public:
    float x, y;
};

class NiObject {
protected:
    NiObject() throw();
public:
    virtual ~NiObject();
    virtual void DeleteThis();
    long m_uiRefCount;
    void IncRefCount() throw() { _InterlockedIncrement(&m_uiRefCount); }
    void Destroy() throw() { DeleteThis(); }
    void DecRefCount() throw() { unsigned count = _InterlockedDecrement(&m_uiRefCount); if (!count) Destroy(); }
};
class NiAVObject : public NiObject {};
template<class T> class NiPointer {
public:
    T* ptr;
    NiPointer(T* v = 0) throw() : ptr(v) { if (v) v->IncRefCount(); }
    NiPointer(const NiPointer& other) throw() : ptr(other.ptr) {
        T* object = other.ptr;
        if (object)
            object->IncRefCount();
        ptr = object;
    }
    ~NiPointer() throw() { if (ptr) ptr->DecRefCount(); }
    void operator=(const NiPointer& other) throw() {
        if (ptr != other.ptr) {
            T* old = ptr;
            T* incoming = other.ptr;
            if (old) old->DecRefCount();
            if (incoming) incoming->IncRefCount();
            ptr = incoming;
        }
    }
};
class ImageSpaceModifierInstance : public NiObject {
public:
    float fStrength;
    NiPointer<NiAVObject> spTarget;
    float fAge;
    unsigned uiFlags;
protected:
    ImageSpaceModifierInstance(float strength, NiAVObject* target)
        : fStrength(strength), spTarget(target), fAge(0), uiFlags(0) {}
    virtual ~ImageSpaceModifierInstance();
};
class ImageSpaceModifierInstanceTemp : public ImageSpaceModifierInstance {
public:
    float fDuration;
protected:
    ImageSpaceModifierInstanceTemp(float strength, NiAVObject* target, float duration)
        : ImageSpaceModifierInstance(strength, target), fDuration(duration) {}
};
struct ImageSpaceModData {
    float parameters[20];
};
class ImageSpaceModifierInstanceDOF : public ImageSpaceModifierInstanceTemp {
public:
    enum DepthOfFieldMode {};
    ImageSpaceModData kData;
    static void* operator new(size_t n) throw() { return Allocate(n); }
    static void operator delete(void*);
    ImageSpaceModifierInstanceDOF(float afStrength, DepthOfFieldMode aMode, float afDistance, float afRange,
        float afVignetteRadius, float afVignetteStrength, NiAVObject* apTarget, float afDuration) throw();
    virtual ~ImageSpaceModifierInstanceDOF();
    static ImageSpaceModifierInstanceDOF* Trigger(NiAVObject* apTarget, DepthOfFieldMode aMode, float afStrength,
        float afDuration);
};
typedef NiPointer<ImageSpaceModifierInstance> InstancePtr;
typedef BSSimpleList<InstancePtr> InstanceList;
struct InstanceNode : InstanceList {
    static void* operator new(size_t n) throw() { return Allocate(n); }
    static void operator delete(void*);
    InstanceNode(const InstanceList& node) throw() : InstanceList(node) {}
};
class TES {
public:
    char worldData[0xa0];
    InstanceList modifiers;
};
extern TES* DAT_145aa4288;

// src: PC_PDB_2019 0x1403977f0
ImageSpaceModifierInstanceDOF* ImageSpaceModifierInstanceDOF::Trigger(NiAVObject* apTarget, DepthOfFieldMode aMode,
        float afStrength, float afDuration) {
    MemoryContext scope(31);
    ImageSpaceModifierInstanceDOF* instance = new ImageSpaceModifierInstanceDOF(afStrength, aMode, 0.0f, 0.0f, 0.0f,
        0.0f, apTarget, afDuration);
    if (instance) {
        InstanceList entry = {instance, 0};
        InstanceList* tail = &DAT_145aa4288->modifiers;
        while (tail->m_pkNext) tail = tail->m_pkNext;
        if (tail->m_item.ptr)
            tail->m_pkNext = new InstanceNode(entry);
        else
            tail->m_item = entry.m_item;
    }
    return instance;
}
}   // namespace f4m_1403977f0

// @f4 0x140397b00
namespace f4m_140397b00 {
extern "C" const char DAT_142c84fb0[];
int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);

struct TransformInfo {
    uint8_t unk00[0x10];
    float x10;              // +0x10
    uint8_t unk14[0x4c - 0x14];
    float x4c;              // +0x4c
    float x50;              // +0x50
    float x54;              // +0x54
    float x58;              // +0x58
};

int FUN_140397b00(TransformInfo* info, char* buffer)
{
    return FormatTextBuffer(buffer, 0x800, DAT_142c84fb0, info->x4c, info->x50, info->x54, info->x58, info->x10);
}
}   // namespace f4m_140397b00

// @f4 0x140397d70
namespace f4m_140397d70 {
class MemoryManager;
extern void FUN_141b0f450(char*, unsigned*) throw();
extern void* FUN_141b0efd0(MemoryManager*, size_t, unsigned, bool) throw();
extern unsigned DAT_1438cce00;
extern char DAT_1438cc980[];
extern __declspec(thread) unsigned DAT_146a8c9c0;
class MemoryContext {
    unsigned previous;
public:
    explicit MemoryContext(unsigned id) throw() : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = id; }
    ~MemoryContext() throw() { DAT_146a8c9c0 = previous; }
};
static inline void* Allocate(size_t size) throw() {
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    return FUN_141b0efd0(reinterpret_cast<MemoryManager*>(DAT_1438cc980), size, 0, false);
}
class NiPoint2 {
public:
    float x, y;
};

class NiObject {
protected:
    NiObject() throw();
public:
    virtual ~NiObject();
    virtual void DeleteThis();
    long m_uiRefCount;
    void IncRefCount() throw() { _InterlockedIncrement(&m_uiRefCount); }
    void Destroy() throw() { DeleteThis(); }
    void DecRefCount() throw() { unsigned count = _InterlockedDecrement(&m_uiRefCount); if (!count) Destroy(); }
};
class NiAVObject : public NiObject {};
template<class T> class NiPointer {
public:
    T* ptr;
    NiPointer(T* v = 0) throw() : ptr(v) { if (v) v->IncRefCount(); }
    NiPointer(const NiPointer& other) throw() : ptr(other.ptr) {
        T* object = other.ptr;
        if (object)
            object->IncRefCount();
        ptr = object;
    }
    ~NiPointer() throw() { if (ptr) ptr->DecRefCount(); }
    void operator=(const NiPointer& other) throw() {
        if (ptr != other.ptr) {
            T* old = ptr;
            T* incoming = other.ptr;
            if (old) old->DecRefCount();
            if (incoming) incoming->IncRefCount();
            ptr = incoming;
        }
    }
};
class ImageSpaceModifierInstance : public NiObject {
public:
    float fStrength;
    NiPointer<NiAVObject> spTarget;
    float fAge;
    unsigned uiFlags;
protected:
    ImageSpaceModifierInstance(float strength, NiAVObject* target)
        : fStrength(strength), spTarget(target), fAge(0), uiFlags(0) {}
    virtual ~ImageSpaceModifierInstance();
};
class ImageSpaceModifierInstanceTemp : public ImageSpaceModifierInstance {
public:
    float fDuration;
protected:
    ImageSpaceModifierInstanceTemp(float strength, NiAVObject* target, float duration)
        : ImageSpaceModifierInstance(strength, target), fDuration(duration) {}
};
struct ImageSpaceModData {
    float precedingParameters[6];
    float strength, rampup, start, rampdown, downStart;
    NiPoint2 center;
    float remainingParameters[7];
    ImageSpaceModData() { memset(this, 0, sizeof(*this)); }
};
class ImageSpaceModifierInstanceRB : public ImageSpaceModifierInstanceTemp {
public:
    ImageSpaceModData kData;
    static void* operator new(size_t n) throw() { return Allocate(n); }
    static void operator delete(void*);
    __forceinline ImageSpaceModifierInstanceRB(float afStrength, float afRampup, float afStart, float afRampdown,
        float afDownStart, const NiPoint2& aCenter, float afDuration) throw()
        : ImageSpaceModifierInstanceTemp(afStrength, 0, afDuration) {
        kData.strength = afStrength;
        kData.start = afStart;
        kData.rampup = afRampup;
        kData.rampdown = afRampdown;
        kData.downStart = afDownStart;
        kData.center.x = aCenter.x;
        kData.center.y = aCenter.y;
    }
    virtual ~ImageSpaceModifierInstanceRB();
    static ImageSpaceModifierInstanceRB* Trigger(float, float, float, float, float, const NiPoint2&, float);
};
typedef NiPointer<ImageSpaceModifierInstance> InstancePtr;
typedef BSSimpleList<InstancePtr> InstanceList;
struct InstanceNode : InstanceList {
    static void* operator new(size_t n) throw() { return Allocate(n); }
    static void operator delete(void*);
    InstanceNode(const InstanceList& node) throw() : InstanceList(node) {}
};
class TES {
public:
    char worldData[0xa0];
    InstanceList modifiers;
};
extern TES* DAT_145aa4288;

// src: PC_PDB_2019 0x140397d70
ImageSpaceModifierInstanceRB* ImageSpaceModifierInstanceRB::Trigger(float afStrength, float afRampup,
        float afStart, float afRampdown, float afDownStart, const NiPoint2& aCenter, float afDuration) {
    MemoryContext scope(31);
    ImageSpaceModifierInstanceRB* instance = new ImageSpaceModifierInstanceRB(afStrength, afRampup, afStart,
        afRampdown, afDownStart, aCenter, afDuration);
    if (instance) {
        InstanceList entry = {instance, 0};
        InstanceList* tail = &DAT_145aa4288->modifiers;
        while (tail->m_pkNext) tail = tail->m_pkNext;
        if (tail->m_item.ptr)
            tail->m_pkNext = new InstanceNode(entry);
        else
            tail->m_item = entry.m_item;
    }
    return instance;
}
}   // namespace f4m_140397d70

// @f4 0x140397f80
namespace f4m_140397f80 {
extern void* DAT_1438ccfd8;

void FUN_140006840(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_140397f80(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006840(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140397f80
