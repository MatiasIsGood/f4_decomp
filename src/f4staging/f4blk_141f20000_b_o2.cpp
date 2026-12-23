// src/f4staging/f4blk_141f20000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <windows.h>
#include <intrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x141f2b040
namespace f4m_141f2b040 {
extern DWORD DAT_145b02960;

struct Object_141f2b040 {
    virtual void unk00();
    virtual void* unk08(uint32_t size);
};

struct TlsData_141f2b040 {
    uint8_t unk00[0x58];
    Object_141f2b040* allocator;   
};

struct Result_141f2b040 {
    void* data;          
    uint32_t size;       
    uint32_t capacity;   
};

Result_141f2b040* FUN_141f2b040(Result_141f2b040* result)
{
    result->size = 0x7fffffff;

    TlsData_141f2b040* tls = (TlsData_141f2b040*)TlsGetValue(DAT_145b02960);
    void* block = tls->allocator->unk08(0x10);

    if (block != 0) {
        Result_141f2b040* obj = (Result_141f2b040*)block;
        obj->data = 0;
        obj->size = 0;
        obj->capacity = 0x80000000;
        result->data = obj;
    } else {
        result->data = 0;
    }

    return result;
}
}   // namespace f4m_141f2b040

// @f4 0x141f2b0a0
namespace f4m_141f2b0a0 {
extern void FUN_141f2b250(uint64_t, uint64_t);

void FUN_141f2b0a0(int64_t *argument1)
{
  if (*argument1 == 0) {
    return;
  }
  FUN_141f2b250((uint64_t)(*argument1), (uint64_t)(1));
  return;
}
}   // namespace f4m_141f2b0a0

// @f4 0x141f2b0c0
namespace f4m_141f2b0c0 {
struct Node_141f2b0c0
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int value;
};
struct Record_141f2b0c0
{
    Node_141f2b0c0* target;
};
unsigned int FUN_141f2b0c0(const Record_141f2b0c0* record)
{
    return record->target->value;
}
}   // namespace f4m_141f2b0c0

// @f4 0x141f2b0d0
namespace f4m_141f2b0d0 {
uint64_t FUN_141f2b0d0(uint64_t *argument1,int argument2)
{
  return *(uint64_t *)(*(int64_t *)*argument1 + (int64_t)argument2 * 8) & 0xfffffffffffffffe;
}
}   // namespace f4m_141f2b0d0

// @f4 0x141f2b180
namespace f4m_141f2b180 {
// FUN_141f2b180: 74 bytes.
// src: PC_PDB_2019 0x141f2b180

extern void FUN_1414b01c0(void*);

struct Array_141f2b180
{
    void* m_data;
    int m_size;
    int m_capacity;
};

struct Owner_141f2b180
{
    Array_141f2b180* m_messages;
    int m_maxMessages;
};

void FUN_141f2b180(Owner_141f2b180* self)
{
    Array_141f2b180* a = self->m_messages;
    int i = a->m_size;
    void* base = a->m_data;
    while (--i >= 0)
    {
        void** p = (void**)base + i;
        FUN_1414b01c0(p);
    }
    a->m_size = 0;
}
}   // namespace f4m_141f2b180

// @f4 0x141f2b1e0
namespace f4m_141f2b1e0 {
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
extern hkThreadLocalData<hkMemoryRouter*> DAT_145b02960;

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *DAT_145b02960.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];
    Allocator* m_temp;
    Allocator* m_heap;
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

void* FUN_141f2b1e0()
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(0x10);
}
}   // namespace f4m_141f2b1e0

// @f4 0x141f2b210
namespace f4m_141f2b210 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(uintptr_t)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator() {}
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> DAT_145b02960;

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *DAT_145b02960.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];
    Allocator* m_temp;
    Allocator* m_heap;
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    uint32_t m_refObjLocalStore;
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
    void operator delete(void* p, uint64_t __formal)
    {
        if (p)
        {
            hkMemoryRouter& memoryRouter = hkMemoryRouter::getInstance();
            memoryRouter.heap().blockFree(p, 0x10);
        }
    }
    virtual ~hkReferencedObject() {}
};

void FUN_141f2b210(void* p, uint64_t __formal)
{
    hkReferencedObject::operator delete(p, __formal);
}
}   // namespace f4m_141f2b210

// @f4 0x141f2b250
namespace f4m_141f2b250 {
class Allocator_141f2b250 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t size);
};

