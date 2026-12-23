// src/f4staging/f4blk_140250000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <vector>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>
#include <xmmintrin.h>

// @f4 0x140252030
#pragma push_macro("MemoryManager_1402522d0")
namespace f4m_140252030 {
// addr: 0x1402522d0
// src: Fallout allocator wrapper (PC_PDB_2019 0x1402522d0)

namespace std { __declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc(); }

#define MemoryManager_1402522d0 MemoryManager
class MemoryManager_1402522d0
{
protected:
    static void UpdateInitState(char* a, unsigned int* b);
public:
    void* Allocate(unsigned __int64 size, unsigned int align, bool aligned);
    static void* Alloc_1402522d0(unsigned __int64 count);
};

extern unsigned int DAT_1438cce00;
extern MemoryManager_1402522d0 DAT_1438cc980;

struct Elem24_1402522d0 { char b[24]; };

extern unsigned int DAT_1438cce00;
void* MemoryManager_1402522d0::Alloc_1402522d0(unsigned __int64 count)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_1402522d0::UpdateInitState((char*)&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980.Allocate(count * 24, 0, false);
}

Elem24_1402522d0* FUN_140252030(void* self, unsigned __int64 count)
{
    void* p = 0;
    if (count != 0)
    {
        if (count > 0xaaaaaaaaaaaaaaaULL || (p = MemoryManager_1402522d0::Alloc_1402522d0(count)) == 0)
            std::_Xbad_alloc();
    }
    return (Elem24_1402522d0*)p;
}
}   // namespace f4m_140252030
#pragma pop_macro("MemoryManager_1402522d0")

// @f4 0x1402520a0
#pragma push_macro("MemoryManager_140251e00")
namespace f4m_1402520a0 {
// addr: 0x140251e00
// src: Fallout allocator wrapper (PC_PDB_2019 0x140251e00)

namespace std { __declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc(); }

#define MemoryManager_140251e00 MemoryManager
class MemoryManager_140251e00
{
protected:
    static void UpdateInitState(char* a, unsigned int* b);
public:
    void* Allocate(unsigned __int64 size, unsigned int align, bool aligned);
    static void* Alloc_140251e00(unsigned __int64 count);
};

extern unsigned int DAT_1438cce00;
extern MemoryManager_140251e00 DAT_1438cc980;

struct Elem32_140251e00 { char b[32]; };

void* MemoryManager_140251e00::Alloc_140251e00(unsigned __int64 count)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_140251e00::UpdateInitState((char*)&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980.Allocate(count * 32, 0, false);
}

Elem32_140251e00* FUN_1402520a0(void* self, unsigned __int64 count)
{
    void* p = 0;
    if (count != 0)
    {
        if (count > 0x7ffffffffffffffULL || (p = MemoryManager_140251e00::Alloc_140251e00(count)) == 0)
            std::_Xbad_alloc();
    }
    return (Elem32_140251e00*)p;
}
}   // namespace f4m_1402520a0
#pragma pop_macro("MemoryManager_140251e00")

// @f4 0x140252110
namespace f4m_140252110 {
extern char     DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

class MemoryManager
{
public:
	static MemoryManager& GetSingleton() throw()
	{
		if (DAT_1438cce00 != 2)
			UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
		return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
	}
	void* Allocate(uint64_t a_size, uint32_t a_alignment, bool a_aligned) throw();

protected:
	static void UpdateInitState(char* a_instance, uint32_t* a_state) throw();
};

namespace std { __declspec(dllimport) __declspec(noreturn) void _Xbad_alloc(); }

// src: PC_PDB_2019 0x140252110 - std::allocator<_Func_impl<lambda,...>>::allocate (24-byte function object)
struct FuncImplStorage { uint64_t raw[3]; };

struct FuncImplAllocator
{
	FuncImplStorage* FUN_140252110(size_t count);
};

FuncImplStorage* FuncImplAllocator::FUN_140252110(size_t count)
{
	void* ptr = 0;
	if (count == 0)
		;
	else if (static_cast<size_t>(-1) / sizeof(FuncImplStorage) < count || (ptr = MemoryManager::GetSingleton().Allocate(count * sizeof(FuncImplStorage), 0, false)) == 0)
		std::_Xbad_alloc();
	return static_cast<FuncImplStorage*>(ptr);
}
}   // namespace f4m_140252110

