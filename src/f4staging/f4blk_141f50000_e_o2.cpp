// src/f4staging/f4blk_141f50000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <stddef.h>

// @f4 0x141f5e0b0
namespace f4m_141f5e0b0 {
typedef unsigned char hkUint8;

struct hkVertexFormat
{
    enum ComponentType
    {
        TYPE_NONE = 0,
        TYPE_INT8,
        TYPE_UINT8,
        TYPE_INT16,
        TYPE_UINT16,
        TYPE_INT32,
        TYPE_UINT32,
        TYPE_UINT8_DWORD,
        TYPE_ARGB32,
        TYPE_FLOAT16,
        TYPE_FLOAT32,
        TYPE_VECTOR4,
        TYPE_LAST
    };

    struct Element
    {
        hkUint8 m_dataType;
        hkUint8 m_numValues;
        hkUint8 m_usage;
        hkUint8 m_subUsage;
        hkUint8 m_flags;
        hkUint8 m_pad[3];
    };

    enum { MAX_ELEMENTS = 32 };

    Element m_elements[MAX_ELEMENTS];
    int m_numElements;
};

// Size in bytes of one value of each component type.
extern const hkUint8 DAT_142e08fc0[];

class hkMemoryMeshVertexBuffer
{
public:
    static int calculateElementOffsets(const hkVertexFormat& format, int offsets[]);
};

// src: PC_PDB_2019 0x141f5e0b0
int hkMemoryMeshVertexBuffer::calculateElementOffsets(const hkVertexFormat& format, int offsets[])
{
    const int numElements = format.m_numElements;
    int offset = 0;
    int maxAlign = 4;

    // Vector4 elements go first so they stay 16-byte aligned
    for (int i = 0; i < numElements; i++)
    {
        const hkVertexFormat::Element& ele = format.m_elements[i];
        if (ele.m_dataType == hkVertexFormat::TYPE_VECTOR4)
        {
            offsets[i] = offset;
            maxAlign = 16;
            offset += 16 * ele.m_numValues;
        }
    }

    for (int i = 0; i < numElements; i++)
    {
        const hkVertexFormat::Element& ele = format.m_elements[i];
        if (ele.m_dataType != hkVertexFormat::TYPE_VECTOR4)
        {
            offsets[i] = offset;
            int size;
            if (ele.m_dataType == hkVertexFormat::TYPE_ARGB32)
            {
                size = 4;
            }
            else
            {
                size = DAT_142e08fc0[ele.m_dataType] * ele.m_numValues;
            }
            offset = (offset + size + 3) & ~3;
        }
    }

    return (offset + maxAlign - 1) & ~(maxAlign - 1);
}
}   // namespace f4m_141f5e0b0

// @f4 0x141f5e170
namespace f4m_141f5e170 {
extern const unsigned char DAT_142e08fc0[];
struct hkVertexFormat
{
    struct Element
    {
        unsigned char m_dataType;
        unsigned char m_numValues;
        unsigned char m_usage;
        unsigned char m_subUsage;
        unsigned char unk04[4];
    };
    Element m_elements[32];
    int m_numElements;
};
class hkMemoryMeshVertexBuffer
{
public:
    static int FUN_141f5e170(const hkVertexFormat& format, unsigned char usage, int subUsage);
};
// src: PC_PDB_2019 0x141f5e170
int hkMemoryMeshVertexBuffer::FUN_141f5e170(const hkVertexFormat& format, unsigned char usage, int subUsage)
{
    int offset = 0;
    int n = format.m_numElements;
    for (int i = 0; i < n; i++)
    {
        const hkVertexFormat::Element& e = format.m_elements[i];
        if (e.m_usage == usage && e.m_subUsage == subUsage)
            return offset;
        if (e.m_dataType == 0xb)
            offset += e.m_numValues << 4;
    }
    for (int i = 0; i < n; i++)
    {
        const hkVertexFormat::Element& e = format.m_elements[i];
        if (e.m_usage == usage && e.m_subUsage == subUsage)
            return offset;
        int size;
        if (e.m_dataType == 0xb)
            continue;
        if (e.m_dataType == 8)
            size = 4;
        else
            size = DAT_142e08fc0[e.m_dataType] * e.m_numValues;
        offset = (offset + size + 3) & ~3;
    }
    return -1;
}
}   // namespace f4m_141f5e170

