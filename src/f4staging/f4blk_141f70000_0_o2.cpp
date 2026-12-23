// src/f4staging/f4blk_141f70000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <windows.h>
#include <intrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x141f70070
namespace f4m_141f70070 {
// src: modding community (Havok hkStringPtr, the error text the check fills)
struct OffsetGeneratorError {
    const char* text;
};

void FUN_1414b01e0(OffsetGeneratorError* error, const char* text);  // hkStringPtr::operator=(const char*)
int FUN_1414b0240(const OffsetGeneratorError* error);              // hkStringPtr::getLength

// src: reasoned layout from this function: a behavior generator (its type byte at +0x43; 4 is a clip generator)
struct OffsetGeneratorNode {
    uint8_t unk00[0x43];
    uint8_t type;  // 43
};

// src: RTTI (.?AVBSOffsetAnimationGenerator@@, an hkbGenerator); fields from this function and its error strings
struct OffsetAnimationGeneratorView {
    void* vtable;
    void* unk008;
    void* unk010;
    void* unk018;
    void* unk020;
    void* unk028;
    void* unk030;
    void* unk038;
    void* unk040;
    void* unk048;
    void* unk050;
    void* unk058;
    void* unk060;
    void* unk068;
    void* unk070;
    void* unk078;
    void* unk080;
    void* unk088;
    OffsetGeneratorNode* defaultGenerator;     // 90
    void* unk98;
    OffsetGeneratorNode* offsetClipGenerator;  // A0
    uint32_t unkA8;
    float offsetRangeStart;                    // AC
    float offsetRangeEnd;                      // B0
};

// src: RTTI (slot 13 of BSOffsetAnimationGenerator's vtable) and the strings it reports; the function's name is not
// known. Checks the generator's setup, puts the first problem into the error text, and reports whether there is none.
bool FUN_141f70070(OffsetAnimationGeneratorView* generator, void* context, OffsetGeneratorError& error)
{
    if (!generator->defaultGenerator) {
        FUN_1414b01e0(&error, "Default Generator not set.");
    } else if (!generator->offsetClipGenerator) {
        FUN_1414b01e0(&error, "BSOffsetAnimationGenerator requires an offset to function.");
    } else if (generator->offsetClipGenerator->type != 4) {
        FUN_1414b01e0(&error, "Offset clip generator not of clip generator type.");
    } else if (generator->offsetRangeStart >= generator->offsetRangeEnd) {
        FUN_1414b01e0(&error, "The range is not setup so that the end is greater than the start.");
    }
    return FUN_1414b0240(&error) == 0;
}
}   // namespace f4m_141f70070

// @f4 0x141f700f0
namespace f4m_141f700f0 {
extern DWORD DAT_145b02f18;
extern const char DAT_142c630d0[];
extern const char DAT_142ea5eb8[];

struct ProfilerEntry_141f700f0 {
    const char* name;
    uint32_t unk08;
    uint32_t timestamp;
};

struct ProfilerContext_141f700f0 {
    uint64_t unk00;
    ProfilerEntry_141f700f0* cursor;
    uint64_t unk10;
    ProfilerEntry_141f700f0* end;
};

void FUN_141f70320(void* self, void* arg);

void FUN_141f700f0(void* self, void* arg)
{
    ProfilerContext_141f700f0* ctx = (ProfilerContext_141f700f0*)TlsGetValue(DAT_145b02f18);
    ProfilerEntry_141f700f0* entry = ctx->cursor;
    if (entry < ctx->end)
    {
        entry->name = DAT_142ea5eb8;
        uint64_t stamp = __rdtsc();
        entry->unk08 = (uint32_t)stamp;
        ctx->cursor = entry + 1;
    }

    FUN_141f70320(self, arg);

    ctx = (ProfilerContext_141f700f0*)TlsGetValue(DAT_145b02f18);
    entry = ctx->cursor;
    if (entry < ctx->end)
    {
        entry->name = DAT_142c630d0;
        uint64_t stamp = __rdtsc();
        entry->unk08 = (uint32_t)stamp;
        ctx->cursor = entry + 1;
    }
}
}   // namespace f4m_141f700f0

// @f4 0x141f70190
namespace f4m_141f70190 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x8];
    Object2* m8; // +0x8
    uint8_t pad10[0x8];
    void* m18; // +0x18
};