// @f4 0x140252180
namespace f4m_140252180 {
// FUN_140252180: allocates room for a_count 48-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager DAT_1438cc980;  // the heap
extern int32_t DAT_1438cce00;        // the heap start-up state: 2 once it is ready
void FUN_141b0f450(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item_140252180 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate_140252180(size_t a_size)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980.Allocate(a_size, 0, false);
}

// The allocator object; this function does not use it.
struct Allocator_140252180 {
    Item_140252180* FUN_140252180(size_t a_count);
};

Item_140252180* Allocator_140252180::FUN_140252180(size_t a_count)
{
    void* block = 0;
    if (a_count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item_140252180) < a_count ||
               (block = HeapAllocate_140252180(a_count * sizeof(Item_140252180))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item_140252180*>(block);
}
}   // namespace f4m_140252180

// @f4 0x1402521f0
#pragma push_macro("MemoryManager_140251e00")
namespace f4m_1402521f0 {
// addr: 0x140251e00
// src: Fallout allocator wrapper (PC_PDB_2019 0x140251e00)

namespace std { __declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc(); }

#define MemoryManager_140251e00 MemoryManager
class MemoryManager_140251e00
{
protected:
    static void UpdateInitState(char* a, unsigned int* b);
public:
    void* Allocate(unsigned __int64 size, unsigned int align, bool aligned);
    static void* Alloc_140251e00(unsigned __int64 count);
};

extern unsigned int DAT_1438cce00;
extern MemoryManager_140251e00 DAT_1438cc980;

struct Elem32_140251e00 { char b[32]; };

void* MemoryManager_140251e00::Alloc_140251e00(unsigned __int64 count)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_140251e00::UpdateInitState((char*)&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980.Allocate(count * 32, 0, false);
}

Elem32_140251e00* FUN_1402521f0(void* self, unsigned __int64 count)
{
    void* p = 0;
    if (count != 0)
    {
        if (count > 0x7ffffffffffffffULL || (p = MemoryManager_140251e00::Alloc_140251e00(count)) == 0)
            std::_Xbad_alloc();
    }
    return (Elem32_140251e00*)p;
}
}   // namespace f4m_1402521f0
#pragma pop_macro("MemoryManager_140251e00")

// @f4 0x140252260
#pragma push_macro("MemoryManager_140252260")
namespace f4m_140252260 {
// addr: 0x140252260
// src: Fallout allocator wrapper (PC_PDB_2019 0x140252260)

namespace std { __declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc(); }

#define MemoryManager_140252260 MemoryManager
class MemoryManager_140252260
{
protected:
    static void UpdateInitState(char* a, unsigned int* b);
public:
    void* Allocate(unsigned __int64 size, unsigned int align, bool aligned);
    static void* Alloc_140252260(unsigned __int64 count);
};

extern unsigned int DAT_1438cce00;
extern MemoryManager_140252260 DAT_1438cc980;

struct Elem16_140252260 { char b[16]; };

void* MemoryManager_140252260::Alloc_140252260(unsigned __int64 count)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_140252260::UpdateInitState((char*)&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980.Allocate(count * 16, 0, false);
}

Elem16_140252260* FUN_140252260(void* self, unsigned __int64 count)
{
    void* p = 0;
    if (count != 0)
    {
        if (count > 0xfffffffffffffffULL || (p = MemoryManager_140252260::Alloc_140252260(count)) == 0)
            std::_Xbad_alloc();
    }
    return (Elem16_140252260*)p;
}
}   // namespace f4m_140252260
#pragma pop_macro("MemoryManager_140252260")

// @f4 0x1402522d0
#pragma push_macro("MemoryManager_1402522d0")
namespace f4m_1402522d0 {
// addr: 0x1402522d0
// src: Fallout allocator wrapper (PC_PDB_2019 0x1402522d0)

namespace std { __declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc(); }

#define MemoryManager_1402522d0 MemoryManager
class MemoryManager_1402522d0
{
protected:
    static void UpdateInitState(char* a, unsigned int* b);
public:
    void* Allocate(unsigned __int64 size, unsigned int align, bool aligned);
    static void* Alloc_1402522d0(unsigned __int64 count);
};

extern unsigned int DAT_1438cce00;
extern MemoryManager_1402522d0 DAT_1438cc980;

struct Elem24_1402522d0 { char b[24]; };

extern unsigned int DAT_1438cce00;
void* MemoryManager_1402522d0::Alloc_1402522d0(unsigned __int64 count)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_1402522d0::UpdateInitState((char*)&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980.Allocate(count * 24, 0, false);
}

Elem24_1402522d0* FUN_1402522d0(void* self, unsigned __int64 count)
{
    void* p = 0;
    if (count != 0)
    {
        if (count > 0xaaaaaaaaaaaaaaaULL || (p = MemoryManager_1402522d0::Alloc_1402522d0(count)) == 0)
            std::_Xbad_alloc();
    }
    return (Elem24_1402522d0*)p;
}
}   // namespace f4m_1402522d0
#pragma pop_macro("MemoryManager_1402522d0")

// @f4 0x1402528d0
namespace f4m_1402528d0 {
// Returns the read position of a paged buffer: at the end of the current page, the start of the next page when
// there is one; otherwise the current position with its owner.

struct Page
{
    unsigned char data[0x100];
    Page* next;
};

struct Position
{
    Position(unsigned char* where, void* owner) : where(where), owner(owner) {}