// @f4 0x141f5e250
namespace f4m_141f5e250 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x1ac];
    unsigned char m1b4; // +0x1b4
};

extern unsigned char DAT_142ea3da8[];
void FUN_141f5e290(Object*, int);

void* FUN_141f5e250(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142ea3da8;
    if (apArg2 != 0)
    {
        if (apArg1->m1b4 != 0)
        {
            FUN_141f5e290(apArg1, apArg2);
        }
    }
    return apArg1;
}
}   // namespace f4m_141f5e250

// @f4 0x141f5e290
namespace f4m_141f5e290 {
// src: PC_PDB_2019 0x141f5e290
// Havok/Common/GeometryUtilities/Mesh/Memory/hkMemoryMeshVertexBuffer.cpp

class hkVertexFormat
{
public:
    enum ComponentType
    {
        TYPE_NONE = 0,
        TYPE_INT8,
        TYPE_UINT8,
        TYPE_INT16,
        TYPE_UINT16,
        TYPE_INT32,
        TYPE_UINT32,
        TYPE_UINT8_DWORD,
        TYPE_ARGB32,
        TYPE_FLOAT16,
        TYPE_FLOAT32,
        TYPE_VECTOR4,
        TYPE_LAST
    };

    enum { MAX_ELEMENTS = 32 };

    struct Element
    {
        hkEnum<ComponentType, hkUint8> m_dataType;
        hkUint8 m_numValues;
        hkUint8 m_usage;
        hkUint8 m_subUsage;
        hkUint8 m_flags;
        hkUint8 m_pad[3];
    };

    Element m_elements[MAX_ELEMENTS];
    int m_numElements;
};

class hkMeshVertexBuffer : public hkReferencedObject
{
};

class hkMemoryMeshVertexBuffer : public hkMeshVertexBuffer
{
public:
    void handleEndian();

    hkVertexFormat m_format;
    int m_elementOffsets[hkVertexFormat::MAX_ELEMENTS];
    hkArray<hkUint8> m_memory;
    int m_vertexStride;
    hkBool m_locked;
    int m_numVertices;
    hkBool m_isBigEndian;
    hkBool m_isSharable;
};

void hkMemoryMeshVertexBuffer::handleEndian()
{
    hkUint8* vertex = m_memory.begin();
    for (int i = 0; i < m_numVertices; i++)
    {
        for (int j = 0; j < m_format.m_numElements; j++)
        {
            hkUint8* data = vertex + m_elementOffsets[j];

            for (int k = 0; k < m_format.m_elements[j].m_numValues; k++)
            {
                switch (m_format.m_elements[j].m_dataType)
                {
                    case hkVertexFormat::TYPE_INT16:
                    case hkVertexFormat::TYPE_UINT16:
                    case hkVertexFormat::TYPE_FLOAT16:
                        {
                            hkMath::swap(data[0], data[1]);
                            data += 2;
                            break;
                        }
                    case hkVertexFormat::TYPE_INT32:
                    case hkVertexFormat::TYPE_UINT32:
                    case hkVertexFormat::TYPE_UINT8_DWORD:
                    case hkVertexFormat::TYPE_ARGB32:
                    case hkVertexFormat::TYPE_FLOAT32:
                        {
                            hkMath::swap(data[0], data[3]);
                            hkMath::swap(data[1], data[2]);
                            data += 4;
                            break;
                        }
                    case hkVertexFormat::TYPE_VECTOR4:
                        {
                            hk_size_t n = 4;
                            do
                            {
                                hkMath::swap(data[0], data[3]);
                                hkMath::swap(data[1], data[2]);
                                data += 4;
                            } while (--n);
                            break;
                        }
                    default:
                        break;
                }
            }
        }
        vertex += m_vertexStride;
    }
}
}   // namespace f4m_141f5e290