class FreeSink_141f2b250 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk20(void* block, uint32_t size);
};

struct TlsBlock_141f2b250 {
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
    FreeSink_141f2b250* sink;   
};

struct PtrArray_141f2b250 {
    void** data;      
    uint32_t size;    
    uint32_t capacity;
};

extern void* DAT_14382a4d0;
extern DWORD DAT_145b02960;

void FUN_1414b01c0(void** slot);

void* FUN_141f2b250(PtrArray_141f2b250* array, int flags)
{
    void** items = array->data;
    for (int index = (int)array->size - 1; index >= 0; --index)
        FUN_1414b01c0(&items[index]);

    uint32_t capacity = array->capacity;
    array->size = 0;
    if ((int)capacity >= 0) {
        Allocator_141f2b250* allocator = reinterpret_cast<Allocator_141f2b250*>(reinterpret_cast<uint8_t*>(&DAT_14382a4d0));
        allocator->unk20(array->data, (capacity & 0x3fffffff) * 8);
    }
    array->data = 0;
    array->capacity = 0x80000000;

    if (flags & 1) {
        TlsBlock_141f2b250* tls = reinterpret_cast<TlsBlock_141f2b250*>(TlsGetValue(DAT_145b02960));
        tls->sink->unk20(array, 0x10);
    }

    return array;
}
}   // namespace f4m_141f2b250

// @f4 0x141f2b4e0
namespace f4m_141f2b4e0 {
class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    hkReferencedObject() throw() : m_memSizeAndRefCount(0xffff0001) {}

    void addReference() const
    {
        if ((uint16_t)(m_memSizeAndRefCount >> 16) != 0)
        {
            long expected;
            long updated;
            do
            {
                expected = (long)m_memSizeAndRefCount;
                updated = (((expected + 1) ^ expected) & 0xffff) ^ expected;
            } while (_InterlockedCompareExchange((long*)&m_memSizeAndRefCount, updated, expected) != expected);
        }
    }

    mutable uint32_t m_memSizeAndRefCount;      // 0x08
};

template <class T>
struct hkRefPtr
{
    hkRefPtr(T* p) throw()
    {
        if (p)
            p->addReference();
        m_pntr = p;
    }
    T* m_pntr;
};

template <class T, T invalid, class D>
struct hkHandle
{
    hkHandle() throw() : m_value(invalid) {}
    T m_value;
};

class hkcdPlanarEntityDebugger : public hkReferencedObject
{
public:
    char pad10[0x10 - 0x10 + 8];
};

class hkcdPlanarGeometryPlanesCollection : public hkReferencedObject
{
public:
    char pad10[0x40 - 0x10];
};

class hkcdPlanarEntity : public hkReferencedObject
{
public:
    hkcdPlanarEntity(hkcdPlanarEntityDebugger* debugger) throw() : m_debugger(debugger) {}
    virtual ~hkcdPlanarEntity();

    hkRefPtr<hkcdPlanarEntityDebugger> m_debugger;      // 0x10
};

class hkcdPlanarSolid : public hkcdPlanarEntity
{
public:
    struct NodeIdDiscriminant;
    struct NodeStorage : public hkReferencedObject
    {
        char pad10[0x28 - 0x10];
    };

    hkcdPlanarSolid(NodeStorage* nodeStorage, hkHandle<unsigned int, 4294967295u, NodeIdDiscriminant> rootNodeId,
        const hkcdPlanarGeometryPlanesCollection* planesCollection, hkcdPlanarEntityDebugger* debugger) throw();
    virtual ~hkcdPlanarSolid();

    hkRefPtr<NodeStorage> m_nodes;                                          // 0x18
    hkRefPtr<const hkcdPlanarGeometryPlanesCollection> m_planes;            // 0x20
    hkHandle<unsigned int, 4294967295u, NodeIdDiscriminant> m_rootNodeId;   // 0x28
};

// src: PC_PDB_2019 0x141f2b4e0
hkcdPlanarSolid::hkcdPlanarSolid(NodeStorage* nodeStorage, hkHandle<unsigned int, 4294967295u, NodeIdDiscriminant> rootNodeId,
    const hkcdPlanarGeometryPlanesCollection* planesCollection, hkcdPlanarEntityDebugger* debugger) throw()
    : hkcdPlanarEntity(debugger), m_nodes(nodeStorage), m_planes(planesCollection), m_rootNodeId(rootNodeId)
{
}
}   // namespace f4m_141f2b4e0

