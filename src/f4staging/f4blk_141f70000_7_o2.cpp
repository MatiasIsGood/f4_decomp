// src/f4staging/f4blk_141f70000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <intrin.h>
#include <emmintrin.h>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x141f77030
namespace f4m_141f77030 {
struct Object;

struct Object
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

void FUN_1419c83b0(void*, int, void*);

void FUN_141f77030(Object* apArg1, void* apArg2)
{
    FUN_1419c83b0(&apArg1->m20, 0xa0, apArg2);
}
}   // namespace f4m_141f77030

// @f4 0x141f77050
namespace f4m_141f77050 {
struct Object;

struct Object
{
    int m0; // +0x0
    int m4; // +0x4
};


void FUN_141f77050(void* apArg1, void* apArg2, Object* apArg3)
{
    apArg3->m4 = 1;
    apArg3->m0 = 0x14;
}
}   // namespace f4m_141f77050

// @f4 0x141f77060
namespace f4m_141f77060 {
// A partially initialised description record: two 16-bit type codes.  src: reasoned name
struct Record {
    uint16_t first;           // 0x00
    uint8_t pad002[0x8e];     // 0x02
    uint16_t second;          // 0x90
};

// Fills in the two type codes and returns the record.  src: reasoned name
Record* FUN_141f77060(Record* self)
{
    self->first = 2;
    self->second = 0x15;
    return self;
}
}   // namespace f4m_141f77060

// @f4 0x141f77080
namespace f4m_141f77080 {
struct Object
{
	unsigned short u0;
};


Object* FUN_141f77080(Object* apThis)
{
	apThis->u0 = 0x15;
	return apThis;
}
}   // namespace f4m_141f77080

// @f4 0x141f77090
namespace f4m_141f77090 {
void* FUN_141f77090(void* value)
{
    return value;
}
}   // namespace f4m_141f77090

// @f4 0x141f770a0
namespace f4m_141f770a0 {
// src: reasoned - constant getter
int FUN_141f770a0()
{
    return 0xa0;
}
}   // namespace f4m_141f770a0

// @f4 0x141f770b0
namespace f4m_141f770b0 {
// Minimal stand-ins for Havok generator types; fields sit at their exact offsets.
struct GeneratorPartitionInfoStandIn {
    unsigned char bytes[0x28];
};

struct GeneratorStandIn {
    const void* vtable;                           // 0x00
    unsigned char pad08[0x28];                    // 0x08
    uint64_t flags;                               // 0x30
    unsigned char pad38[0x18];                    // 0x38
    GeneratorPartitionInfoStandIn partitionInfo;  // 0x50
    uint64_t field78;                             // 0x78
    unsigned char pad80[0x10];                    // 0x80
    GeneratorStandIn* defaultGenerator;           // 0x90
};

extern "C" {
void* FUN_1418bb520(GeneratorStandIn* node, int nodeType);
void* FUN_141872490(GeneratorPartitionInfoStandIn* partitionInfo);
extern const unsigned char DAT_142dc2218[];  // hkbGenerator vftable
extern const unsigned char DAT_142ea6f38[];  // DynamicAnimationTaggingGenerator vftable
}

GeneratorStandIn* FUN_141f770b0(GeneratorStandIn* self) {
    FUN_1418bb520(self, 0x15);
    self->vtable = DAT_142dc2218;
    FUN_141872490(&self->partitionInfo);
    self->field78 = 0;
    self->flags |= 1;
    self->vtable = DAT_142ea6f38;
    self->defaultGenerator = nullptr;
    return self;
}
}   // namespace f4m_141f770b0

// @f4 0x141f77110
namespace f4m_141f77110 {
// src: PC_PDB_2019 0x141f77110
class hkFinishLoadedObjectFlag {
public:
    int m_finishing;
};

class hkbGeneratorPartitionInfo {
public:
    hkbGeneratorPartitionInfo();
    char m_partitionData[0x40];
};

class hkbNode {
public:
    hkbNode(hkFinishLoadedObjectFlag flag);
    virtual void nodeVirtual();
    char m_pad08[0x28];
    uint64_t m_flags;
    char m_pad38[0x0b];
    uint8_t m_nodeType;
    char m_pad44[0x0c];
};

class hkbGenerator : public hkbNode {
public:
    hkbGenerator(hkFinishLoadedObjectFlag flag)
        : hkbNode(flag), m_partitionInfo()
    {
        m_flags |= 1;
    }
    virtual void generatorVirtual();
    hkbGeneratorPartitionInfo m_partitionInfo;
};

class DynamicAnimationTaggingGenerator : public hkbGenerator {
public:
    DynamicAnimationTaggingGenerator(hkFinishLoadedObjectFlag flag);
    virtual void taggingVirtual();
    void* m_pDefaultGenerator;
};

DynamicAnimationTaggingGenerator::DynamicAnimationTaggingGenerator(hkFinishLoadedObjectFlag flag)
    : hkbGenerator(flag)
{
    if (flag.m_finishing) {
        m_nodeType = 0x15;
    }
}
}   // namespace f4m_141f77110