// @f4 0x141f5e440
namespace f4m_141f5e440 {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t DAT_145b02960;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void FUN_141f5e440(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(DAT_145b02960));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_141f5e440

// @f4 0x141f5e470
namespace f4m_141f5e470 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long DAT_145b02960;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void FUN_141f5e470(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141f5e470

// @f4 0x141f5e4c0
namespace f4m_141f5e4c0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long DAT_145b02960;

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

class hkMemoryRouter
{
public:
    // The calling thread's router lives in a thread-local slot.
    static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(TlsGetValue(DAT_145b02960)); }
    hkMemoryAllocator& heap() { return *m_heap; }

    void* m_stack;               // 0x00
    void* m_stackEnd;            // 0x08
    void* m_unk10;               // 0x10
    void* m_unk18;               // 0x18
    void* m_unk20;               // 0x20
    void* m_unk28;               // 0x28
    void* m_unk30;               // 0x30
    void* m_unk38;               // 0x38
    void* m_unk40;               // 0x40
    void* m_unk48;               // 0x48
    void* m_temp;                // 0x50
    hkMemoryAllocator* m_heap;   // 0x58
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();

    // Allocated size in the upper half; 0xffff when the object was not sized at allocation.
    uint16_t getMemorySize() const { return m_memSize; }

    uint16_t m_refCount;   // 0x08
    uint16_t m_memSize;    // 0x0A
};

class hkMeshVertexBuffer : public hkReferencedObject
{
public:
    static void operator delete(void* p, unsigned __int64 nbytes);
};

// Frees the object on the thread's heap, using its recorded size when it has one.
// src: PC_PDB_2019 0x141f5e4c0
void hkMeshVertexBuffer::operator delete(void* p, unsigned __int64 nbytes)
{
    hkReferencedObject* object = static_cast<hkReferencedObject*>(p);
    int size = static_cast<int>(nbytes);
    if (object->getMemorySize() != 0xffff)
        size = object->getMemorySize();
    hkMemoryRouter::getInstance().heap().blockFree(p, size);
}
}   // namespace f4m_141f5e4c0

