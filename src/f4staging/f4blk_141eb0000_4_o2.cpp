// src/f4staging/f4blk_141eb0000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include <intrin.h>
#include <windows.h>

// @f4 0x141eb42e0
namespace f4m_141eb42e0 {
extern "C" {
    extern void* DAT_142e86058[];
    void __fastcall FUN_141f7eec0(void* p, uint32_t id);
    void __fastcall FUN_1414b01e0(void* dst, const char* s);
}

struct _141eb42e0_Arr {
    void* data;
    uint32_t size;
    uint32_t cap;
    _141eb42e0_Arr() : data(0), size(0), cap(0x80000000u) {}
};

struct _141eb42e0_Base {
    void* vtbl;
    uint8_t pad08[8];
    uint8_t nameSlot[0x88];
    _141eb42e0_Base(uint32_t id) { FUN_141f7eec0(this, id); }
};

struct _141eb42e0_Mid : public _141eb42e0_Base {
    _141eb42e0_Mid(uint32_t id) : _141eb42e0_Base(id) {
        vtbl = DAT_142e86058;
    }
};

struct _141eb42e0_Op : public _141eb42e0_Mid {
    _141eb42e0_Arr a1;
    _141eb42e0_Arr a2;

    // Constructs mesh operator with identifier, empty arrays, and operator name.
    // src: reasoned name
    _141eb42e0_Op();
};

_141eb42e0_Op::_141eb42e0_Op() : _141eb42e0_Mid(0x1a) {
    FUN_1414b01e0(nameSlot, "Bone-Space Mesh Mesh Deform Operator (P)");
}
}   // namespace f4m_141eb42e0

// @f4 0x141eb4350
namespace f4m_141eb4350 {
// The engine's memory manager: releases a block of the given size.
class MemoryAllocator_141eb4350 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t size);
};

// A heap block of 256-byte items; the top bit of capacity marks storage that must not be freed.
struct HeapArray_141eb4350 {
    void* items;            // 0x00
    uint32_t size;          // 0x08
    uint32_t capacity;      // 0x0c
};

struct Operator_141eb4350 {
    const void* vtable;     // 0x00
    uint8_t unk08[0x90];
    HeapArray_141eb4350 second;   // 0x98 (size at 0xa0, capacity at 0xa4)
    HeapArray_141eb4350 first;    // 0xa8
};

extern const char DAT_142e86058;
extern uint8_t DAT_14382a4d0[];

void FUN_141f7ef90(Operator_141eb4350* self);

static inline MemoryAllocator_141eb4350* Allocator_141eb4350()
{
    return reinterpret_cast<MemoryAllocator_141eb4350*>(DAT_14382a4d0);
}

static inline void Release_141eb4350(HeapArray_141eb4350* array)
{
    uint32_t capacity = array->capacity;
    array->size = 0;
    if ((int)capacity >= 0)
        Allocator_141eb4350()->unk20(array->items, (capacity & 0x3fffffff) * 256);
    array->items = 0;
    array->capacity = 0x80000000;
}

void FUN_141eb4350(Operator_141eb4350* self)
{
    self->vtable = &DAT_142e86058;
    Release_141eb4350(&self->first);
    Release_141eb4350(&self->second);
    FUN_141f7ef90(self);
}
}   // namespace f4m_141eb4350

// @f4 0x141eb4410
namespace f4m_141eb4410 {
class hclBoneSpaceMeshMeshDeformPOperator;

unsigned int FUN_141eb4410(const hclBoneSpaceMeshMeshDeformPOperator*)
{
    return 1u;
}
}   // namespace f4m_141eb4410

// @f4 0x141eb4420
namespace f4m_141eb4420 {
void FUN_141f7f020(void*, void*);

void* FUN_141eb4420(void* apArg1, void* apArg2)
{
    FUN_141f7f020(apArg1, apArg2);
    return apArg2;
}
}   // namespace f4m_141eb4420