    unsigned char* where;
    void* owner;
};

class PagedBuffer
{
public:
    unsigned char* StartPosition() const
    {
        unsigned char* where = start;
        if (page && where >= page->data + 0x100 && page->next)
            where = page->next->data;
        return where;
    }

    Position FUN_1402528d0() const;

    unsigned char unknown000[8];
    void* owner;
    unsigned char unknown010[8];
    Page* page;
    unsigned char unknown020[8];
    unsigned char* start;
    unsigned char* current;
};

Position PagedBuffer::FUN_1402528d0() const
{
    return current == start ? Position(StartPosition(), 0) : Position(owner ? current : 0, owner);
}
}   // namespace f4m_1402528d0

// @f4 0x140252940
namespace f4m_140252940 {
// Returns the read position of a paged buffer: at the end of the current page, the start of the next page when
// there is one; otherwise the current position with its owner.

struct Page
{
    unsigned char data[0x100];
    Page* next;
};

struct Position
{
    Position(unsigned char* where, void* owner) : where(where), owner(owner) {}

    unsigned char* where;
    void* owner;
};

class PagedBuffer
{
public:
    unsigned char* StartPosition() const
    {
        unsigned char* where = start;
        if (page && where >= page->data + 0x100 && page->next)
            where = page->next->data;
        return where;
    }

    Position FUN_140252940() const;

    unsigned char unknown000[8];
    void* owner;
    unsigned char unknown010[8];
    Page* page;
    unsigned char unknown020[8];
    unsigned char* start;
    unsigned char* current;
};

Position PagedBuffer::FUN_140252940() const
{
    return current == start ? Position(StartPosition(), 0) : Position(owner ? current : 0, owner);
}
}   // namespace f4m_140252940

// @f4 0x1402529b0
namespace f4m_1402529b0 {
// addr: 0x1402529b0
// src: Fallout object arena iterator begin (PC_PDB_2019 0x1402529b0)

struct ArenaPage_1402529b0 {
    uint8_t data[0x180];
    ArenaPage_1402529b0* pNext;
};

struct ArenaIterator_1402529b0 {
    void* pos;
    void* page;
    ArenaIterator_1402529b0(void* a_pos, void* a_page) : pos(a_pos), page(a_page) {}
    ArenaIterator_1402529b0(const ArenaIterator_1402529b0& a_rhs) : pos(a_rhs.pos), page(a_rhs.page) {}
};

struct Arena_1402529b0 {
    void* pad0;
    void* pHead;
    void* pad10;
    ArenaPage_1402529b0* pTail;
    void* pad20;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned int Size;

    char* GetAddPos()
    {
        char* pos = pCurrAddPos;
        if (pTail && pos >= (char*)&pTail->pNext && pTail->pNext)
            pos = (char*)pTail->pNext;
        return pos;
    }

