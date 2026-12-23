// src/f4staging/f4blk_1424a0000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x1424a5030
namespace f4m_1424a5030 {
void FUN_1424a7880(void*);

void FUN_1424a5030(void* apArg1)
{
    FUN_1424a7880(*(void**)apArg1);
}
}   // namespace f4m_1424a5030

// @f4 0x1424a5040
namespace f4m_1424a5040 {
// Runs FUN_1424a7260 on the object at +0x0 inside the thread's memory context 0x4a, restoring the previous context afterwards.
// Real names unknown.

// The thread's current memory context id (a field of the thread-local block).
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Sets the thread's memory context for a scope.  Reasoned name.
struct MemoryContextScope1424a5040
{
    MemoryContextScope1424a5040(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope1424a5040() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

struct Target1424a5040;
void FUN_1424a7260(Target1424a5040* target, void* argument) throw();

struct Owner1424a5040
{
    void Run(void* argument);
    Target1424a5040* target;   // 0
};

void Owner1424a5040::Run(void* argument)
{
    MemoryContextScope1424a5040 scope(0x4a);
    FUN_1424a7260(target, argument);
}
}   // namespace f4m_1424a5040

// @f4 0x1424a5130
namespace f4m_1424a5130 {
// The object reached through the owner's first pointer field.
struct InnerObject {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
    void* unk78;
    void* unk80;
    void* unk88;
    void* unk90;
    uint32_t unk98;
};

// The owner of that object.
struct OuterObject {
    InnerObject* inner;
};

// True when the inner object's state word equals two.
bool FUN_1424a5130(OuterObject* self)
{
    InnerObject* inner = self->inner;
    return inner->unk98 == 2;
}
}   // namespace f4m_1424a5130

// @f4 0x1424a51a0
namespace f4m_1424a51a0 {
struct FUN_1424a51a0_Data
{
    uint8_t  unk00[0x98];
    uint32_t count; // 0x98
};

// Reasoned: whether the referenced data's count is 0.
struct FUN_1424a51a0_Ref
{
    FUN_1424a51a0_Data* data;
    bool FUN_1424a51a0() const;
};

bool FUN_1424a51a0_Ref::FUN_1424a51a0() const
{
    return data->count == 0;
}
}   // namespace f4m_1424a51a0

// @f4 0x1424a5260
namespace f4m_1424a5260 {
void FUN_1424a8050(void*);

void FUN_1424a5260(void* apArg1)
{
    FUN_1424a8050(*(void**)apArg1);
}
}   // namespace f4m_1424a5260

// @f4 0x1424a5270
namespace f4m_1424a5270 {
void FUN_1424a8170(void*);

void FUN_1424a5270(void* apArg1)
{
    FUN_1424a8170(*(void**)apArg1);
}
}   // namespace f4m_1424a5270

// @f4 0x1424a5280
namespace f4m_1424a5280 {
// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10d00(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b10fd0(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { FUN_141b10fd0(&allocator); FUN_141b10d00(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A lock that many readers or one writer can hold.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSReadWriteLock {
    BSReadWriteLock() : writerThread(0), lockCount(0) {}

    volatile uint32_t writerThread;
    volatile uint32_t lockCount;
};

// How many pathing tasks exist.  src: reasoned (.data)
extern uint32_t DAT_146593da4;

// One path request and the state of its search.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class PathingTaskData {
public:
    PathingTaskData();

    uint32_t state;
    void* request;
    void* messageQueue;
    void* path;
    void* searcher;
    BSReadWriteLock lock;
    BSTArray startNodes;
    BSTArray goalNodes;
    void* result;
    uint32_t flags;
    bool done;
    bool cancelled;
};

// src: modding community (Buffout 4 PDB)
PathingTaskData::PathingTaskData() : state(0), request(0), messageQueue(0), path(0), searcher(0), result(0), flags(0),
    done(false), cancelled(false)
{
    ++DAT_146593da4;
}
}   // namespace f4m_1424a5280

// @f4 0x1424a5300
namespace f4m_1424a5300 {
// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10d00(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b10fd0(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { FUN_141b10fd0(&allocator); FUN_141b10d00(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A lock that many readers or one writer can hold.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSReadWriteLock {
    BSReadWriteLock() : writerThread(0), lockCount(0) {}

    volatile uint32_t writerThread;
    volatile uint32_t lockCount;
};

// How many pathing tasks exist.  src: reasoned (.data)
extern uint32_t DAT_146593da4;

// A counted pointer.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTSmartPointer {
    void* object;
};

// One path request and the state of its search.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class PathingTaskData {
public:
    PathingTaskData();
    PathingTaskData(BSTSmartPointer& request, BSTSmartPointer& messageQueue);

    // PathingTaskData::SetRequest  // src: modding community (Buffout 4 PDB)
    void FUN_1424a5790(BSTSmartPointer& request, BSTSmartPointer& messageQueue);

    uint32_t state;
    void* request;
    void* messageQueue;
    void* path;
    void* searcher;
    BSReadWriteLock lock;
    BSTArray startNodes;
    BSTArray goalNodes;
    void* result;
    uint32_t flags;
    bool done;
    bool cancelled;
};

// src: modding community (Buffout 4 PDB)
PathingTaskData::PathingTaskData(BSTSmartPointer& request, BSTSmartPointer& messageQueue) : state(0), request(0), messageQueue(0), path(0), searcher(0), result(0), flags(0),
    done(false), cancelled(false)
{
    ++DAT_146593da4;
    FUN_1424a5790(request, messageQueue);
}
}   // namespace f4m_1424a5300

// @f4 0x1424a5790
namespace f4m_1424a5790 {
class ShaderProperty {
public:
    virtual ~ShaderProperty();

    volatile long refCount;
};

struct TextureSet {
    volatile long refCount;
};

void FUN_14000da30(TextureSet* set, uint32_t flags);

struct PropertyPointer {
    PropertyPointer& operator=(const PropertyPointer& other) {
        ShaderProperty* incoming = other.object;
        ShaderProperty* old = object;
        if (incoming != old) {
            if (incoming) {
                _InterlockedIncrement(&incoming->refCount);
            }
            object = incoming;
            if (old && _InterlockedDecrement(&old->refCount) == 0) {
                delete old;
            }
        }
        return *this;
    }

    ShaderProperty* object;
};

struct TexturePointer {
    TexturePointer& operator=(const TexturePointer& other) {
        TextureSet* incoming = other.object;
        TextureSet* old = object;
        if (incoming != old) {
            if (incoming) {
                _InterlockedIncrement(&incoming->refCount);
            }
            object = incoming;
            if (old && _InterlockedDecrement(&old->refCount) == 0) {
                FUN_14000da30(old, 1);
            }
        }
        return *this;
    }

    TextureSet* object;
};

struct MaterialBinding {
    void FUN_1424a5790(const PropertyPointer& newProperty, const TexturePointer& newTextures);

    uint64_t unk00;
    PropertyPointer property;
    uint8_t unk10[0x50];
    TexturePointer textures;
};

// Sets both the shader property and the texture set.
void MaterialBinding::FUN_1424a5790(const PropertyPointer& newProperty, const TexturePointer& newTextures) {
    property = newProperty;
    textures = newTextures;
}
}   // namespace f4m_1424a5790