struct Object2
{
    const char* m0; // +0x0
    int m8; // +0x8
    uint8_t padc[0x4];
    unsigned char m10; // +0x10
};

struct Object3
{
    void* m0; // +0x0
};

struct Object4
{
    uint8_t pad0[0xb8];
    unsigned char mb8; // +0xb8
    uint8_t padb9[0xf];
    unsigned char mc8; // +0xc8
};


extern int DAT_145b02f18;
void* FUN_14188b200(void*, void*, Object*);
void* FUN_14200ce40(void*, void*, void*, void*, void*);
extern "C" __declspec(dllimport) Object* __stdcall TlsGetValue(int);

void FUN_141f70190(Object4* apArg1, void* apArg2, Object3* apArg3, void* apArg4)
{
    Object* result = (Object*)TlsGetValue(DAT_145b02f18);
    if ((void*)result->m8 < (void*)result->m18)
    {
        Object2* value2 = result->m8;
        result->m8->m0 = "TtBSOffsetAnimationGenerator::generate";
        value2->m8 = (int)__rdtsc();
        result->m8 = (Object2*)&value2->m10;
    }
    if ((void*)apArg4 != (void*)apArg3->m0 && apArg3->m0 != 0)
    {
        FUN_14188b200(apArg3->m0, apArg4, result);
    }
    FUN_14200ce40(apArg1, &apArg1->mb8, &apArg1->mc8, apArg3, apArg4);
    Object* result4 = (Object*)TlsGetValue(DAT_145b02f18);
    if ((void*)result4->m8 < (void*)result4->m18)
    {
        Object2* value6 = result4->m8;
        result4->m8->m0 = "Et";
        value6->m8 = (int)__rdtsc();
        result4->m8 = (Object2*)&value6->m10;
    }
}
}   // namespace f4m_141f70190

// @f4 0x141f70260
namespace f4m_141f70260 {
class BSOffsetAnimationGenerator;

bool FUN_141f70260(const BSOffsetAnimationGenerator*)
{
    return true;
}
}   // namespace f4m_141f70260

// @f4 0x141f70270
namespace f4m_141f70270 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" extern uint32_t DAT_145b02960;

struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};
struct hkMemoryRouter {
    uint64_t unk00[11];
    hkMemoryAllocator* m_heap;
};

struct SubObj {
    uint64_t unk00[15];
    void* unk78;
    uint64_t unk80;
    uint32_t unk88;
    uint16_t unk8c;
    uint8_t flag8e;
};

struct ArgVtbl {
    void* fn[16];
    void* fn80;
};

struct Arg2 {
    ArgVtbl* vtbl;
    void* cached;
};

struct Host {
    uint64_t unk00[15];
    SubObj* obj78;
    uint64_t unk80[2];
    void* unk90;
};

extern "C" SubObj* FUN_14173d880(void* a, void* b);
extern "C" SubObj* FUN_1418bba60(void* mem);
extern "C" void FUN_1416550a0(SubObj* dst, void* src, uint32_t sz);
extern "C" void FUN_1418a4e30(Host* self);

void FUN_141f70270(Host* self, Arg2* arg2) {
    void* p90 = self->unk90;
    if (p90) {
        void* key = arg2->cached;
        if (!key) {
            key = arg2->vtbl->fn80;
        }
        void* src = FUN_14173d880(key, p90)->unk78;
        if (!self->obj78) {
            hkMemoryRouter* r = (hkMemoryRouter*)TlsGetValue(DAT_145b02960);
            void* mem = r->m_heap->blockAlloc(0xa8);
            self->obj78 = mem ? FUN_1418bba60(mem) : 0;
        }
        SubObj* dst = self->obj78;
        FUN_1416550a0(dst, src, 0xa8);
        dst->flag8e = 0;
    } else {
        FUN_1418a4e30(self);
    }
}
}   // namespace f4m_141f70270