    ArenaIterator_1402529b0 FUN_1402529b0();
};

ArenaIterator_1402529b0 Arena_1402529b0::FUN_1402529b0()
{
    return pCurrHeadPos == pCurrAddPos ? ArenaIterator_1402529b0(GetAddPos(), 0) : ArenaIterator_1402529b0(pHead ? pCurrHeadPos : 0, pHead);
}
}   // namespace f4m_1402529b0

// @f4 0x140252a20
namespace f4m_140252a20 {
// addr: 0x140252a20
// src: Fallout object arena iterator begin (PC_PDB_2019 0x140252a20)

struct ArenaPage_140252a20 {
    uint8_t data[0x80];
    ArenaPage_140252a20* pNext;
};

struct ArenaIterator_140252a20 {
    void* pos;
    void* page;
    ArenaIterator_140252a20(void* a_pos, void* a_page) : pos(a_pos), page(a_page) {}
    ArenaIterator_140252a20(const ArenaIterator_140252a20& a_rhs) : pos(a_rhs.pos), page(a_rhs.page) {}
};

struct Arena_140252a20 {
    void* pad0;
    void* pHead;
    void* pad10;
    ArenaPage_140252a20* pTail;
    void* pad20;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned int Size;

    char* GetAddPos()
    {
        char* pos = pCurrAddPos;
        if (pTail && pos >= (char*)&pTail->pNext && pTail->pNext)
            pos = (char*)pTail->pNext;
        return pos;
    }

    ArenaIterator_140252a20 FUN_140252a20();
};

ArenaIterator_140252a20 Arena_140252a20::FUN_140252a20()
{
    return pCurrHeadPos == pCurrAddPos ? ArenaIterator_140252a20(GetAddPos(), 0) : ArenaIterator_140252a20(pHead ? pCurrHeadPos : 0, pHead);
}
}   // namespace f4m_140252a20

// @f4 0x140252aa0
namespace f4m_140252aa0 {
class hknpBody;
class hknpCollisionFilter;
class hknpCollisionQueryDispatcherBase;
class hknpShape;
class hknpShapeKeyMask;
class hknpShapeTagCodec;

struct hknpCollisionQueryContext
{
    const hknpCollisionQueryDispatcherBase* m_dispatcher;
    const hknpShapeTagCodec* m_shapeTagCodec;
};

struct hknpMaterialIdBaseDiscriminant;
typedef hkHandle<hkUint16, 0xffff, hknpMaterialIdBaseDiscriminant> hknpMaterialId;
typedef hkUint32 hknpShapeKey;

struct hknpQueryFilterData
{
    hknpQueryFilterData() : m_materialId(hknpMaterialId::invalid()), m_collisionFilterInfo(0), m_userData(0) {}

    hknpMaterialId m_materialId;
    hkPadSpu<hkUint32> m_collisionFilterInfo;
    hkPadSpu<hkUlong> m_userData;
};

struct hknpCollisionQuery
{
    hkPadSpu<const hknpCollisionFilter*> m_filter;
    hknpQueryFilterData m_filterData;
    hkPadSpu<hkUint8> m_levelOfDetail;
};

struct hkcdRay
{
    hkVector4f m_origin;
    hkVector4f m_direction;
    hkVector4f m_inverseDirection;
};

struct hknpShapeCastQuery : hknpCollisionQuery
{
    hkPadSpu<const hknpShape*> m_shape;
    hkcdRay m_ray;
    hkPadSpu<hkReal> m_accuracy;
    hkPadSpu<hkReal> m_startTolerance;
    hkPadSpu<hkReal> m_hitTolerance;
    hkPadSpu<const hknpBody*> m_body;
};

struct hknpShapeKeyPath
{
    hknpShapeKeyPath() : m_key(0xffffffff), m_numBits(0) {}

    hknpShapeKey m_key;
    int m_numBits;
};

struct hknpShapeQueryInfo
{
    hknpShapeQueryInfo() : m_shapeToWorld(0)
    {
        m_body = 0;
        m_rootShape = 0;
        m_parentShape = 0;
        m_shapeKeyMask = 0;
        m_shapeScale.setAll(1.0f);
        m_shapeScaleOffset.setZero();
        m_shapeIsScaled = false;
        m_shapeScaleMode = 0;
        m_shapeConvexRadius = 0.0f;
    }