// @f4 0x141f77160
namespace f4m_141f77160 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" extern uint32_t DAT_145b02960;
extern "C" void* FUN_141f77460(void* mem, void* arg);

struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

struct hkMemoryRouter {
    uint64_t unk00[11];
    hkMemoryAllocator* m_heap;
};

// src: Havok SDK (hkMemoryRouter heap alloc + construct)
void* AllocAndConstruct_141f77160(void* arg) {
    hkMemoryRouter* router = (hkMemoryRouter*)TlsGetValue(DAT_145b02960);
    void* mem = router->m_heap->blockAlloc(0xa0);
    return mem ? FUN_141f77460(mem, arg) : 0;
}
}   // namespace f4m_141f77160

// @f4 0x141f771b0
namespace f4m_141f771b0 {
struct Obj {
    char m_pad_0x0[0x90];
    void* m_value;
};

bool FUN_141f771b0(Obj* self) { return self->m_value != 0; }
}   // namespace f4m_141f771b0

// @f4 0x141f771d0
namespace f4m_141f771d0 {
// src: PC_PDB_2019 0x141f771d0
// DynamicAnimationTaggingGenerator::getChildren (Havok/Behavior/Custom/Generator/DynamicAnimationTaggingGenerator):
// reports the default generator as the node's only child.

class hkMemoryAllocator;
class hkbNode;
class hkbGenerator;

extern hkMemoryAllocator DAT_14382a4d0;   // hkContainerHeapAllocator::s_alloc (src: Havok)

// src: Havok (hkResult)
struct hkResult
{
public:
    hkResult() {}
    hkResult(int value) : m_enum(value) {}

    int m_enum;
};

// src: Havok (hkArrayUtil)
struct hkArrayUtil
{
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);

    template <class T>
    static void construct(T* t, int n)
    {
        for (int i = 0; i < n; ++i) {
            new (t + i) T();
        }
    }
};

// src: Havok (hkbNodeChildInfo, reduced)
struct hkbNodeChildInfo
{
    hkbNodeChildInfo() : m_node(0), m_nodeInfo(0), m_childIndex(0), m_isGenerator(false), m_isActive(false) {}

    hkbNode* m_node;            // 00
    void* m_nodeInfo;           // 08
    short m_childIndex;         // 10
    bool m_isGenerator;         // 12
    bool m_isActive;            // 13
};

// src: Havok (hkArray<T, hkContainerHeapAllocator>, reduced)
template <class T>
class hkArray
{
public:
    int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }

    __forceinline void setSize(int n)   // HK_FORCE_INLINE in Havok
    {
        if (getCapacity() < n) {
            int capacity2 = 2 * getCapacity();
            int newCapacity = (n < capacity2) ? capacity2 : n;
            hkArrayUtil::_reserve(DAT_14382a4d0, this, newCapacity, sizeof(T));
        }
        hkArrayUtil::construct(m_data + m_size, n - m_size);
        m_size = n;
    }

    T& operator[](int i) { return m_data[i]; }

    T* m_data;                 // 00
    int m_size;                // 08
    int m_capacityAndFlags;    // 0c
};

// src: PC_PDB_2019 (hkbNode, reduced)
class hkbNode
{
public:
    // src: PC_PDB_2019 (hkbNode::ChildrenInfo)
    struct ChildrenInfo
    {
        hkArray<hkbNodeChildInfo>& m_childInfos;   // 00
    };

    virtual ~hkbNode();
};

// src: PC_PDB_2019 (hkbGenerator, reduced)
class hkbGenerator : public hkbNode
{
public:
    char m_generatorData[0x88];   // 08 (hkbGenerator body, not used here)
};

// src: PC_PDB_2019 (DynamicAnimationTaggingGenerator)
class DynamicAnimationTaggingGenerator : public hkbGenerator
{
public:
    virtual void getChildren(int, hkbNode::ChildrenInfo& arChildrenInfo);