// @f4 0x141eb4440
namespace f4m_141eb4440 {
struct hclBufferUsageRecorder;
// The deformer embedded in the operator.
struct hclBoneSpaceDeformer
{
    uint8_t data[0x40];
};

void FUN_141fb0710(hclBufferUsageRecorder* recorder, uint32_t bufferIndex);
void FUN_141fb0540(hclBufferUsageRecorder* recorder, uint32_t bufferIndex, uint32_t flags);
void FUN_141fb2580(hclBoneSpaceDeformer* deformer, hclBufferUsageRecorder* recorder, uint32_t bufferIndex,
                   uint32_t flags);

// Cloth operator that deforms one mesh by another in bone space (hclBoneSpaceMeshMeshDeformPOperator).
struct hclBoneSpaceMeshMeshDeformPOperator
{
    uint8_t header[0x20];
    uint32_t inputBufferIndex;   // 0x20
    uint32_t outputBufferIndex;  // 0x24
    uint8_t pad28[0x18];
    hclBoneSpaceDeformer boneSpaceDeformer;  // 0x40

    void FUN_141eb4440(hclBufferUsageRecorder* recorder);
};

// Records which buffers the operator reads and writes.
void hclBoneSpaceMeshMeshDeformPOperator::FUN_141eb4440(hclBufferUsageRecorder* recorder)
{
    FUN_141fb0710(recorder, inputBufferIndex);
    FUN_141fb0540(recorder, inputBufferIndex, 0);
    FUN_141fb2580(&boneSpaceDeformer, recorder, outputBufferIndex, 0);
}
}   // namespace f4m_141eb4440

// @f4 0x141eb4490
namespace f4m_141eb4490 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

// The TLS slot of the per-thread hkMonitorStream.
extern unsigned long DAT_145b02f18;

struct hkMonitorStreamTimerCommand {
    const char* m_commandAndMonitor;
    unsigned int m_time0;
    unsigned int m_time1;

    void setTime() { m_time0 = static_cast<unsigned int>(__rdtsc()); }
};

class hkMonitorStream {
public:
    static hkMonitorStream& getInstance() { return *static_cast<hkMonitorStream*>(TlsGetValue(DAT_145b02f18)); }

    void timerCommand(const char* command) {
        if (m_end < m_capacityMinus16) {
            hkMonitorStreamTimerCommand* h = reinterpret_cast<hkMonitorStreamTimerCommand*>(m_end);
            h->m_commandAndMonitor = command;
            h->setTime();
            m_end = reinterpret_cast<char*>(h + 1);
        }
    }

    char* m_start;
    char* m_end;
    char* m_capacity;
    char* m_capacityMinus16;
};

template <class T, class Allocator>
class hkArray {
public:
    int getSize() const { return m_size; }
    const T* begin() const { return m_data; }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct hkContainerHeapAllocator {};

class hclVectorBuffer {
public:
    enum {
        FLAG_ALIGNED = 0x1
    };

    void* m_bufferStart;
    int m_bufferStride;
    int m_unknown0C;
    unsigned char m_flags;
};

class hkReferencedObject {
public:
    virtual ~hkReferencedObject();

    unsigned int m_memSizeAndRefCount;
};

class hclBuffer : public hkReferencedObject {
public:
    hclVectorBuffer m_positions;
};

struct hclBoneSpaceDeformer {
    struct LocalBlockP {};
    struct LocalBlockUnpackedP {};
};

namespace hclNSBoneSpaceDeformer {
struct PackedBlockData {};
struct UnpackedBlockData {};
struct FloatComponent {};
struct SIMDComponent {};
struct IgnoreComponent {};
} // namespace hclNSBoneSpaceDeformer

class hclBoneSpaceMeshMeshDeformOperator {
public:
    virtual ~hclBoneSpaceMeshMeshDeformOperator();

protected:
    template <class LOCAL_BLOCK, class BLOCK_DATA, class P_COMPONENT, class N_COMPONENT, class T_COMPONENT, class B_COMPONENT>
    void _executeCpu(const LOCAL_BLOCK* localBlocks, const hclBuffer& inputMesh, const hclBuffer& bufferOut) const;

    void* pUnknown08;
    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
    void* pUnknown28;
    void* pUnknown30;
    void* pUnknown38;
    void* pUnknown40;
    void* pUnknown48;
    void* pUnknown50;
    void* pUnknown58;
    void* pUnknown60;
    void* pUnknown68;
    void* pUnknown70;
    void* pUnknown78;
    void* pUnknown80;
    void* pUnknown88;
    void* pUnknown90;
};

class hclBoneSpaceMeshMeshDeformPOperator : public hclBoneSpaceMeshMeshDeformOperator {
public:
    void executeCpu(const hclBuffer& inputMesh, const hclBuffer& bufferOut) const;