    hkPadSpu<const hknpBody*> m_body;
    hkPadSpu<const hknpShape*> m_rootShape;
    hkPadSpu<const hknpShape*> m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    hkPadSpu<const hkTransformf*> m_shapeToWorld;
    hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
    hkPadSpu<hkReal> m_shapeConvexRadius;
    hkPadSpu<hkBool32> m_shapeIsScaled;
    hkPadSpu<hkUint32> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;
};

namespace hknpCollisionQueryType
{
enum Enum { SHAPE_CAST = 2 };
}

class hknpShapeTagCodec : public hkReferencedObject
{
public:
    virtual void overrideInitialFilterData(hknpCollisionQueryType::Enum queryType, const hknpBody* body,
                                           const hknpShape* shape, hknpQueryFilterData* filterData) const;
};

class hknpCollisionQueryCollector : public hkBaseObject
{
public:
    void setEarlyOutThreshold(hkSimdFloat32Parameter maxFraction)
    {
        m_earlyOutThreshold.setMin(m_earlyOutThreshold, maxFraction);
    }

protected:
    hkUint32 m_hints;
    hkSimdFloat32 m_earlyOutThreshold;
};

class hknpCollisionQueryDispatcherBase
{
public:
    void castShape(hknpCollisionQueryContext* context, const hknpShapeCastQuery& query,
                   const hknpShapeQueryInfo& queryInfo, const hknpShape* targetShape,
                   const hknpQueryFilterData& targetFilterData, const hknpShapeQueryInfo& targetInfo,
                   const hkTransformf& queryToTarget, bool queryAndTargetSwapped,
                   hknpCollisionQueryCollector* collector, hknpCollisionQueryCollector* startCollector) const;
};

class hknpShapeQueryInterface
{
public:
    static void castShape(hknpCollisionQueryContext* context, const hknpShapeCastQuery& query,
                          const hkRotationf& queryRotation, const hknpShape& targetShape,
                          const hkTransformf& targetTransform, hknpCollisionQueryCollector* collector,
                          hknpCollisionQueryCollector* startCollector);
};

extern unsigned long DAT_145b02f18;  // Monitor stream TLS slot.
extern const char DAT_142c630d0[];  // Timer end marker.

class hkMonitorStream
{
public:
    static hkMonitorStream& getInstance()
    {
        return *static_cast<hkMonitorStream*>(TlsGetValue(DAT_145b02f18));
    }

    void addTimerCommand(const char* command)
    {
        if (m_end < m_capacityMinus16)
        {
            TimerCommand* timer = m_end;
            timer->m_command = command;
            timer->m_time0 = static_cast<hkUint32>(__rdtsc());
            m_end = timer + 1;
        }
    }

private:
    struct TimerCommand
    {
        const char* m_command;
        hkUint32 m_time0;
        hkUint32 m_time1;
    };

    char* m_start;
    TimerCommand* m_end;
    char* m_capacity;
    TimerCommand* m_capacityMinus16;
};

// src: PC_PDB_2019 0x140252aa0
void hknpShapeQueryInterface::castShape(hknpCollisionQueryContext* context, const hknpShapeCastQuery& query,
                                       const hkRotationf& queryRotation, const hknpShape& targetShape,
                                       const hkTransformf& targetTransform, hknpCollisionQueryCollector* collector,
                                       hknpCollisionQueryCollector* startCollector)
{
    hkMonitorStream& monitor = hkMonitorStream::getInstance();
    monitor.addTimerCommand("TtCastShape");

    hkTransformf queryTransform;
    const hkVector4f& origin = query.m_ray.m_origin;
    const hkRotationf& targetRotation = targetTransform.getRotation();
    hkVector4f& worldOrigin = queryTransform.getTranslation();
    worldOrigin.setMul(targetRotation.getColumn<0>(), origin.getComponent<0>());
    worldOrigin.addMul(targetRotation.getColumn<1>(), origin.getComponent<1>());
    worldOrigin.addMul(targetRotation.getColumn<2>(), origin.getComponent<2>());
    worldOrigin.add(targetTransform.getTranslation());
    queryTransform.setRotation(queryRotation);
    hknpShapeQueryInfo queryInfo;
    queryInfo.m_shapeToWorld = &queryTransform;

    hknpQueryFilterData targetFilterData;
    if (context->m_shapeTagCodec)
    {
        context->m_shapeTagCodec->overrideInitialFilterData(hknpCollisionQueryType::SHAPE_CAST, 0, &targetShape,
                                                           &targetFilterData);
    }

    hknpShapeQueryInfo targetInfo;
    targetInfo.m_shapeToWorld = &targetTransform;
    collector->setEarlyOutThreshold(query.m_ray.m_direction.getComponent<3>());

    hkTransformf queryToTarget;
    queryToTarget._setMulInverseMul(*targetInfo.m_shapeToWorld, *queryInfo.m_shapeToWorld);
    context->m_dispatcher->castShape(context, query, queryInfo, &targetShape, targetFilterData, targetInfo,
                                    queryToTarget, false, collector, startCollector);
    monitor.addTimerCommand(DAT_142c630d0);
}
}   // namespace f4m_140252aa0

// @f4 0x140252d80
namespace f4m_140252d80 {
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    virtual void __first_virtual_table_function__();
    virtual const void* getClassType() const;
    virtual void deleteThisReferencedObject() const;

