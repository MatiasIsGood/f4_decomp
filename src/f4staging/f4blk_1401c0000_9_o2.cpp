// src/f4staging/f4blk_1401c0000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include <intrin.h>

// @f4 0x1401c9050
namespace f4m_1401c9050 {
class NiCamera;
class NiCollisionObject;
class NiExtraDataContainer;
class NiNode;
class NiTimeController;
class TESObjectREFR;

template <class T>
class NiPointer
{
public:
    T* ptr;
};

template <class T, class Owner>
class NiTFlags
{
public:
    T flags;
};

struct __declspec(align(16)) NiMatrix3
{
    float entry[3][4];
};

class NiTransform
{
public:
    void MakeIdentity();
    NiTransform operator*(const NiTransform& rhs) const;

    NiMatrix3 rotate;
    NiPoint3 translate;
    float scale;
};

struct NiBound
{
    NiPoint3 center;
    float radius;
};

class NiUpdateData
{
public:
    bool RecomputeWorldTransform() const { return ((Flags >> 1) & 1) != 0; }

    float fTime;
    NiCamera* pCamera;
    unsigned int Flags;
    unsigned int RenderObjects;
    unsigned int FadeNodeDepth;
};

class NiObject
{
public:
    virtual ~NiObject();

private:
    unsigned int refCount;
};

class NiObjectNET : public NiObject
{
private:
    const char* name;
    NiPointer<NiTimeController> controllers;
    NiExtraDataContainer* extra;
};

class NiAVObject : public NiObjectNET
{
public:
    bool GetSelectiveUpdateTransforms() const
    {
        return ((flags.flags >> 2) & 1) != 0;
    }
    void SetLocalTransform(const NiTransform& transform);

    NiNode* parent;
    NiTransform local;
    NiTransform world;
    NiBound worldBound;
    NiTransform previousWorld;
    NiPointer<NiCollisionObject> collisionObject;
    NiTFlags<unsigned __int64, NiAVObject> flags;
};

class NiTimeController : public NiObject
{
public:
    virtual void Update(NiUpdateData& UpdateData) = 0;

protected:
    NiTFlags<unsigned short, NiTimeController> flags;
    float frequency;
    float phase;
    float loKeyTime;
    float hiKeyTime;
    float startTime;
    float lastTime;
    float weightedLastTime;
    float scaledTime;
    NiObjectNET* target;
    NiPointer<NiTimeController> next;
};

class BSAttachRefController : public NiTimeController
{
public:
    virtual void Update(NiUpdateData& UpdateData);

protected:
    void ComputeWorldTransform(NiAVObject* node, NiTransform& transform);

private:
    NiTFlags<unsigned short, BSAttachRefController> m_uFlags;
    NiTransform Offset;
    NiPointer<TESObjectREFR> spParentRef;
    NiPointer<NiAVObject> spParentNode;
};

// src: PC_PDB_2019 0x1401c9050
void BSAttachRefController::Update(NiUpdateData& UpdateData)
{
    NiAVObject* object = static_cast<NiAVObject*>(target);
    if (object && spParentNode.ptr && object->GetSelectiveUpdateTransforms())
    {
        NiTransform transform;
        const NiTransform* parentWorld;
        if (UpdateData.RecomputeWorldTransform())
        {
            transform.scale = 1.0f;
            transform.MakeIdentity();
            ComputeWorldTransform(spParentNode.ptr, transform);
            parentWorld = &transform;
        }
        else
        {
            parentWorld = &spParentNode.ptr->world;
        }
        object->SetLocalTransform(*parentWorld * Offset);
    }
}
}   // namespace f4m_1401c9050