// @f4 0x141f5e520
namespace f4m_141f5e520 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_141f5dbb0(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_141f5e520(hkObj* self, uint32_t flags) {
    FUN_141f5dbb0(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x1b8 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141f5e520

// @f4 0x141f5e580
namespace f4m_141f5e580 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void* DAT_142c4a7c0;

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_141f5e580(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x10 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141f5e580

// @f4 0x141f5e610
namespace f4m_141f5e610 {
struct Record_141f5e610
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 unk20;
    unsigned __int64 unk28;
    unsigned __int64 unk30;
    unsigned __int64 unk38;
    unsigned __int64 unk40;
    unsigned __int64 unk48;
    unsigned __int64 unk50;
    unsigned __int64 unk58;
    unsigned __int64 unk60;
    unsigned __int64 unk68;
    unsigned __int64 unk70;
    unsigned __int64 unk78;
    unsigned __int64 unk80;
    unsigned __int64 unk88;
    unsigned __int64 unk90;
    unsigned __int64 unk98;
    unsigned __int64 unka0;
    unsigned __int64 unka8;
    unsigned __int64 unkb0;
    unsigned __int64 unkb8;
    unsigned __int64 unkc0;
    unsigned __int64 unkc8;
    unsigned __int64 unkd0;
    unsigned __int64 unkd8;
    unsigned __int64 unke0;
    unsigned __int64 unke8;
    unsigned __int64 unkf0;
    unsigned __int64 unkf8;
    unsigned __int64 unk100;
    unsigned __int64 unk108;
    unsigned __int64 unk110;
    unsigned __int64 unk118;
    unsigned __int64 unk120;
    unsigned __int64 unk128;
    unsigned __int64 unk130;
    unsigned __int64 unk138;
    unsigned __int64 unk140;
    unsigned __int64 unk148;
    unsigned __int64 unk150;
    unsigned __int64 unk158;
    unsigned __int64 unk160;
    unsigned __int64 unk168;
    unsigned __int64 unk170;
    unsigned __int64 unk178;
    unsigned __int64 unk180;
    unsigned __int64 unk188;
    unsigned __int64 unk190;
    unsigned __int64 unk198;
    unsigned __int64 unk1a0;
    unsigned __int64 unk1a8;
    int value;
};
int FUN_141f5e610(const Record_141f5e610* record)
{
    return record->value;
}
}   // namespace f4m_141f5e610

// @f4 0x141f5e620
namespace f4m_141f5e620 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

void FUN_141ac7ae0(void*, void*);

void FUN_141f5e620(Object* apArg1, void* apArg2)
{
    FUN_141ac7ae0(apArg2, &apArg1->m10);
}
}   // namespace f4m_141f5e620

// @f4 0x141f5e630
namespace f4m_141f5e630 {
struct Object;

struct Object
{
    uint8_t pad0[0x1b5];
    unsigned char m1b5; // +0x1b5
};


bool FUN_141f5e630(Object* apArg1)
{
    return (apArg1->m1b5 != 0);
}
}   // namespace f4m_141f5e630

// @f4 0x141f5e640
namespace f4m_141f5e640 {
class hkbNode_FUN_1418bb520 {
public:
    explicit hkbNode_FUN_1418bb520(int nodeType) throw();
    virtual void Update();
protected:
    unsigned char nodeState[0x28];
    uint64_t flags;                 // 0x30
    unsigned char nodeTail[0x18];
};

class GeneratorState_FUN_141872490 {
public:
    GeneratorState_FUN_141872490() throw();
private:
    unsigned char state[0x28];
};

// src: RTTI.
class hkbGenerator : public hkbNode_FUN_1418bb520 {
protected:
    explicit hkbGenerator(int nodeType) throw() : hkbNode_FUN_1418bb520(nodeType), output(0) {}
private:
    GeneratorState_FUN_141872490 generatorState;
    void* output;
    unsigned char generatorPadding[0x10];
};

struct BoneArray_141f5e640 {
    BoneArray_141f5e640() throw() : data(0), size(0), capacityFlags(0x80000000u) {}
    void* data;
    uint32_t size;
    uint32_t capacityFlags;
};

// src: RTTI.
class BSBoneSwitchGenerator : public hkbGenerator {
public:
    BSBoneSwitchGenerator();
private:
    void* defaultGenerator;
    BoneArray_141f5e640 children;
};

BSBoneSwitchGenerator::BSBoneSwitchGenerator()
    : hkbGenerator(0x11), defaultGenerator(0)
{
    flags |= 1;
}
}   // namespace f4m_141f5e640

// @f4 0x141f5e6b0
namespace f4m_141f5e6b0 {
struct hkbGeneratorPartitionInfo
{
    uint8_t data[0x30];
};

struct hkbGenerator
{
    const void** vtable;
    uint8_t data[0x4f];
    uint8_t flags;
};

struct BSBoneSwitchGenerator : hkbGenerator
{
    uint8_t data90[0x10];
    hkbGeneratorPartitionInfo partitionInfo;
    uint8_t data80[0x10];
    hkbGenerator* m_pDefaultGenerator;
    uint8_t children[0x18];

    BSBoneSwitchGenerator(hkFinishLoadedObjectFlag aFlag);
};

extern const void* DAT_142dc2218[];
extern const void* DAT_142ea3e28[];

void FUN_1418bb890(hkbGenerator* obj, hkFinishLoadedObjectFlag aFlag);
void FUN_141872490(hkbGeneratorPartitionInfo* obj);

// src: PC_PDB_2019 0x141f5e6b0
BSBoneSwitchGenerator::BSBoneSwitchGenerator(hkFinishLoadedObjectFlag aFlag)
{
    FUN_1418bb890(this, aFlag);
    this->vtable = DAT_142dc2218;
    FUN_141872490(reinterpret_cast<hkbGeneratorPartitionInfo*>(reinterpret_cast<uint8_t*>(this) + 0x50));
    *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(this) + 0x30) |= 1;
    bool finishing = aFlag.m_finishing != 0;
    this->vtable = DAT_142ea3e28;
    if (finishing)
        reinterpret_cast<uint8_t*>(this)[0x43] = 0x11;
}
}   // namespace f4m_141f5e6b0

// @f4 0x141f5e860
namespace f4m_141f5e860 {
class BSBoneSwitchGenerator;

// src: reasoned. The node visitor handed down the behavior graph; vtable slot 0 visits one node.
class NodeVisitor {
public:
    virtual void Visit(BSBoneSwitchGenerator* node);
};

// src: reasoned. A child generator; vtable slot 4 passes a visitor through it.
class ChildGenerator {
public:
    virtual ~ChildGenerator();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Accept(NodeVisitor& visitor);
};

// src: RTTI (.?AVBSBoneSwitchGenerator@@); fields from this function
class BSBoneSwitchGenerator {
public:
    virtual ~BSBoneSwitchGenerator();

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
    ChildGenerator** children;  // 98 (array storage)
    int32_t childCount;         // A0
};

// src: RTTI (slot 4 of BSBoneSwitchGenerator's vtable) and a reasoned name. Visits the generator, then passes the
// visitor through each of its child generators.
void Accept(BSBoneSwitchGenerator* generator, NodeVisitor& visitor)
{
    visitor.Visit(generator);
    int64_t count = generator->childCount;
    for (int64_t i = 0; i < count; ++i) {
        generator->children[i]->Accept(visitor);
    }
}
}   // namespace f4m_141f5e860

// @f4 0x141f5e8e0
namespace f4m_141f5e8e0 {
struct Local8;
class Object;
struct Arg1;

struct Local8
{
	char pad00[0x8];
};

class Object
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13(unsigned __int64, void*);
};

struct Arg1
{
	unsigned __int64 u0;
};

void FUN_1414b0100(void*);
void FUN_1414b01c0(void*);

void FUN_141f5e8e0(Object* apThis, Arg1* apArg1)
{
	Local8 kLocal8;
	FUN_1414b0100(&kLocal8);
	apThis->V13(apArg1->u0, &kLocal8);
	FUN_1414b01c0(&kLocal8);
}
}   // namespace f4m_141f5e8e0