    hkArray<hclBoneSpaceDeformer::LocalBlockP, hkContainerHeapAllocator> m_localPs;
    hkArray<hclBoneSpaceDeformer::LocalBlockUnpackedP, hkContainerHeapAllocator> m_localUnpackedPs;
};

// src: PC_PDB_2019 0x141eb4490
void hclBoneSpaceMeshMeshDeformPOperator::executeCpu(const hclBuffer& inputMesh, const hclBuffer& bufferOut) const {
    using namespace hclNSBoneSpaceDeformer;

    hkMonitorStream& mStream = hkMonitorStream::getInstance();
    mStream.timerCommand("TtBone-Space Mesh Mesh Deform (P)");

    if (m_localPs.getSize() > 0) {
        if (bufferOut.m_positions.m_flags & hclVectorBuffer::FLAG_ALIGNED) {
            _executeCpu<hclBoneSpaceDeformer::LocalBlockP, PackedBlockData, SIMDComponent, IgnoreComponent, IgnoreComponent,
                        IgnoreComponent>(m_localPs.begin(), inputMesh, bufferOut);
        } else {
            _executeCpu<hclBoneSpaceDeformer::LocalBlockP, PackedBlockData, FloatComponent, IgnoreComponent, IgnoreComponent,
                        IgnoreComponent>(m_localPs.begin(), inputMesh, bufferOut);
        }
    } else {
        if (bufferOut.m_positions.m_flags & hclVectorBuffer::FLAG_ALIGNED) {
            _executeCpu<hclBoneSpaceDeformer::LocalBlockUnpackedP, UnpackedBlockData, SIMDComponent, IgnoreComponent,
                        IgnoreComponent, IgnoreComponent>(m_localUnpackedPs.begin(), inputMesh, bufferOut);
        } else {
            _executeCpu<hclBoneSpaceDeformer::LocalBlockUnpackedP, UnpackedBlockData, FloatComponent, IgnoreComponent,
                        IgnoreComponent, IgnoreComponent>(m_localUnpackedPs.begin(), inputMesh, bufferOut);
        }
    }

    mStream.timerCommand("Et");
}
}   // namespace f4m_141eb4490

// @f4 0x141eb4c50
namespace f4m_141eb4c50 {
extern "C" {
    extern void* DAT_142e85ca8[];
    void __fastcall FUN_141f7eec0(void* p, uint32_t id);
    void __fastcall FUN_1414b01e0(void* dst, const char* s);
}

struct _141eb4c50_Arr {
    void* data;
    uint32_t size;
    uint32_t cap;
    _141eb4c50_Arr() : data(0), size(0), cap(0x80000000u) {}
};

struct _141eb4c50_Base {
    void* vtbl;
    uint8_t pad08[8];
    uint8_t nameSlot[0x88];
    _141eb4c50_Base(uint32_t id) { FUN_141f7eec0(this, id); }
};

struct _141eb4c50_Mid : public _141eb4c50_Base {
    _141eb4c50_Mid(uint32_t id) : _141eb4c50_Base(id) {
        vtbl = DAT_142e85ca8;
    }
};

struct _141eb4c50_Op : public _141eb4c50_Mid {
    _141eb4c50_Arr a1;
    _141eb4c50_Arr a2;

    // Constructs mesh operator with identifier, empty arrays, and operator name.
    // src: reasoned name
    _141eb4c50_Op();
};

_141eb4c50_Op::_141eb4c50_Op() : _141eb4c50_Mid(0x1b) {
    FUN_1414b01e0(nameSlot, "Bone-Space Mesh Mesh Deform Operator (PN)");
}
}   // namespace f4m_141eb4c50

// @f4 0x141eb4cc0
namespace f4m_141eb4cc0 {
struct Operator_141eb4350;

// The engine's memory manager: releases a block of the given size.
class MemoryAllocator_141eb4cc0 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t size);
};

// A heap block of items; the top bit of capacity marks storage that must not be freed.
struct HeapArray_141eb4cc0 {
    void* items;            // 0x00
    uint32_t size;          // 0x08
    uint32_t capacity;      // 0x0c
};

struct Operator_141eb4cc0 {
    const void* vtable;     // 0x00
    uint8_t unk08[0x90];
    HeapArray_141eb4cc0 second;   // 0x98
    HeapArray_141eb4cc0 first;    // 0xa8
};