// @f4 0x1401c9100
namespace f4m_1401c9100 {
struct RefCounted_1401c9100 {
    uint8_t unk00[8];
    volatile long refCount;
};

struct RefCounted2_1401c9100 {
    uint8_t unk00[0x28];
    volatile long refCount;
};

struct Cls_1401c9100 {
    uint8_t unk00[0x90];
    RefCounted2_1401c9100* unk90;
    RefCounted_1401c9100* unk98;
};

extern "C" void FUN_1401c9100(Cls_1401c9100* self, RefCounted2_1401c9100* a, RefCounted_1401c9100* b)
{
    RefCounted_1401c9100* rcx = self->unk98;
    if (rcx != b) {
        if (b != nullptr) {
            _InterlockedIncrement(&b->refCount);
        }
        self->unk98 = b;
        if (rcx != nullptr) {
            long count28 = _InterlockedDecrement(&rcx->refCount);
            if (count28 == 0) {
                void** vtbl = *reinterpret_cast<void***>(rcx);
                reinterpret_cast<void(*)(void*)>(vtbl[1])(rcx);
            }
        }
    }
    RefCounted2_1401c9100* rcx2 = self->unk90;
    if (rcx2 != a) {
        if (a != nullptr) {
            _InterlockedIncrement(&a->refCount);
        }
        self->unk90 = a;
        if (rcx2 != nullptr) {
            RefCounted_1401c9100* rc = reinterpret_cast<RefCounted_1401c9100*>(reinterpret_cast<uint8_t*>(rcx2) + 0x20);
            long old = _InterlockedDecrement(&rc->refCount);
            long val = old;
            if ((val & 0x3ff) == 0) {
                void** vtbl = *reinterpret_cast<void***>(rc);
                reinterpret_cast<void(*)(void*)>(vtbl[1])(rc);
            }
        }
    }
}
}   // namespace f4m_1401c9100

// @f4 0x1401c91a0
namespace f4m_1401c91a0 {
// addr: 0x1401c91a0
// src: reasoned name

struct G1401c91a0 { int a; float b,c,d; };
struct S1401c91a0 { G1401c91a0 g[3]; int m,n,o,p; };

struct D1401c91a0 {
    char pad[0x50];
    G1401c91a0 g[3];
    int m,n,o,p;
    void FUN_1401c91a0(const S1401c91a0* src);
};

static inline void SetG1401c91a0(G1401c91a0* dst, int a, float b, float c, float dd) { dst->a=a; dst->b=b; dst->c=c; dst->d=dd; }

void D1401c91a0::FUN_1401c91a0(const S1401c91a0* src)
{
    for(int i=0;i<3;++i){ const G1401c91a0& s=src->g[i]; G1401c91a0& d=g[i]; SetG1401c91a0(&d,s.a,s.b,s.c,s.d); }

    m = src->m; n = src->n; o = src->o; p = src->p;
}
}   // namespace f4m_1401c91a0

// @f4 0x1401c9240
namespace f4m_1401c9240 {
struct Node;

struct Child
{
    virtual void unknown000();
    virtual void unknown008();
    virtual Node* unknown010();
};

struct Object
{
    uint8_t unknown000[0x38];
    Child* unknown038;
};

struct Node
{
    uint8_t unknown000[0x08];
    Node* unknown008;
};

extern Node DAT_145c08f38;

bool FUN_1401c9240(Object* object)
{
    Child* child = object->unknown038;
    if (child == nullptr)
        return false;
    Node* node = child->unknown010();
    if (node == nullptr)
        return false;
    do
    {
        if (node == &DAT_145c08f38)
            return true;
        node = node->unknown008;
    } while (node != nullptr);
    return false;
}
}   // namespace f4m_1401c9240