// @f4 0x141f70930
#pragma push_macro("g_vectorfConstants")
namespace f4m_141f70930 {
#define g_vectorfConstants DAT_143828450

class hkaAnimation : public hkReferencedObject
{
public:
    virtual void sampleTracks(float time, hkQsTransformf* transforms, float* floats) const;
    virtual void samplePartialTracks(float time, unsigned int numTransformTracks, hkQsTransformf* transforms,
                                     unsigned int numFloatTracks, float* floats) const;
};

class hkaAnimationBinding
{
    unsigned char bindingPrefix[0x20];

public:
    hkArray<short> m_transformTrackToBoneIndices;
};

class BSOffsetAnimationGenerator
{
    unsigned char generatorFields[0xb8];
    hkArray<hkQsTransformf> m_offsetTransforms;
    hkArray<short> m_offsetBoneIndices;

    hkBool SampleOffsetData(const hkaAnimationBinding& binding, const hkaAnimation& animation, float time);
};

// src: PC_PDB_2019 0x141f70930
hkBool BSOffsetAnimationGenerator::SampleOffsetData(const hkaAnimationBinding& binding,
                                                    const hkaAnimation& animation, float time)
{
    animation.samplePartialTracks(time, m_offsetTransforms.getSize(), m_offsetTransforms.begin(), 0, 0);

    hkBool hasOffset(false);
    const hkBool useTrackIndices = binding.m_transformTrackToBoneIndices.isEmpty();
    for (int track = 0; track < m_offsetBoneIndices.getSize(); ++track) {
        if (m_offsetTransforms[track].isApproximatelyEqual(hkQsTransformf(hkQsTransformf::IDENTITY))) {
            m_offsetBoneIndices[track] = -1;
        } else {
            hasOffset = true;
            m_offsetBoneIndices[track] = useTrackIndices ? static_cast<short>(track)
                                                       : binding.m_transformTrackToBoneIndices[track];
        }
    }
    return hasOffset;
}
}   // namespace f4m_141f70930
#pragma pop_macro("g_vectorfConstants")

// @f4 0x141f70a80
namespace f4m_141f70a80 {
class hkbGeneratorPartitionInfo {
public:
    hkbGeneratorPartitionInfo();

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
};

class hkbNode {
public:
    virtual void v0();

protected:
    hkbNode(const hkbNode& other);

public:
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    void* m_userData;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
};

class hkbGenerator : public hkbNode {
public:
    virtual void v0();

protected:
    hkbGenerator(const hkbGenerator& other) : hkbNode(other), m_partitionInfo(), m_syncInfo(0) {}

public:
    hkbGeneratorPartitionInfo m_partitionInfo;
    void* m_syncInfo;
    uint64_t unk80;
    uint64_t unk88;
};

template <class T>
struct hkArray {
    T* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;

    hkArray() : m_data(0), m_size(0), m_capacityAndFlags(static_cast<int32_t>(0x80000000u)) {}
};

struct hkBool {
    char m_bool;

    hkBool(bool b = false) : m_bool(b) {}
};

class BSOffsetAnimationGenerator : public hkbGenerator {
public:
    virtual void v0();

private:
    BSOffsetAnimationGenerator(const BSOffsetAnimationGenerator& arToCopy);

    hkbGenerator* m_pDefaultGenerator;
    uint64_t unk98;
    hkbGenerator* m_pOffsetClipGenerator;
    float m_fOffsetVariable;
    float m_fOffsetRangeStart;
    float m_fOffsetRangeEnd;
    hkArray<void> m_BoneOffsetA;
    hkArray<int16_t> m_BoneIndexA;
    float m_fCurrentPercentage;
    uint32_t m_iCurrentFrame;
    hkBool m_bZeroOffset;
    hkBool m_bOffsetValid;
};

// src: PC_PDB_2019 0x141f70a80
BSOffsetAnimationGenerator::BSOffsetAnimationGenerator(const BSOffsetAnimationGenerator& arToCopy)
    : hkbGenerator(arToCopy)
    , m_pDefaultGenerator(arToCopy.m_pDefaultGenerator)
    , m_pOffsetClipGenerator(arToCopy.m_pOffsetClipGenerator)
    , m_fOffsetVariable(arToCopy.m_fOffsetVariable)
    , m_fOffsetRangeStart(arToCopy.m_fOffsetRangeStart)
    , m_fOffsetRangeEnd(arToCopy.m_fOffsetRangeEnd)
    , m_BoneOffsetA()
    , m_BoneIndexA()
    , m_fCurrentPercentage(0.0f)
    , m_iCurrentFrame(0xFFFFFFFFu)
    , m_bZeroOffset(true)
    , m_bOffsetValid(false)
{
    m_userData = 0;
}
}   // namespace f4m_141f70a80

