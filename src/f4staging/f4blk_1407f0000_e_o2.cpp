// src/f4staging/f4blk_1407f0000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <type_traits>
#include <intrin.h>
#include "BSFixedString.h"
#include "BSTArray.h"

// @f4 0x1407fe0a0
namespace f4m_1407fe0a0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void FUN_14000eea0(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_1407fe0a0(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_14000eea0(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1407fe0a0

// @f4 0x1407fe0f0
namespace f4m_1407fe0f0 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry1407fe0f0 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager1407fe0f0 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager1407fe0f0* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void FUN_14000e040(void* list, Entry1407fe0f0* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_1407fe0f0(void* context, Entry1407fe0f0** item)
{
    EntryManager1407fe0f0* manager = DAT_1458cd0a0;
    Entry1407fe0f0* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_14000e040(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_1407fe0f0

// @f4 0x1407fe150
namespace f4m_1407fe150 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void FUN_140006840(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_1407fe150(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006840(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1407fe150

// @f4 0x1407fe1d0
namespace f4m_1407fe1d0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void FUN_140006a20(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_1407fe1d0(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006a20(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1407fe1d0

// @f4 0x1407fe2a0
namespace f4m_1407fe2a0 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_1407fe2a0(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1407fe2a0

// @f4 0x1407fe2c0
namespace f4m_1407fe2c0 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FUN_1407fe2c0(void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_1407fe2c0

// @f4 0x1407fe310
namespace f4m_1407fe310 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry1407fe310 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager1407fe310 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager1407fe310* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void FUN_1400041b0(void* list, Entry1407fe310* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_1407fe310(void* context, Entry1407fe310** item)
{
    EntryManager1407fe310* manager = DAT_1438ccfd0;
    Entry1407fe310* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_1400041b0(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_1407fe310

// @f4 0x1407fe360
namespace f4m_1407fe360 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1407fe360(ManagedObject* const& object)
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
}   // namespace f4m_1407fe360

// @f4 0x1407fe4e0
namespace f4m_1407fe4e0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void FUN_140006a20(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_1407fe4e0(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006a20(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1407fe4e0

// @f4 0x1407fe560
namespace f4m_1407fe560 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void FUN_140006840(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_1407fe560(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006840(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1407fe560

// @f4 0x1407fe5f0
namespace f4m_1407fe5f0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1407fe5f0(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1407fe5f0

// @f4 0x1407fe640
namespace f4m_1407fe640 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1407fe640(ManagedObject* const& object)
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
}   // namespace f4m_1407fe640

// @f4 0x1407fe6c0
namespace f4m_1407fe6c0 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_1407fe6c0(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1407fe6c0

// @f4 0x1407fe6e0
namespace f4m_1407fe6e0 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FUN_1407fe6e0(void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_1407fe6e0

// @f4 0x1407fe8c0
namespace f4m_1407fe8c0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void FUN_14000eea0(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_1407fe8c0(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_14000eea0(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1407fe8c0

// @f4 0x1407fe910
namespace f4m_1407fe910 {
struct Asset
{
    void* vtable;
    uint32_t resourceMetadata;
    volatile uint32_t referenceState;
};

struct AssetRegistry
{
    void* registryState;
};

struct AssetManager
{
    std::aligned_storage<0x100, 8>::type managerState;
    AssetRegistry registry;
};

extern AssetManager* DAT_1458cd0a0;
void FUN_14000e040(AssetRegistry* registry, Asset* asset);

bool FUN_1407fe910(const void*, Asset* const& entry)
{
    Asset* asset = entry;
    AssetManager* manager = DAT_1458cd0a0;
    const uint32_t kind = asset->referenceState & 0x70000000u;
    if (kind == 0x10000000u || kind == 0x20000000u)
    {
        FUN_14000e040(&manager->registry, asset);
        (void)asset->referenceState;
    }
    return true;
}
}   // namespace f4m_1407fe910

// @f4 0x1407fe960
namespace f4m_1407fe960 {
struct AnimationGraphHolder;
struct AnimationTaskData;

struct AnimatedReference
{
    unsigned char formState[0x28];
    volatile long references;
    unsigned char referenceState[0x1c];
    const void* animationDispatch;

    AnimationGraphHolder* AnimationGraph()
    {
        return reinterpret_cast<AnimationGraphHolder*>(&animationDispatch);
    }
};

struct ReferencePointer
{
    AnimatedReference* reference;

    ReferencePointer(const ReferencePointer& source) : reference(source.reference)
    {
        Attach(source.reference);
    }

    void Attach(AnimatedReference* object)
    {
        if (object)
            _InterlockedIncrement(&object->references);
        reference = object;
    }
};

struct QueuedReferenceAnimationTask;
void FUN_14081e840(QueuedReferenceAnimationTask* task, const AnimationTaskData* data, uint32_t flags);
void FUN_14081ddc0(AnimationGraphHolder* holder);
extern const void* DAT_142d049a8[];
extern const void* DAT_142d04a70[];

struct QueuedReferenceAnimationTask
{
    const void* dispatch;
    unsigned char baseTaskState[0x58];
    const void* secondaryDispatch;
    unsigned char animationState[0x2b0];
    ReferencePointer target;

    QueuedReferenceAnimationTask* FUN_1407fe960(const ReferencePointer& reference,
                                               const AnimationTaskData* data, uint32_t flags);
};

QueuedReferenceAnimationTask* QueuedReferenceAnimationTask::FUN_1407fe960(
    const ReferencePointer& reference, const AnimationTaskData* data, uint32_t flags)
{
    FUN_14081e840(this, data, flags);
    dispatch = DAT_142d049a8;
    secondaryDispatch = DAT_142d04a70;
    target.ReferencePointer::ReferencePointer(reference);

    AnimatedReference* object = reference.reference;
    if (object)
    {
        FUN_14081ddc0(object->AnimationGraph());
        return this;
    }
    FUN_14081ddc0(0);
    return this;
}
}   // namespace f4m_1407fe960

// @f4 0x1407fe9f0
namespace f4m_1407fe9f0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x58];
    void* m60; // +0x60
    uint8_t pad68[0x2b0];
    void* m318; // +0x318
};

struct Object2
{
    Object3* m0; // +0x0
};

struct Object3
{
    uint8_t pad0[0x28];
    int m28; // +0x28
    uint8_t pad2c[0x1c];
    unsigned char m48; // +0x48
};


extern unsigned char DAT_142d049a8[];
extern unsigned char DAT_142d04a70[];
void FUN_14081ddc0(void*);
void FUN_14081e920(void*, void*, int, int);

void* FUN_1407fe9f0(Object* apArg1, Object2* apArg2, void* apArg3, int apArg4, int apArg5)
{
    FUN_14081e920(apArg1, apArg3, apArg4, apArg5);
    apArg1->m0 = DAT_142d049a8;
    apArg1->m60 = DAT_142d04a70;
    apArg1->m318 = apArg2->m0;
    void* value2 = apArg2->m0;
    if (apArg2->m0 != 0)
    {
        void* value = apArg2->m0;
        _InterlockedIncrement((long*)&apArg2->m0->m28);
        value2 = value;
    }
    apArg1->m318 = value2;
    if (apArg2->m0 != 0)
    {
        FUN_14081ddc0(&apArg2->m0->m48);
        return apArg1;
    }
    FUN_14081ddc0(apArg2->m0);
    return apArg1;
}
}   // namespace f4m_1407fe9f0

// @f4 0x1407fea80
namespace f4m_1407fea80 {
struct TargetObject
{
    uint8_t unk00[0x318];
    void* unk318;
};

extern "C" void* FUN_1407fea80(TargetObject* self)
{
    void* ptr = self->unk318;

    if (ptr != nullptr)
    {
        void* adjusted_ptr = (uint8_t*)ptr + 0x48;
        return adjusted_ptr;
    }

    return nullptr;
}
}   // namespace f4m_1407fea80

// @f4 0x1407feaa0
namespace f4m_1407feaa0 {
extern __declspec(thread) unsigned DAT_146a8c9c0;
class MemoryContext {
public:
  explicit MemoryContext(unsigned context) : saved(DAT_146a8c9c0) {
    DAT_146a8c9c0 = context;
  }
  ~MemoryContext() { DAT_146a8c9c0 = saved; }
  unsigned saved;
};
class FixedLengthMemoryManagementPol;
template <class T, unsigned N, class Policy> class BSStringT {
public:
  T buffer[N];
  T *data;
  unsigned short length, capacity;
  BSStringT() : data(0), length(0), capacity(0) {}
  const T *c_str() const { return data ? data : ""; }
  bool Set(const T *string, size_t maxLength) throw();
};
template <unsigned N>
class BSStaticStringT
    : public BSStringT<char, N, FixedLengthMemoryManagementPol> {};
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {};
namespace FilePathUtilities {
bool SplitPath(const char *, BSStaticStringT<260> &,
               BSStaticStringT<260> &) throw();
bool SplitExt(const char *, BSStaticStringT<260> &,
              BSStaticStringT<260> &) throw();
bool Join(const char *, const char *, BSStaticStringT<260> &) throw();
bool NormPath(const char *, BSStaticStringT<260> &, bool) throw();
} // namespace FilePathUtilities
extern BSFixedString *FUN_141b41d40(BSFixedString *, const char *) throw();
extern BSFixedString &FUN_141b41fc0(BSFixedString *, BSFixedString &) throw();
extern void FUN_141b41e60(BSFixedString *) throw();
extern const char *FUN_141b41fe0(const BSFixedString *) throw();
extern const BSTArray<BSFixedString> &
FUN_1416e87f0(const BSFixedString &) throw();
extern const BSFixedString &FUN_1414a5c80() throw();
namespace BShkbHkxDBUtils {
const BSFixedString &QhkxDBDataName() throw();
}
namespace BShkbHkxDB {
class QueuedHandles {
public:
  bool AddRequest(const char *, bool, const BSFixedString &) throw();
};
} // namespace BShkbHkxDB
struct BSTSmartPointerGamebryoRefCount;
template <class T, class Policy> class BSTSmartPointer {
public:
  T *pObject;
  T *operator->() const { return pObject; }
};
template <class T> class BSAutoQueuedResourceCollection {
public:
  const BSTSmartPointer<T, BSTSmartPointerGamebryoRefCount> &
  operator->() throw();
};
namespace AnimationSystemUtils {

// src: PC_PDB_2019 0x1407feaa0
bool QueueAnimationsForProject(
    const char *pBehaviorProjectPath,
    BSAutoQueuedResourceCollection<BShkbHkxDB::QueuedHandles> &arHandleQueue,
    BSFixedString &arProjectName) {
  MemoryContext context(0x73);
  arHandleQueue->AddRequest(pBehaviorProjectPath, false, FUN_1414a5c80());
  BSStaticStringT<260> projectName, projectPath, fileInProjectToLoad,
      normFileInProjectToLoad;
  bool success = false;
  if (FilePathUtilities::SplitPath(pBehaviorProjectPath, projectPath,
                                   projectName) &&
      FilePathUtilities::SplitExt(projectName.c_str(), projectName,
                                  fileInProjectToLoad)) {

    BSFixedString name;
    FUN_141b41fc0(&arProjectName, *FUN_141b41d40(&name, projectName.c_str()));
    FUN_141b41e60(&name);
    const BSTArray<BSFixedString> &files = FUN_1416e87f0(arProjectName);
    for (unsigned i = 0; i < files.size; ++i) {
      const BSFixedString *filenames =
          static_cast<const BSFixedString *>(files.data);
      const char *filename = FUN_141b41fe0(filenames + i);
      if (FilePathUtilities::Join(projectPath.c_str(), filename,
                                  fileInProjectToLoad)) {
        if (!FilePathUtilities::NormPath(fileInProjectToLoad.c_str(),
                                         normFileInProjectToLoad, true))
          normFileInProjectToLoad.Set(fileInProjectToLoad.c_str(), 0);
        const char *normalized = normFileInProjectToLoad.c_str();
        arHandleQueue->AddRequest(normalized, false,
                                  BShkbHkxDBUtils::QhkxDBDataName());
      }
    }
    success = true;
  }
  return success;
}
} // namespace AnimationSystemUtils
}   // namespace f4m_1407feaa0