// @f4 0x141f2b750
namespace f4m_141f2b750 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
};

extern unsigned char DAT_142ea1f78[];

Object* FUN_141f2b750(Object* apArg1)
{
    apArg1->m10 = 0;
    apArg1->m0 = DAT_142ea1f78;
    return apArg1;
}
}   // namespace f4m_141f2b750

// @f4 0x141f2b890
namespace f4m_141f2b890 {
class hkcdPlanarEntityDebugger;
class hkcdPlanarGeometryPlanesCollection;

class hkcdPlanarEntity : public hkReferencedObject
{
protected:
    hkRefPtr<hkcdPlanarEntityDebugger> m_debugger;
};

class hkcdPlanarSolid : public hkcdPlanarEntity
{
public:
    typedef hkcdPlanarGeometryPrimitives::PlaneId PlaneId;
    struct NodeIdDiscriminant {};
    typedef hkHandle<hkUint32, 0xffffffffu, NodeIdDiscriminant> NodeId;

    enum NodeTypes
    {
        NODE_TYPE_INTERNAL = 0,
        NODE_TYPE_IN = 1,
        NODE_TYPE_OUT = 2,
        NODE_TYPE_FREE = 15
    };

    struct Node
    {
        Node() : m_parent(NodeId::invalid()), m_typeAndFlags(NODE_TYPE_FREE) {}

        NodeId m_parent;
        NodeId m_left;
        NodeId m_right;
        NodeId m_nextFreeNodeId;
        PlaneId m_planeId;
        hkUint32 m_data;
        hkUint32 m_typeAndFlags;
    };

    struct NodeStorage : hkReferencedObject
    {
        __forceinline NodeId allocate()
        {
            if (m_firstFreeNodeId.isValid()) {
                const NodeId freeNode = m_firstFreeNodeId;
                m_firstFreeNodeId = m_storage[m_firstFreeNodeId.value()].m_nextFreeNodeId;
                m_storage[freeNode.value()].m_nextFreeNodeId = NodeId::invalid();
                return freeNode;
            }
            m_storage.expandOne().m_nextFreeNodeId = NodeId::invalid();
            return NodeId(m_storage.getSize() - 1);
        }

        hkArray<Node> m_storage;
        NodeId m_firstFreeNodeId;
    };

    void buildConvex(const PlaneId* __restrict planes, int numPlanes);

    Node& accessNode(NodeId nodeId)
    {
        return m_nodes->m_storage[nodeId.value()];
    }

    __forceinline NodeId createInsideNode(NodeId parent)
    {
        NodeId child = m_nodes->allocate();
        Node& node = accessNode(child);
        node.m_left = NodeId::invalid();
        node.m_right = NodeId::invalid();
        node.m_typeAndFlags = NODE_TYPE_IN;
        node.m_planeId = PlaneId::invalid();
        node.m_parent = parent;
        node.m_data = 0;
        return child;
    }

    __forceinline NodeId createOutsideNode(NodeId parent)
    {
        NodeId child = m_nodes->allocate();
        Node& node = accessNode(child);
        node.m_left = NodeId::invalid();
        node.m_right = NodeId::invalid();
        node.m_typeAndFlags = NODE_TYPE_OUT;
        node.m_planeId = PlaneId::invalid();
        node.m_parent = parent;
        node.m_data = 0;
        return child;
    }

protected:
    hkRefPtr<NodeStorage> m_nodes;
    hkRefPtr<const hkcdPlanarGeometryPlanesCollection> m_planes;
    NodeId m_rootNodeId;
};

// src: shared symbol map, 0x141f2b890
void hkcdPlanarSolid::buildConvex(const PlaneId* __restrict planes, int numPlanes)
{
    if (!numPlanes) {
        return;
    }

    NodeId current = m_nodes->allocate();
    accessNode(current).m_parent = NodeId::invalid();
    m_rootNodeId = current;

    for (int i = 0; i < numPlanes; ++i) {
        Node& split = accessNode(current);
        split.m_typeAndFlags = NODE_TYPE_INTERNAL;
        split.m_data = 0;
        split.m_planeId = planes[i];

        NodeId inside = createInsideNode(current);
        NodeId outside = createOutsideNode(current);
        accessNode(current).m_left = inside;
        accessNode(current).m_right = outside;
        current = accessNode(current).m_left;
    }
}
}   // namespace f4m_141f2b890