// @f4 0x141f70b60
namespace f4m_141f70b60 {
// Returns 1 when the modifier's state (+0x42) is 2 or bit 0 of the flags is set, otherwise 2.
int FUN_141f70b60(const char* object, uint8_t flags)
{
    if (object[0x42] != 2) {
        int result = 2;
        if (!(flags & 1)) {
            return result;
        }
    }
    return 1;
}
}   // namespace f4m_141f70b60

// @f4 0x141f70b80
namespace f4m_141f70b80 {
// Reference: saved FNV hkxattributeholder.cpp two-array cleanup; x64 target strides 2/48 and global allocator.
struct Allocator {virtual void slot0();virtual void slot1();virtual void slot2();virtual void slot3();virtual void ReturnMemory(void*,unsigned);};extern Allocator DAT_14382a4d0;
template<class T>struct Array {T* data;int count;unsigned capacity;void Clear(Allocator* allocator){count=0;if((capacity&0x80000000)==0)allocator->ReturnMemory(data,(capacity&0x3fffffff)*sizeof(T));data=0;capacity=0x80000000;}};
struct Entry {unsigned __int64 field0,field8,field10,field18,field20,field28;};
struct Object {
unsigned __int64 field0;
unsigned __int64 field8;
unsigned __int64 field10;
unsigned __int64 field18;
unsigned __int64 field20;
unsigned __int64 field28;
unsigned __int64 field30;
unsigned __int64 field38;
unsigned __int64 field40;
unsigned __int64 field48;
unsigned __int64 field50;
unsigned __int64 field58;
unsigned __int64 field60;
unsigned __int64 field68;
unsigned __int64 field70;
unsigned __int64 field78;
unsigned __int64 field80;
unsigned __int64 field88;
unsigned __int64 field90;
unsigned __int64 field98;
unsigned __int64 fielda0;
unsigned __int64 fielda8;
unsigned __int64 fieldb0;
Array<Entry> entries;Array<unsigned short> indices;void FUN_1418a4df0();void FUN_141f70b80();};
void Object::FUN_141f70b80(){indices.Clear(&DAT_14382a4d0);entries.Clear(&DAT_14382a4d0);FUN_1418a4df0();}
}   // namespace f4m_141f70b80

// @f4 0x141f70c30
namespace f4m_141f70c30 {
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

// operator new of a Havok class: a heap block of nbytes (hkMemoryRouter.h), out of line
void* FUN_141f70c30(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace f4m_141f70c30

// @f4 0x141f70c60
namespace f4m_141f70c60 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t DAT_145b02960;

// Per-thread block allocator interface.
class BlockAllocator
{
public:
    virtual ~BlockAllocator();
    virtual void* Allocate(int size);
    virtual void Free(void* memory, int size);
};

// Per-thread state; the heap allocator is at 0x58.
struct ThreadState
{
    uint8_t unknown00[0x58];
    BlockAllocator* heap;  // 0x58
};

// Counted object header: the allocation size is recorded at 0x0a (0xffff means unknown).
struct CountedHeader
{
    void* vtable;
    uint16_t refCount;  // 0x08
    uint16_t memSize;   // 0x0a
};

// Returns a counted object's block to the thread's heap, using the recorded size when there is one.
void FUN_141f70c60(void* memory, size_t size)
{
    CountedHeader* header = static_cast<CountedHeader*>(memory);
    int blockSize = static_cast<int>(header->memSize == 0xFFFF ? size : header->memSize);
    ThreadState* state = static_cast<ThreadState*>(TlsGetValue(DAT_145b02960));
    state->heap->Free(memory, blockSize);
}
}   // namespace f4m_141f70c60

// @f4 0x141f70cb0
namespace f4m_141f70cb0 {
void FUN_141f70b80(void* object);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long DAT_145b02960;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI BSOffsetAnimationGenerator; REASONED destroys the object and conditionally releases its storage.
void* DeleteBSOffsetAnimationGenerator(void* object, uint32_t flags) {
    FUN_141f70b80(object);
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 240 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(DAT_145b02960));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace f4m_141f70cb0