    hkbGenerator* m_pDefaultGenerator;   // 90
};

void DynamicAnimationTaggingGenerator::getChildren(int, hkbNode::ChildrenInfo& arChildrenInfo)
{
    if (m_pDefaultGenerator) {
        arChildrenInfo.m_childInfos.setSize(1);
        arChildrenInfo.m_childInfos[0].m_node = m_pDefaultGenerator;
        arChildrenInfo.m_childInfos[0].m_isGenerator = true;
    }
}
}   // namespace f4m_141f771d0

// @f4 0x141f772b0
namespace f4m_141f772b0 {
struct Obj { uint8_t unknown0[0x90]; void* f90; };
void FUN_1414b01e0(void* ctx, const char* msg);
int FUN_1414b0240(void* ctx);
// Warns when no default generator is set, then reports whether the context is empty.
bool FUN_141f772b0(Obj* a, void* b, void* ctx)
{
    if (!a->f90)
        FUN_1414b01e0(ctx, "Default Generator not set.");
    return FUN_1414b0240(ctx) == 0;
}
}   // namespace f4m_141f772b0

// @f4 0x141f772f0
namespace f4m_141f772f0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long DAT_145b02f18;   // TLS slot of the thread's monitor stream
extern const char DAT_142c630d0[];    // timer end command

class hkbContext;
class hkbGeneratorOutput;

class hkbGeneratorOutputUtils
{
public:
    static void copyGeneratorOutput(const hkbGeneratorOutput& from, hkbGeneratorOutput& to);
};

class hkMonitorStream
{
public:
    struct TimerCommand
    {
        const char* m_commandAndMonitor;
        unsigned int m_time0;

        void setTime() { m_time0 = (unsigned int)__rdtsc(); }
    };

    static hkMonitorStream& getInstance() { return *static_cast<hkMonitorStream*>(TlsGetValue(DAT_145b02f18)); }
    bool memoryAvailable() const { return m_end < m_capacityMinusEpsilon; }
    char* getEnd() { return m_end; }
    void setEnd(char* end) { m_end = end; }

    void timerCommand(const char* command)
    {
        if (memoryAvailable())
        {
            TimerCommand* h = reinterpret_cast<TimerCommand*>(getEnd());
            h->m_commandAndMonitor = command;
            h->setTime();
            setEnd(reinterpret_cast<char*>(h + 1));
        }
    }

    char* m_start;
    char* m_end;
    char* m_capacity;
    char* m_capacityMinusEpsilon;
};

class DynamicAnimationTaggingGenerator
{
public:
    virtual void generate(const hkbContext& context, const hkbGeneratorOutput** activeChildrenOutput, hkbGeneratorOutput& output, float timeOffset) const;
};

// src: PC_PDB_2019 0x141f772f0
void DynamicAnimationTaggingGenerator::generate(const hkbContext&, const hkbGeneratorOutput** activeChildrenOutput, hkbGeneratorOutput& output, float) const
{
    hkMonitorStream::getInstance().timerCommand("TtDynamicAnimationTaggingGenerator::generate");

    const hkbGeneratorOutput* childOutput = activeChildrenOutput[0];
    if (&output != childOutput && childOutput != 0)
        hkbGeneratorOutputUtils::copyGeneratorOutput(*childOutput, output);

    hkMonitorStream::getInstance().timerCommand(DAT_142c630d0);
}
}   // namespace f4m_141f772f0

// @f4 0x141f773a0
namespace f4m_141f773a0 {
class DynamicAnimationTaggingGenerator;

bool FUN_141f773a0(const DynamicAnimationTaggingGenerator*)
{
    return true;
}
}   // namespace f4m_141f773a0