    hkUint16 getMemorySizeAndFlags() const { return static_cast<hkUint16>(m_memSizeAndRefCount >> 16); }

    // The low 16 bits are the reference count; objects without a memory size are not counted.
    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void removeReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            hkUint32 oldValue;
            hkUint32 newValue;
            do
            {
                oldValue = m_memSizeAndRefCount;
                newValue = (((oldValue - 1) ^ oldValue) & 0xffff) ^ oldValue;
            } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&m_memSizeAndRefCount),
                                                 static_cast<long>(newValue), static_cast<long>(oldValue)) != static_cast<long>(oldValue));
            if ((newValue & 0xffff) == 0)
            {
                deleteThisReferencedObject();
            }
        }
    }

    mutable hkUint32 m_memSizeAndRefCount;
};

template<typename T>
class hkRefPtr
{
public:
    __forceinline ~hkRefPtr()
    {
        if (m_pntr)
        {
            m_pntr->removeReference();
        }
        m_pntr = 0;
    }

    T* m_pntr;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

namespace hkArrayUtil
{
    // (Havok declares this HK_FORCE_INLINE.)
    template<typename T>
    __forceinline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
        {
            t[i].~T();
        }
    }
}

template<typename T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // Destroys the elements.
    // src: PC_PDB_2019 0x140252d80
    void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    // Destroys the elements and frees the buffer (unless it is not owned).
    void _clearAndDeallocate(hkMemoryAllocator& alloc)
    {
        clear();
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        {
            alloc.bufFree(m_data, getCapacity() * static_cast<int>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkVector4f
{
public:
    __m128 m_quad;
};

struct hkBool
{
    char m_bool;
};

class hkbEventPayload : public hkReferencedObject
{
};

class hkbEventBase
{
public:
    int                       m_id;
    hkRefPtr<hkbEventPayload> m_payload;
};

class hkbEventProperty : public hkbEventBase
{
};

class hkMatrix3f
{
public:
    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;
};

class hkRotationf : public hkMatrix3f
{
};

class hkTransformf
{
public:
    hkRotationf m_rotation;
    hkVector4f  m_translation;
};

class hknpShape : public hkReferencedObject
{
};

struct hknpShapeInstance
{
    hkTransformf              m_transform;
    hkVector4f                m_scale;
    hkRefPtr<const hknpShape> m_shape;
    unsigned short            m_shapeTag;
    unsigned short            m_destructionTag;
    unsigned char             m_padding[30];
};

template void hkArrayBase<hknpShapeInstance>::clear();
}   // namespace f4m_140252d80

// @f4 0x140252e40
namespace f4m_140252e40 {
// src: PC_PDB_2019 0x140252e40
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator DAT_14382a4d0;

class hkReferencedObject
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void DeleteThis() const;

	union
	{
		mutable volatile long m_memSizeAndRefCount;
		struct
		{
			unsigned short m_refCount;
			unsigned short m_memSize;
		};
	};

	void removeReference() const
	{
		if (m_memSize == 0)
			return;
		for (;;)
		{
			long old = m_memSizeAndRefCount;
			long value = (long)((((unsigned int)old - 1) ^ (unsigned int)old) & 0xFFFF) ^ old;
			if (_InterlockedCompareExchange(&m_memSizeAndRefCount, value, old) == old)
			{
				if ((unsigned short)value == 0)
					DeleteThis();
				break;
			}
		}
	}
};

struct Elem_140252e40
{
	char m_head[0x50];
	hkReferencedObject* m_ref;
	char m_tail[0x28];
	~Elem_140252e40()
	{
		if (m_ref != 0)
			m_ref->removeReference();
		m_ref = 0;
	}
};

template <typename T, typename A>
class hkArray_140252e40
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray_140252e40();
};

// src: PC_PDB_2019 0x140252e40
template <typename T, typename A>
hkArray_140252e40<T, A>::~hkArray_140252e40()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = DAT_14382a4d0;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}
template hkArray_140252e40<Elem_140252e40, hkContainerHeapAllocator>::~hkArray_140252e40();
}   // namespace f4m_140252e40