// @f4 0x1401c9290
namespace f4m_1401c9290 {
struct NiPoint4 {
  float x, y, z, w;
  void Set(float a, float b, float c, float d) {
    x = a;
    y = b;
    z = c;
    w = d;
  }
  NiPoint4 &operator=(const NiPoint4 &rhs) {
    Set(rhs.x, rhs.y, rhs.z, rhs.w);
    return *this;
  }
};
struct __declspec(align(16)) NiMatrix3 {
  NiPoint4 entry[3];
};
struct NiTransform {
  NiMatrix3 rotate;
  NiPoint3 translate;
  float scale;
  NiTransform FUN_1401a0d00(const NiTransform &arxform) const;
};

extern const NiTransform DAT_145c08db0;

struct NiNode;
struct BSFadeNode;
struct NiAVObject {
  virtual ~NiAVObject();
  virtual void DeleteThis();
  virtual const void *GetRTTI() const;
  virtual NiNode *IsNode();
  virtual const NiNode *IsNode() const;
  virtual void *IsSwitchNode();
  virtual BSFadeNode *IsFadeNode();
  char objectData[0x20];
  NiNode *parent;
  NiTransform local;
  char rest[0x108 - 0x70];
  unsigned long long flags;
  bool GetFlag(unsigned int uiBit) const { return ((flags >> uiBit) & 1) != 0; }
};

class TESObjectREFR;
class BSAttachRefController {
public:
  void *vtable;
  char timeController[0x40];
  unsigned short m_uFlags;
  NiTransform Offset;
  TESObjectREFR *spParentRef;
  NiAVObject *spParentNode;

protected:
  void ComputeWorldTransform(NiAVObject *apNode, NiTransform &arTransform);
};

// src: PC_PDB_2019 0x1401c9290
void BSAttachRefController::ComputeWorldTransform(NiAVObject *apNode,
                                                  NiTransform &arTransform) {
  if (apNode) {
    if (!apNode->GetFlag(14) || !apNode->IsFadeNode())
      ComputeWorldTransform((NiAVObject *)apNode->parent, arTransform);
    if (!apNode->GetFlag(45))
      arTransform = arTransform.FUN_1401a0d00(apNode->local);
  } else {
    arTransform = DAT_145c08db0;
  }
}
}   // namespace f4m_1401c9290