// @f4 0x141f773b0
namespace f4m_141f773b0 {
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

void FUN_141f773b0(Host* self, Arg2* arg2) {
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
}   // namespace f4m_141f773b0

// @f4 0x141f77460
namespace f4m_141f77460 {
// hkbGenerator vftable  // src: PDB 1.10.155
extern const unsigned char DAT_142dc2218[];
// DynamicAnimationTaggingGenerator vftable  // src: PDB 1.10.155
extern const unsigned char DAT_142ea6f38[];

// hkbNode::hkbNode  // src: PDB 1.10.155
extern void FUN_1418bb5a0(void *arThis, const void *arToCopy);
// hkbGeneratorPartitionInfo::hkbGeneratorPartitionInfo  // src: PDB 1.10.155
extern void FUN_141872490(void *arPartitionInfo);

struct hkbGenerator;

// src: PDB 1.10.155
struct hkbGeneratorPartitionInfo
{
    unsigned int m_boneMask[8];
    unsigned int m_partitionMask[1];
    __int16 m_numBones;
    __int16 m_numMaxPartitions;
};

// src: PDB 1.10.155
struct DynamicAnimationTaggingGenerator
{
    const void *__vftable;                        // 0x00
    unsigned char _pad0[0x30 - 0x08];             // 0x08
    unsigned __int64 m_userData;                  // 0x30
    unsigned char _pad1[0x50 - 0x38];             // 0x38
    hkbGeneratorPartitionInfo m_partitionInfo;    // 0x50
    void *m_syncInfo;                             // 0x78
    unsigned char _pad2[0x90 - 0x80];             // 0x80
    hkbGenerator *m_pDefaultGenerator;            // 0x90
};

// DynamicAnimationTaggingGenerator::DynamicAnimationTaggingGenerator  // src: PDB 1.10.155
DynamicAnimationTaggingGenerator *FUN_141f77460(
    DynamicAnimationTaggingGenerator *this_,
    const DynamicAnimationTaggingGenerator *arToCopy)
{
    FUN_1418bb5a0(this_, arToCopy);
    this_->__vftable = DAT_142dc2218;
    FUN_141872490(&this_->m_partitionInfo);
    this_->__vftable = DAT_142ea6f38;
    this_->m_syncInfo = nullptr;
    hkbGenerator *defaultGenerator = arToCopy->m_pDefaultGenerator;
    this_->m_userData |= 1;
    this_->m_pDefaultGenerator = defaultGenerator;
    return this_;
}
}   // namespace f4m_141f77460

// @f4 0x141f774d0
namespace f4m_141f774d0 {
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
void* FUN_141f774d0(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace f4m_141f774d0

// @f4 0x141f77500
namespace f4m_141f77500 {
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

// hkReferencedObject::operator delete (HK_DECLARE_CLASS_ALLOCATOR, hkMemoryRouter.h), out of line
void FUN_141f77500(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_141f77500

// @f4 0x141f77550
namespace f4m_141f77550 {
void FUN_1418a4df0(void* object);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long DAT_145b02960;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI DynamicAnimationTaggingGenerator; REASONED destroys the object and conditionally releases its storage.
void* DeleteDynamicAnimationTaggingGenerator(void* object, uint32_t flags) {
    FUN_1418a4df0(object);
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 160 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(DAT_145b02960));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace f4m_141f77550

// @f4 0x141f77670
namespace f4m_141f77670 {
void FUN_1416a3850(void* member, void* value);

// Hands the first value to the member at +0x30 and the second to the member at +0x60 (FUN_1416a3850 each).
void FUN_141f77670(char* object, void* first, void* second)
{
    FUN_1416a3850(object + 0x30, first);
    FUN_1416a3850(object + 0x60, second);
}
}   // namespace f4m_141f77670

// @f4 0x141f776b0
namespace f4m_141f776b0 {
// hkpRotationalConstraintData::getType - virtual function slot 4.
// Returns the constraint data type identifier.
int FUN_141f776b0()
{
    return 16;
}
}   // namespace f4m_141f776b0

// @f4 0x141f776c0
namespace f4m_141f776c0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x30];
    unsigned char m30; // +0x30
    uint8_t pad31[0x2f];
    unsigned char m60; // +0x60
};

struct Object2
{
    unsigned char m0; // +0x0
};

unsigned char FUN_1416a3950(void*, float);

void* FUN_141f776c0(Object* apArg1, Object2* apArg2)
{
    if ((FUN_1416a3950(&apArg1->m30, 1e-05f)) != 0)
    {
        if ((FUN_1416a3950(&apArg1->m60, 1e-05f)) != 0)
        {
            apArg2->m0 = 1;
            return apArg2;
        }
    }
    apArg2->m0 = 0;
    return apArg2;
}
}   // namespace f4m_141f776c0

// @f4 0x141f77730
namespace f4m_141f77730 {
struct Object;

struct Object
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

void FUN_1419c83b0(void*, int, void*);

void FUN_141f77730(Object* apArg1, void* apArg2)
{
    FUN_1419c83b0(&apArg1->m20, 0x80, apArg2);
}
}   // namespace f4m_141f77730

// @f4 0x141f77750
namespace f4m_141f77750 {
// src: PC_PDB_2019 0x141f77750
class hkBool {
public:
    char m_bool;
    operator bool() const { return m_bool != 0; }
};

class hkpConstraintData {
public:
    struct RuntimeInfo {
        int m_sizeOfExternalRuntime;
        int m_numSolverResults;
    };
    virtual void getRuntimeInfo(hkBool wantRuntime, RuntimeInfo& infoOut) const = 0;
};

class hkpRotationalConstraintData : public hkpConstraintData {
public:
    enum { SOLVER_RESULT_MAX = 3 };
    struct Runtime {
        char m_solverResults[0x18];
    };
    virtual void getRuntimeInfo(hkBool wantRuntime, hkpConstraintData::RuntimeInfo& infoOut) const;
};

// Solver results and runtime size are only reported when the caller wants a runtime.
void hkpRotationalConstraintData::getRuntimeInfo(hkBool wantRuntime, hkpConstraintData::RuntimeInfo& infoOut) const
{
    if (wantRuntime) {
        infoOut.m_numSolverResults = SOLVER_RESULT_MAX;
        infoOut.m_sizeOfExternalRuntime = sizeof(Runtime);
    } else {
        infoOut.m_numSolverResults = 0;
        infoOut.m_sizeOfExternalRuntime = 0;
    }
}
}   // namespace f4m_141f77750

// @f4 0x141f77770
namespace f4m_141f77770 {
struct Object;

struct Object
{
    unsigned short m0; // +0x0
    uint8_t pad2[0x6e];
    unsigned short m70; // +0x70
};


Object* FUN_141f77770(Object* apArg1)
{
    apArg1->m0 = 4;
    apArg1->m70 = 0xd;
    return apArg1;
}
}   // namespace f4m_141f77770

// @f4 0x141f77790
namespace f4m_141f77790 {
struct Obj_141f77790
{
    void* FUN_141f77790();
};

void* Obj_141f77790::FUN_141f77790()
{
    return this;
}
}   // namespace f4m_141f77790

// @f4 0x141f777a0
namespace f4m_141f777a0 {
// hkpRotationalConstraintData::Atoms occupies 128 bytes: a
// hkpSetLocalRotationsConstraintAtom (112 bytes) followed by a
// hkpAngConstraintAtom (16 bytes).  getSizeOfAllAtoms reports that total.

int FUN_141f777a0()
{
    return 128;
}
}   // namespace f4m_141f777a0

// @f4 0x141f777b0
namespace f4m_141f777b0 {
extern __m128 DAT_142db9ea0;
extern __m128 DAT_142db9eb0;

__m128 FUN_141f777b0(const __m128& r)
{
    __m128 e = _mm_rsqrt_ps(r);
    __m128 he = _mm_mul_ps(r, e);
    he = _mm_mul_ps(he, e);
    __m128 ree = _mm_sub_ps(DAT_142db9ea0, he);
    __m128 scaledE = _mm_mul_ps(DAT_142db9eb0, e);
    return _mm_mul_ps(ree, scaledE);
}
}   // namespace f4m_141f777b0

// @f4 0x141f777e0
namespace f4m_141f777e0 {
// src: PC_PDB_2019 0x141f777e0
// BSLookAtModifierBoneData::BSLookAtModifierBoneData()
// Default state of one bone entry of the look-at modifier: forward/up axes in
// local space, per-axis color coding, symmetric angle limits, gains and the
// three identity reference transforms (default, custom, current).


typedef unsigned char hkBool;

// Identity rotation and unit scale shared by the Havok math library: the two
// constant vectors the modifier's reference transforms start from.
extern const __m128 DAT_143828650;   // (0, 0, 0, 1)
extern const __m128 DAT_143828480;   // (1, 1, 1, 1)

struct __declspec(align(16)) hkVector4f
{
    __m128 m_quad;

    hkVector4f() {}

    hkVector4f(float x, float y, float z, float w)
    {
        m_quad = _mm_set_ps(w, z, y, x);
    }

    void set(float x, float y, float z, float w)
    {
        m_quad = _mm_set_ps(w, z, y, x);
    }

    void setZero()
    {
        m_quad = _mm_setzero_ps();
    }

    void setIdentityRotation()
    {
        m_quad = DAT_143828650;
    }

    void setOnes()
    {
        m_quad = DAT_143828480;
    }
};

typedef hkVector4f hkQuaternionf;

struct __declspec(align(16)) hkQsTransformf
{
    hkVector4f m_translation;
    hkQuaternionf m_rotation;
    hkVector4f m_scale;

    void setIdentity()
    {
        m_translation.setZero();
        m_rotation.setIdentityRotation();
        m_scale.setOnes();
    }
};

enum AXIS_COLOR
{
    AXIS_COLOR_RED = 1,
    AXIS_COLOR_GREEN = 2,
    AXIS_COLOR_BLUE = 3
};

class BSLookAtModifierBoneData
{
public:
    BSLookAtModifierBoneData();

    short m_index;                            // 0x000
    hkVector4f m_fwdAxisLS;                   // 0x010
    hkVector4f m_upAxisLS;                    // 0x020
    hkBool m_specifyAxesByColor;              // 0x030
    signed char m_forwardAxisColor;           // 0x031
    signed char m_upAxisColor;                // 0x032
    float m_limitAngleDegrees;                // 0x034
    float m_limitAngleDegreesLeft;            // 0x038
    float m_limitAngleDegreesRight;           // 0x03c
    float m_limitAngleDegreesUp;              // 0x040
    float m_limitAngleDegreesDown;            // 0x044
    float m_onGain;                           // 0x048
    float m_offGain;                          // 0x04c
    float m_onLeadIn;                         // 0x050
    float m_offLeadIn;                        // 0x054
    hkBool m_rotateAboutAxes;                 // 0x058
    hkBool m_enabled;                         // 0x059
    hkBool m_drawDebugInfo;                   // 0x05a
    hkVector4f m_axisFwdLS;                   // 0x060
    hkVector4f m_axisUpLS;                    // 0x070
    hkVector4f m_axisSideLS;                  // 0x080
    hkVector4f m_currentFwdAxisLS;            // 0x090
    hkQuaternionf m_currentRotMS;             // 0x0a0
    float m_currentGain;                      // 0x0b0
    hkQsTransformf m_defaultRefTransformMS;   // 0x0c0
    hkQsTransformf m_defaultRefTransformLS;   // 0x0f0
    float m_defaultOffsetFwd;                 // 0x120
    float m_defaultOffsetVert;                // 0x124
    hkQsTransformf m_customRefTransformMS;    // 0x130
    hkQsTransformf m_customRefTransformLS;    // 0x160
    float m_customOffsetFwd;                  // 0x190
    float m_customOffsetVert;                 // 0x194
    hkQsTransformf m_currentRefTransformMS;   // 0x1a0
    hkQsTransformf m_currentRefTransformLS;   // 0x1d0
    float m_currentOffsetFwd;                 // 0x200
    float m_currentOffsetVert;                // 0x204
};

BSLookAtModifierBoneData::BSLookAtModifierBoneData()
    : m_index(-1)
    , m_fwdAxisLS(0.0f, 1.0f, 0.0f, 0.0f)
    , m_upAxisLS(0.0f, 0.0f, 1.0f, 0.0f)
    , m_specifyAxesByColor(0)
    , m_forwardAxisColor(AXIS_COLOR_RED)
    , m_upAxisColor(AXIS_COLOR_GREEN)
    , m_limitAngleDegrees(180.0f)
    , m_limitAngleDegreesLeft(180.0f)
    , m_limitAngleDegreesRight(180.0f)
    , m_limitAngleDegreesUp(90.0f)
    , m_limitAngleDegreesDown(90.0f)
    , m_onGain(0.05f)
    , m_offGain(0.05f)
    , m_onLeadIn(1.0f)
    , m_offLeadIn(1.0f)
    , m_rotateAboutAxes(1)
    , m_enabled(1)
    , m_drawDebugInfo(0)
    , m_axisFwdLS(0.0f, 1.0f, 0.0f, 0.0f)
    , m_axisUpLS(0.0f, 0.0f, 1.0f, 0.0f)
    , m_axisSideLS(1.0f, 0.0f, 0.0f, 0.0f)
    , m_currentFwdAxisLS(0.0f, 1.0f, 0.0f, 0.0f)
    , m_currentGain(0.0f)
{
    m_defaultRefTransformMS.setIdentity();
    m_defaultRefTransformLS.setIdentity();
    m_defaultOffsetFwd = 0.0f;
    m_defaultOffsetVert = 0.0f;
    m_customRefTransformMS.setIdentity();
    m_customRefTransformLS.setIdentity();
    m_customOffsetFwd = 0.0f;
    m_customOffsetVert = 0.0f;
    m_currentRefTransformMS.setIdentity();
    m_currentRefTransformLS.setIdentity();
    m_currentOffsetFwd = 0.0f;
    m_currentOffsetVert = 0.0f;
}
}   // namespace f4m_141f777e0

// @f4 0x141f77970
namespace f4m_141f77970 {
extern __m128 DAT_142c4c7e0;
extern __m128 DAT_142c66a90;
extern __m128 DAT_142c68f30;
extern __m128 DAT_143828650;
extern __m128 DAT_143828480;

struct BSLookAtModifierBoneData
{
    uint8_t pad0[0x60];
    hkVector4f m_axisFwdLS;
    hkVector4f m_axisUpLS;
    hkVector4f m_axisSideLS;
    hkVector4f m_currentFwdAxisLS;
    uint8_t pada0[0x10];
    float m_currentGain;
    uint8_t padb4[0xc];
    hkQsTransformf m_defaultRefTransformMS;
    hkQsTransformf m_defaultRefTransformLS;
    float m_defaultOffsetFwd;
    float m_defaultOffsetVert;
    uint8_t pad128[0x8];
    hkQsTransformf m_customRefTransformMS;
    hkQsTransformf m_customRefTransformLS;
    float m_customOffsetFwd;
    float m_customOffsetVert;
    uint8_t pad198[0x8];
    hkQsTransformf m_currentRefTransformMS;
    hkQsTransformf m_currentRefTransformLS;
    float m_currentOffsetFwd;
    float m_currentOffsetVert;
    uint8_t pad208[0x8];
};

static inline void setIdentity(hkQsTransformf& transform)
{
    transform.m_translation.m_quad = _mm_setzero_ps();
    transform.m_rotation.m_vec.m_quad = DAT_143828650;
    transform.m_scale.m_quad = DAT_143828480;
}

BSLookAtModifierBoneData* FUN_141f77970(BSLookAtModifierBoneData* apArg1)
{
    hkVector4f fwd(DAT_142c4c7e0);
    hkVector4f up(DAT_142c66a90);
    hkVector4f side(DAT_142c68f30);

    apArg1->m_axisFwdLS = fwd;
    apArg1->m_axisUpLS = up;
    apArg1->m_axisSideLS = side;
    (&apArg1->m_currentFwdAxisLS)[0] = fwd;
    apArg1->m_currentGain = 0.0f;

    setIdentity(apArg1->m_defaultRefTransformMS);
    setIdentity(apArg1->m_defaultRefTransformLS);
    apArg1->m_defaultOffsetFwd = 0.0f;
    apArg1->m_defaultOffsetVert = 0.0f;

    setIdentity(apArg1->m_customRefTransformMS);
    setIdentity(apArg1->m_customRefTransformLS);
    apArg1->m_customOffsetFwd = 0.0f;
    apArg1->m_customOffsetVert = 0.0f;

    setIdentity(apArg1->m_currentRefTransformMS);
    setIdentity(apArg1->m_currentRefTransformLS);
    apArg1->m_currentOffsetFwd = 0.0f;
    apArg1->m_currentOffsetVert = 0.0f;

    return apArg1;
}
}   // namespace f4m_141f77970

// @f4 0x141f77d50
namespace f4m_141f77d50 {
// (0, 0, 0, 1)
extern const __m128 DAT_143828650;

class hkVector4f
{
public:
    hkVector4f& operator=(const hkVector4f& other)
    {
        m_quad = other.m_quad;
        return *this;
    }

    __m128 m_quad;
};

class hkQuaternionf
{
public:
    void setIdentity() { m_vec.m_quad = DAT_143828650; }

    hkVector4f m_vec;
};

struct BSLookAtModifierBoneData
{
    void Reset();

    short m_index;
    hkVector4f m_fwdAxisLS;
    hkVector4f m_upAxisLS;
    bool m_specifyAxesByColor;
    int8_t m_forwardAxisColor;
    int8_t m_upAxisColor;
    float m_limitAngleDegrees;
    float m_limitAngleDegreesLeft;
    float m_limitAngleDegreesRight;
    float m_limitAngleDegreesUp;
    float m_limitAngleDegreesDown;
    float m_onGain;
    float m_offGain;
    float m_onLeadIn;
    float m_offLeadIn;
    bool m_rotateAboutAxes;
    bool m_enabled;
    bool m_drawDebugInfo;
    hkVector4f m_axisFwdLS;
    hkVector4f m_axisUpLS;
    hkVector4f m_axisSideLS;
    hkVector4f m_currentFwdAxisLS;
    hkQuaternionf m_currentRotMS;
    float m_currentGain;
};

// src: PC_PDB_2019 0x141f77d50
void BSLookAtModifierBoneData::Reset()
{
    m_currentGain = 0.0f;
    m_currentFwdAxisLS = m_axisFwdLS;
    m_currentRotMS.setIdentity();
}
}   // namespace f4m_141f77d50

// @f4 0x141f77f60
namespace f4m_141f77f60 {
struct Object_141f77f60 {
    uint8_t unk00[0xd8];
    void* unkD8;                 
};

bool* FUN_141f77f60(Object_141f77f60* object, bool* out)
{
    *out = object->unkD8 != 0;
    return out;
}
}   // namespace f4m_141f77f60

// @f4 0x141f77f80
namespace f4m_141f77f80 {
class hkpWheelFrictionConstraintData {
public:
    virtual int getType() const;
};

// src: PC_PDB_2019 0x141f77f80
int hkpWheelFrictionConstraintData::getType() const
{
    return 20;
}
}   // namespace f4m_141f77f80

// @f4 0x141f77f90
namespace f4m_141f77f90 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

typedef unsigned char hkBool;

struct hkpWheelFrictionConstraintData;

class hkpConstraintData
{
public:
    struct RuntimeInfo
    {
        uint32_t unknown000;
        uint32_t unknown004;
    };
};

void FUN_141f77f90(const hkpWheelFrictionConstraintData* object, hkBool wantRuntime, hkpConstraintData::RuntimeInfo& infoOut)
{
    infoOut.unknown004 = 0;
    infoOut.unknown000 = (wantRuntime != 0);
}
}   // namespace f4m_141f77f90

// @f4 0x141f77fb0
namespace f4m_141f77fb0 {
struct Object;

struct Object
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

void FUN_1419c83b0(void*, int, void*);

void FUN_141f77fb0(Object* apArg1, void* apArg2)
{
    FUN_1419c83b0(&apArg1->m20, 0xc0, apArg2);
}
}   // namespace f4m_141f77fb0

// @f4 0x141f77fd0
namespace f4m_141f77fd0 {
struct Object_141f77fd0 {
    float x;    
    float y;    
    float z;    
    float w;    
};

struct Result_141f77fd0 {
    uint64_t unk00;          
    uint64_t unk08;          
    uint64_t unk10;          
    uint64_t unk18;          
    uint64_t unk20;          
    uint64_t unk28;          
    Object_141f77fd0 slot0;  
    Object_141f77fd0 slot1;  
    Object_141f77fd0 slot2;  
    Object_141f77fd0 slot3;  
    Object_141f77fd0 slot4;  
    Object_141f77fd0 slot5;  
    Object_141f77fd0 slot6;  
    Object_141f77fd0 slot7;  
};

void FUN_1416540e0(void* dest, void* context, const Object_141f77fd0* value);
void FUN_141654180(void* dest, void* context, void* value);

void FUN_141f77fd0(Result_141f77fd0* result, void* context1, void* context2, void* extra, const Object_141f77fd0* a, const Object_141f77fd0* b)
{
    __m128 crossed;
    __m128 va = _mm_load_ps(&a->x);
    __m128 vb = _mm_load_ps(&b->x);
    __m128 other = _mm_shuffle_ps(va, va, 0xc9);
    other = _mm_mul_ps(other, vb);
    __m128 temp = _mm_shuffle_ps(vb, vb, 0xc9);
    temp = _mm_mul_ps(temp, va);
    temp = _mm_sub_ps(temp, other);
    crossed = _mm_shuffle_ps(temp, temp, 0xc9);

    FUN_1416540e0(&result->slot0, context1, (const Object_141f77fd0*)&crossed);
    FUN_1416540e0(&result->slot1, context1, a);
    FUN_1416540e0(&result->slot2, context1, b);
    FUN_141654180(&result->slot3, context1, extra);
    FUN_1416540e0(&result->slot4, context2, (const Object_141f77fd0*)&crossed);
    FUN_1416540e0(&result->slot5, context2, a);
    FUN_1416540e0(&result->slot6, context2, b);
    FUN_141654180(&result->slot7, context2, extra);
}
}   // namespace f4m_141f77fd0