// @f4 0x140252f10
namespace f4m_140252f10 {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};
extern hkMemoryAllocator DAT_14382a4c8;
extern hkMemoryAllocator DAT_14382a4d0;   // hkContainerHeapAllocator::s_alloc
struct hkContainerHeapAllocator { static hkMemoryAllocator& get() { return DAT_14382a4d0; } };   // hkContainerTempAllocator::s_alloc
struct hkContainerTempAllocator { static hkMemoryAllocator& get() { return DAT_14382a4c8; } };
template <typename T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T> {
public:
    void clearAndDeallocate();
    ~hkArray() {
        this->m_size = 0;
        releaseMemory();
    }
    void releaseMemory() {
        if ((this->m_capacityAndFlags & hkArrayBase<T>::DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(this->m_data, this->getCapacity() * sizeof(T));
        this->m_data = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }
};
class hkVector4f { public: __m128 m_quad; };
class hkAabb { public: hkVector4f m_min, m_max; };

// src: PC_PDB_2019 0x140252f10
template <>
void hkArray<hkAabb, hkContainerHeapAllocator>::clearAndDeallocate() {
    this->m_size = 0;
    releaseMemory();
}
}   // namespace f4m_140252f10

// @f4 0x140252f70
namespace f4m_140252f70 {
class hkVector4f { public: __m128 m_quad; };

class hkReferencedObject
{
public:
    hkReferencedObject() throw() { m_refAndSize = 0xffff0001; }
    virtual ~hkReferencedObject() throw() {}
    long m_refAndSize;              // 0x08
};

class hknpShape : public hkReferencedObject
{
public:
    hknpShape(float radius) throw() { m_convexRadius = radius; }
    uint32_t m_flags;               // 0x10
    float m_convexRadius;           // 0x14
};

class hknpCapsuleShape : public hknpShape
{
public:
    virtual ~hknpCapsuleShape();
    static hknpCapsuleShape* createInPlace(const hkVector4f& posA, const hkVector4f& posB, float radius, unsigned char* buffer, int bufferSize);

    static void* operator new(size_t, void* p) { return p; }
    static void operator delete(void*, void*) {}

    hknpCapsuleShape(const hkVector4f& a, const hkVector4f& b, float radius) throw() : hknpShape(radius)
    {
        m_properties = 0;
        m_flags = 0x1000103;
        m_userData = 0;
        m_planesInfo = 0x400008;
        m_facesInfo = 0xb00008;
        m_edgesInfo = 0x12c0006;
        m_vertsInfo = 0x1480018;
        init(a, b);
    }

protected:
    void init(const hkVector4f& a, const hkVector4f& b);
public:

    void* m_userData;           // 0x18
    void* m_properties;         // 0x20
    char pad28[8];
    uint32_t m_planesInfo;      // 0x30
    char pad34[12];
    uint32_t m_facesInfo;       // 0x40
    uint32_t m_edgesInfo;       // 0x44
    uint32_t m_vertsInfo;       // 0x48
    char pad4c[4];
    hkVector4f m_a;             // 0x50
    hkVector4f m_b;             // 0x60
};

// src: PC_PDB_2019 0x140252f70
hknpCapsuleShape* hknpCapsuleShape::createInPlace(const hkVector4f& posA, const hkVector4f& posB, float radius, unsigned char* buffer, int bufferSize)
{
    hknpCapsuleShape* shape = new (buffer) hknpCapsuleShape(posA, posB, radius);
    long expected;
    do
    {
        expected = shape->m_refAndSize;
    } while (_InterlockedCompareExchange((long*)&shape->m_refAndSize, expected & 0xffff, expected) != expected);
    return shape;
}
}   // namespace f4m_140252f70