// @f4 0x141f5e930
namespace f4m_141f5e930 {
class BSBoneSwitchGenerator;

// src: RTTI (slot 11 of BSBoneSwitchGenerator's vtable); the function's name is not known. Returns the child count at
// +0xA0, plus one when the default generator (+0x90) is set.
int FUN_141f5e930(BSBoneSwitchGenerator* object)
{
    const char* bytes = reinterpret_cast<const char*>(object);
    return (*reinterpret_cast<void* const*>(bytes + 0x90) != 0) + *reinterpret_cast<const int*>(bytes + 0xA0);
}
}   // namespace f4m_141f5e930

// @f4 0x141f5e950
namespace f4m_141f5e950 {
struct hkbVariableBindingSet;
class hkbBindable : public hkReferencedObject {
  hkRefPtr<hkbVariableBindingSet> m_variableBindingSet;
  hkArray<hkbBindable *> m_cachedBindables;
  hkBool m_areBindablesCached, m_hasEnableChanged;
};
struct hkbNodeInfo;
class hkbNode;
struct hkbNodeChildInfo {
  hkbNode *m_node;
  hkbNode *m_nodeClone;
  hkBool m_ignoreEvents, m_reset, m_syncToParent, m_stopped;
  hkbNodeChildInfo() : m_node(0), m_nodeClone(0), m_ignoreEvents(false), m_reset(false), m_syncToParent(false), m_stopped(false) {}
};
class hkbNode : public hkbBindable {
public:
  hkUint64 m_userData;
  hkStringPtr m_name;
  hkUint16 m_id;
  hkInt8 m_cloneState;
  hkUint8 m_type;
  hkbNodeInfo *m_nodeInfo;
  struct ChildrenInfo {
    hkArray<hkbNodeChildInfo> &m_childInfos;
  };
  virtual void v3();
  virtual void v4();
  virtual void v5();
  virtual void v6();
  virtual void v7();
  virtual void v8();
  virtual void v9();
  virtual int getMaxNumChildren(int flags);
  virtual void getChildren(int flags, ChildrenInfo &childrenInfo);
};
struct hkbGeneratorPartitionInfo {
  hkUint32 m_boneMask[8], m_partitionMask;
  hkInt16 m_numBones, m_numMaxPartitions;
};
struct hkbGeneratorSyncInfo;
class hkbGenerator : public hkbNode {
public:
  hkbGeneratorPartitionInfo m_partitionInfo;
  hkbGeneratorSyncInfo *m_syncInfo;
  char m_pad[4];
};
struct hkbBoneWeightArray;
struct BSBoneSwitchGeneratorBoneData : hkbBindable {
  hkbGenerator *m_pGenerator;
  hkRefPtr<hkbBoneWeightArray> m_spBoneWeight;
};
class BSBoneSwitchGenerator : public hkbGenerator {
  unsigned char unknown88[8];
  hkbGenerator *m_pDefaultGenerator;
  hkArray<BSBoneSwitchGeneratorBoneData *> m_ChildrenA;

public:
  virtual void getChildren(int flags, ChildrenInfo &childrenInfo);
};

// src: PC_PDB_2019 0x141f5e950
void BSBoneSwitchGenerator::getChildren(int flags, ChildrenInfo &childrenInfo) {
  int numChildren = getMaxNumChildren(flags);
  childrenInfo.m_childInfos.setSize(numChildren);
  int index = 0;
  if (m_pDefaultGenerator) {
    hkbNodeChildInfo &info = childrenInfo.m_childInfos[index];
    info.m_node = m_pDefaultGenerator;
    info.m_syncToParent = false;
    ++index;
  }
  const long long n = m_ChildrenA.getSize();
  for (long long i = 0; i < n; ++i) {
    hkbNodeChildInfo &info = childrenInfo.m_childInfos[index];
    info.m_node = m_ChildrenA.begin()[i]->m_pGenerator;
    info.m_syncToParent = false;
    ++index;
  }
}
}   // namespace f4m_141f5e950