// @f4 0x1401c94a0
namespace f4m_1401c94a0 {
extern void* DAT_1438ccfd0;

void FUN_140006a20(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1401c94a0(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006a20(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1401c94a0

// @f4 0x1401c9520
namespace f4m_1401c9520 {
extern void* DAT_1438ccfd8;

void FUN_140006840(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1401c9520(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006840(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1401c9520

// @f4 0x1401c95b0
namespace f4m_1401c95b0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1401c95b0(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1401c95b0

// @f4 0x1401c9600
namespace f4m_1401c9600 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1401c9600(ManagedObject* const& object)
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
}   // namespace f4m_1401c9600

// @f4 0x1401c9680
namespace f4m_1401c9680 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_1401c9680(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1401c9680

// @f4 0x1401c96a0
namespace f4m_1401c96a0 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FUN_1401c96a0(void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_1401c96a0

// @f4 0x1401c96e0
namespace f4m_1401c96e0 {
// A reference-counted engine object: vtable pointer at offset 0, count at offset 8.
struct RefCounted {
    virtual void deconstruct() = 0;   // vtable slot 0
    virtual void release() = 0;       // vtable slot 1
    long refCount;                    // offset 8
};

struct Owner {
    char before[0x90];
    RefCounted* weakRef;              // offset 0x90
    RefCounted* strongRef;            // offset 0x98
};

extern "C" void FUN_141ba6950(Owner* self);

// Small wrappers around the interlocked primitives, as used by the engine's
// refcount helpers.
inline long decRefCount(volatile long* count) {
    long result = _InterlockedDecrement(count);
    return result;
}

inline long addRefCount(volatile long* count, long amount) {
    long previous = amount;
    return _InterlockedExchangeAdd(count, previous);
}

void FUN_1401c96e0(Owner* self) {
    long adjustment = -1;
    RefCounted* strong = self->strongRef;
    if (strong) {
        if (decRefCount(&strong->refCount) == 0)
            strong->release();
    }
    RefCounted* weak = self->weakRef;
    if (weak) {
        RefCounted* object = (RefCounted*)((char*)weak + 0x20);
        if (((addRefCount(&object->refCount, adjustment) - 1) & 0x3ff) == 0)
            object->release();
    }
    FUN_141ba6950(self);
}
}   // namespace f4m_1401c96e0

// @f4 0x1401c9750
namespace f4m_1401c9750 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x90];
    Object3* m90; // +0x90
    Object2* m98; // +0x98
};

struct Object2
{
    virtual void vf0();
    virtual void* vf1(int);
    int m8; // +0x8
};

struct Object3
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct Object4
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};


extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);
void* FUN_141ba6950(void*);

void* FUN_1401c9750(Object* apArg1, int apArg2)
{
    if (apArg1->m98 != 0)
    {
        Object2* value = apArg1->m98;
        long count0 = _InterlockedDecrement((long*)&apArg1->m98->m8);
        if (count0 == 0)
        {
            value->vf1(apArg2);
        }
    }
    int value6 = -1;
    if (apArg1->m90 != 0)
    {
        Object4* sub = (Object4*)&apArg1->m90->m20;
        long result2 = _InterlockedDecrement((long*)&sub->m8);
        if (((result2) & 0x3ff) == 0)
        {
            sub->vf1();
        }
        value6 = result2;
    }
    FUN_141ba6950(apArg1);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1401c9750

// @f4 0x1401c9810
namespace f4m_1401c9810 {
class NiRTTI;
extern const NiRTTI DAT_1458d4be0;

class BSAttachRefController {
public:
    virtual const NiRTTI* FUN_1401c9810() const;
};

const NiRTTI* BSAttachRefController::FUN_1401c9810() const
{
    return &DAT_1458d4be0;
}
}   // namespace f4m_1401c9810

// @f4 0x1401c9820
namespace f4m_1401c9820 {
// An object with packed flags at +0x108.  src: reasoned name
struct Flags {
    char unknown000[0x108];
    uint64_t bits;

    uint32_t FUN_1401c9820() const;
};

// The 1-bit field at bit 2.
uint32_t Flags::FUN_1401c9820() const
{
    return (bits >> 2) & 1;
}
}   // namespace f4m_1401c9820

// @f4 0x1401c9830
namespace f4m_1401c9830 {
struct Flags
{
	char pad00[0x108];
	unsigned __int64 uiFlags;
};

unsigned int FUN_1401c9830(const Flags* apThis)
{
	return static_cast<unsigned int>((apThis->uiFlags >> 45) & 0x1);
}
}   // namespace f4m_1401c9830

// @f4 0x1401c9840
namespace f4m_1401c9840 {
// An object with 16-bit flags at +0x10.  src: reasoned name
struct Flags {
    char unknown000[0x10];
    uint16_t bits;

    void FUN_1401c9840(bool on);
};

// Turns flag 0x40 on or off.
void Flags::FUN_1401c9840(bool on)
{
    if (on)
        bits |= 0x40;
    else
        bits &= ~0x40;
}
}   // namespace f4m_1401c9840

// @f4 0x1401c9c60
namespace f4m_1401c9c60 {
// A polymorphic element whose fourth virtual returns the object holding its
// children.  src: reasoned name
struct ChildHolder {
    char pad00[0x128];
    void** children;   // +0x128
    char pad30[2];
    uint16_t count;    // +0x132
};

// A polymorphic element; slot 4 (offset 0x20) returns its child holder.
// src: reasoned name
struct Element {
    virtual void Unused00();
    virtual void Unused01();
    virtual void Unused02();
    virtual void Unused03();
    virtual ChildHolder* GetChildren();
};

// The owner keeps an array of elements at +0x50 with a word count at +0x58.
// src: reasoned name
struct ElementOwner {
    char pad00[0x50];
    Element** elements;  // +0x50
    uint16_t count;      // +0x58
};

// The reserved "no slot" index compared against the found index.
// src: reasoned name
extern "C" uint16_t DAT_142e1cc04;

// Removes the element from the owner's array and walks its children the same
// way.  src: reasoned name
extern "C" void FUN_1401c9c60(ElementOwner* self, Element* element)
{
    if (element == NULL)
        return;

    uint16_t count = self->count;
    for (uint16_t i = 0; i < count; ++i)
    {
        if (self->elements[i] == element)
        {
            if (i != DAT_142e1cc04)
                self->elements[i] = NULL;
            break;
        }
    }

    ChildHolder* holder = element->GetChildren();
    if (holder != NULL)
    {
        for (uint32_t j = 0; j < holder->count; ++j)
            FUN_1401c9c60(self, static_cast<Element*>(holder->children[j]));
    }
}
}   // namespace f4m_1401c9c60

// @f4 0x1401c9d20
namespace f4m_1401c9d20 {
struct NiRTTI;
struct NiNode;
struct NiAVObject;
struct NiTimeController;
struct NiExtraDataContainer;
struct NiCollisionObject;

struct NiObject
{
    virtual ~NiObject();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
    uint32_t referenceCount;
};

struct NiTransform
{
    float rotation[3][4];
    float translation[3];
    float scale;
};

struct NiBound
{
    float center[3];
    float radius;
};

struct NiAVObject : NiObject
{
    const void* name;
    NiTimeController* controllers;
    NiExtraDataContainer* extraData;
    NiNode* parent;
    NiTransform local;
    NiTransform world;
    NiBound worldBound;
    NiTransform previousWorld;
    NiCollisionObject* collisionObject;
    uint64_t flags;
    uintptr_t userData;
    float fadeAmount;
    int8_t multType;
    int8_t meshLodFadeLevel;
    int8_t currentMeshLod;
    int8_t previousMeshLod;
};

struct ChildArray
{
    const void* vtable;
    NiAVObject** entries;
    uint16_t capacity;
    uint16_t length;
};

struct NiNode : NiAVObject
{
    ChildArray children;
};


struct AnimationTargets;
extern uint16_t DAT_142e1cc04;

uint16_t FUN_141c1ab80(AnimationTargets* targets, NiAVObject* object);
void FUN_141c1ab50(AnimationTargets* targets, uint16_t index, NiAVObject* replacement);

void FUN_1401c9d20(AnimationTargets* targets, NiAVObject* object)
{
    if (object)
    {
        const uint16_t index = FUN_141c1ab80(targets, object);
        if (index != DAT_142e1cc04)
            FUN_141c1ab50(targets, index, 0);

        if (NiNode* node = object->IsNode())
        {
            for (uint32_t child = 0; child < node->children.length; ++child)
                FUN_1401c9d20(targets, node->children.entries[child]);
        }
    }
}
}   // namespace f4m_1401c9d20

// @f4 0x1401c9f70
namespace f4m_1401c9f70 {
extern int DAT_1438cce00;
extern char DAT_1438cc980;
extern char DAT_1436d99cc;
void FUN_141b0f450(void *manager, int *state) throw();

class MemoryManager {
public:
  void *Allocate(size_t size, uint32_t alignment, bool aligned) throw();
};

struct Entry {
  char data[0x10];
  Entry *next;
};

struct BSClonePools {
  char pad[0x14];
  uint32_t capacity;
  uint32_t freeCount;
  uint32_t mask;
  void *sentinel;
  char pad2[0x8];
  Entry *entries;
  uint32_t lock;
  BSClonePools();
};

extern BSClonePools *DAT_1458d4bf0;

// src: PC_PDB_2019 0x1401c9f70
BSClonePools::BSClonePools() {
  DAT_1458d4bf0 = this;
  uint32_t n = 1;
  uint32_t c = 31;
  do {
    if (c-- == 0)
      break;
    n += n;
  } while (n < 32);
  capacity = n;
  freeCount = n;
  sentinel = &DAT_1436d99cc;
  mask = n;
  if (DAT_1438cce00 != 2)
    FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
  entries = (Entry *)((MemoryManager *)&DAT_1438cc980)->Allocate((size_t)n * 24, 0, false);
  if (entries && capacity) {
    Entry *e = entries;
    uint32_t c = capacity;
    do {
      e->next = 0;
      --c;
      ++e;
    } while (c);
  }
  lock = 0;
}
}   // namespace f4m_1401c9f70