extern const char DAT_142e85ca8;
extern uint8_t DAT_14382a4d0[];
void FUN_141f7ef90(Operator_141eb4350*);

static inline MemoryAllocator_141eb4cc0* Allocator_141eb4cc0()
{
    return reinterpret_cast<MemoryAllocator_141eb4cc0*>(DAT_14382a4d0);
}

static inline void Release_141eb4cc0(HeapArray_141eb4cc0* array, uint32_t stride)
{
    uint32_t capacity = array->capacity;
    array->size = 0;
    if ((int)capacity >= 0)
        Allocator_141eb4cc0()->unk20(array->items, (capacity & 0x3fffffff) * stride);
    array->items = 0;
    array->capacity = 0x80000000;
}

void FUN_141eb4cc0(Operator_141eb4cc0* self)
{
    self->vtable = &DAT_142e85ca8;
    Release_141eb4cc0(&self->first, 512);
    Release_141eb4cc0(&self->second, 384);
    FUN_141f7ef90((Operator_141eb4350*)self);
}
}   // namespace f4m_141eb4cc0

// @f4 0x141eb4d80
namespace f4m_141eb4d80 {
class hclBoneSpaceMeshMeshDeformPNOperator;

unsigned int FUN_141eb4d80(const hclBoneSpaceMeshMeshDeformPNOperator*)
{
    return 0x1u;
}
}   // namespace f4m_141eb4d80

// @f4 0x141eb4d90
namespace f4m_141eb4d90 {
void FUN_141f7f020(void*, void*);

void* FUN_141eb4d90(void* apArg1, void* apArg2)
{
    FUN_141f7f020(apArg1, apArg2);
    return apArg2;
}
}   // namespace f4m_141eb4d90

// @f4 0x141eb4db0
namespace f4m_141eb4db0 {
struct Object;

struct Member40_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x20];
	unsigned int u20;
	unsigned int u24;
	char pad28[0x18];
	Member40_Object k40;
};

void FUN_141fb0710(unsigned __int64, unsigned int);
void FUN_141fb0540(unsigned __int64, unsigned int, unsigned int);
void FUN_141fb2580(void*, unsigned __int64, unsigned int, unsigned int);

void FUN_141eb4db0(Object* apThis, unsigned __int64 auiArg1)
{
	FUN_141fb0710(auiArg1, apThis->u20);
	FUN_141fb0540(auiArg1, apThis->u20, 0);
	FUN_141fb2580(&apThis->k40, auiArg1, apThis->u24, 0);
	FUN_141fb2580(&apThis->k40, auiArg1, apThis->u24, 1);
}
}   // namespace f4m_141eb4db0

// @f4 0x141eb4e20
namespace f4m_141eb4e20 {
extern "C" DWORD DAT_145b02f18;
extern "C" const char DAT_142c630d0[];

struct TimerEntry
{
    const char* m_name;
    unsigned int m_time;
    unsigned int m_pad;
};

struct TimerBuffer
{
    char m_pad0[8];
    TimerEntry* m_current;
    char m_pad1[8];
    TimerEntry* m_end;
};

static __forceinline void timer_begin(TimerBuffer* tls, const char* name)
{
    TimerEntry*& current = tls->m_current;
    if (current < tls->m_end)
    {
        current->m_name = name;
        unsigned long long stamp = __rdtsc();
        current->m_time = (unsigned int)stamp;
        current = current + 1;
    }
}

namespace hclBoneSpaceDeformer
{
    struct LocalBlockPN;
    struct LocalBlockUnpackedPN;
}

namespace hclNSBoneSpaceDeformer
{
    struct PackedBlockData;
    struct UnpackedBlockData;
    struct FloatComponent;
    struct SIMDComponent;
    struct IgnoreComponent;
}

class hclBuffer;

class hclBoneSpaceMeshMeshDeformOperator
{
    char m_baseData[152];

protected:
    template <class A, class B, class C, class D, class E, class F>
    void _executeCpu(A const*, hclBuffer const&, hclBuffer const&) const;
};

template <class T>
struct BlockArray
{
    T* m_data;
    int m_size;
    int m_capacity;
};

class hclBuffer
{
    char m_data[272];
};

class hclBoneSpaceMeshMeshDeformPNOperator : public hclBoneSpaceMeshMeshDeformOperator
{
public:
    BlockArray<hclBoneSpaceDeformer::LocalBlockPN> m_localPNs;
    BlockArray<hclBoneSpaceDeformer::LocalBlockUnpackedPN> m_localUnpackedPNs;