// @f4 0x141f5ed10
namespace f4m_141f5ed10 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long DAT_145b02960;  // the TLS slot of the thread's memory router

struct Allocator_141f5ed10 {
    virtual void Unused0();
    virtual void* BlockAlloc(int size);
};

struct BSBoneSwitchGenerator_141f5ed10;

void* FUN_141f5ee70(void* memory, const BSBoneSwitchGenerator_141f5ed10* source);

// src: RTTI (slot 15 of BSBoneSwitchGenerator's vtable); the function's name is not known. Clones the generator: a
// 0xB0-byte block from the thread's heap, copy-constructed with FUN_141f5ee70 (null when out of memory).
void* FUN_141f5ed10(const BSBoneSwitchGenerator_141f5ed10* object)
{
    char* router = static_cast<char*>(TlsGetValue(DAT_145b02960));
    void* memory = (*reinterpret_cast<Allocator_141f5ed10**>(router + 0x58))->BlockAlloc(0xB0);
    if (memory) {
        return FUN_141f5ee70(memory, object);
    }
    return 0;
}
}   // namespace f4m_141f5ed10

// @f4 0x141f5ed60
namespace f4m_141f5ed60 {
struct Arg2;

struct Arg2
{
	unsigned __int64 u0;
};

void FUN_14188b200(unsigned __int64, unsigned __int64);
void FUN_1420052e0(unsigned __int64, Arg2*, unsigned __int64);

void FUN_141f5ed60(unsigned __int64 auiArg0, void*, Arg2* apArg2, unsigned __int64 auiArg3)
{
	FUN_14188b200(apArg2->u0, auiArg3);
	FUN_1420052e0(auiArg0, apArg2, auiArg3);
}
}   // namespace f4m_141f5ed60

// @f4 0x141f5edb0
namespace f4m_141f5edb0 {
class BSBoneSwitchGenerator;

bool FUN_141f5edb0(const BSBoneSwitchGenerator*)
{
    return false;
}
}   // namespace f4m_141f5edb0

// @f4 0x141f5edc0
namespace f4m_141f5edc0 {
extern unsigned long DAT_145b02960;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
extern void* FUN_14173d880(void* graph, void* generator);
extern void* FUN_1418bba60(void* info);
extern void FUN_1416550a0(void* destination, const void* source, size_t size);
struct GeneratorSyncContext { void* character; void* rootBehavior; };
// src: reasoned name; copies a selected generator's sync state and clears its mirrored flag.
void UpdateBoneSwitchGeneratorSync(void* generator, const GeneratorSyncContext* context)
{
    void* root = context->rootBehavior;
    void* graph;
    if (root)
        graph = root;
    else
        graph = *reinterpret_cast<void**>(static_cast<char*>(context->character) + 0x80);
    if (graph) {
        if (!root)
            root = *reinterpret_cast<void**>(static_cast<char*>(context->character) + 0x80);
        char* state = static_cast<char*>(generator);
        void* clone = FUN_14173d880(root, *reinterpret_cast<void**>(state + 0x90));
        const void* source = *reinterpret_cast<void**>(static_cast<char*>(clone) + 0x78);
        if (!*reinterpret_cast<void**>(state + 0x78)) {
            void* router = TlsGetValue(DAT_145b02960);
            void* allocator = *reinterpret_cast<void**>(static_cast<char*>(router) + 0x58);
            typedef void* (*Allocate)(void*, size_t);
            void* info = ((Allocate)(*static_cast<void***>(allocator))[1])(allocator, 0xa8);
            if (info)
                info = FUN_1418bba60(info);
            *reinterpret_cast<void**>(state + 0x78) = info;
        }
        void* info = *reinterpret_cast<void**>(state + 0x78);
        FUN_1416550a0(info, source, 0xa8);
        *(static_cast<char*>(info) + 0x8e) = 0;
    }
}
}   // namespace f4m_141f5edc0