    void executeCpu(hclBuffer const& inputMesh, hclBuffer const& bufferOut) const;
};

// src: PC_PDB_2019 0x141eb4e20
void hclBoneSpaceMeshMeshDeformPNOperator::executeCpu(hclBuffer const& inputMesh, hclBuffer const& bufferOut) const
{
    TimerBuffer* __restrict tls = (TimerBuffer*)TlsGetValue(DAT_145b02f18);
    timer_begin(tls, "TtBone-Space Mesh Mesh Deform (PN)");

    int component = ((const char*)&bufferOut)[0x20];
    component &= 1;
    int normal = ((const char*)&bufferOut)[0x48];
    normal &= 1;
    component = (component << 4) + normal;

    if (m_localPNs.m_size > 0)
    {
        switch (component)
        {
        default:
            this->_executeCpu<hclBoneSpaceDeformer::LocalBlockPN,
                        hclNSBoneSpaceDeformer::PackedBlockData,
                        hclNSBoneSpaceDeformer::FloatComponent,
                        hclNSBoneSpaceDeformer::FloatComponent,
                        hclNSBoneSpaceDeformer::IgnoreComponent,
                        hclNSBoneSpaceDeformer::IgnoreComponent>(
                m_localPNs.m_data, inputMesh, bufferOut);
            break;
        case 0x10:
            this->_executeCpu<hclBoneSpaceDeformer::LocalBlockPN,
                        hclNSBoneSpaceDeformer::PackedBlockData,
                        hclNSBoneSpaceDeformer::SIMDComponent,
                        hclNSBoneSpaceDeformer::FloatComponent,
                        hclNSBoneSpaceDeformer::IgnoreComponent,
                        hclNSBoneSpaceDeformer::IgnoreComponent>(
                m_localPNs.m_data, inputMesh, bufferOut);
            break;
        case 0x11:
            this->_executeCpu<hclBoneSpaceDeformer::LocalBlockPN,
                        hclNSBoneSpaceDeformer::PackedBlockData,
                        hclNSBoneSpaceDeformer::SIMDComponent,
                        hclNSBoneSpaceDeformer::SIMDComponent,
                        hclNSBoneSpaceDeformer::IgnoreComponent,
                        hclNSBoneSpaceDeformer::IgnoreComponent>(
                m_localPNs.m_data, inputMesh, bufferOut);
            break;
        }
    }
    else
    {
        switch (component)
        {
        default:
            this->_executeCpu<hclBoneSpaceDeformer::LocalBlockUnpackedPN,
                        hclNSBoneSpaceDeformer::UnpackedBlockData,
                        hclNSBoneSpaceDeformer::FloatComponent,
                        hclNSBoneSpaceDeformer::FloatComponent,
                        hclNSBoneSpaceDeformer::IgnoreComponent,
                        hclNSBoneSpaceDeformer::IgnoreComponent>(
                m_localUnpackedPNs.m_data, inputMesh, bufferOut);
            break;
        case 0x10:
            this->_executeCpu<hclBoneSpaceDeformer::LocalBlockUnpackedPN,
                        hclNSBoneSpaceDeformer::UnpackedBlockData,
                        hclNSBoneSpaceDeformer::SIMDComponent,
                        hclNSBoneSpaceDeformer::FloatComponent,
                        hclNSBoneSpaceDeformer::IgnoreComponent,
                        hclNSBoneSpaceDeformer::IgnoreComponent>(
                m_localUnpackedPNs.m_data, inputMesh, bufferOut);
            break;
        case 0x11:
            this->_executeCpu<hclBoneSpaceDeformer::LocalBlockUnpackedPN,
                        hclNSBoneSpaceDeformer::UnpackedBlockData,
                        hclNSBoneSpaceDeformer::SIMDComponent,
                        hclNSBoneSpaceDeformer::SIMDComponent,
                        hclNSBoneSpaceDeformer::IgnoreComponent,
                        hclNSBoneSpaceDeformer::IgnoreComponent>(
                m_localUnpackedPNs.m_data, inputMesh, bufferOut);
            break;
        }
    }

    timer_begin(tls, DAT_142c630d0);
}
}   // namespace f4m_141eb4e20
