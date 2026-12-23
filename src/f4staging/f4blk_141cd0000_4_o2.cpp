// src/f4staging/f4blk_141cd0000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "MemoryManager.h"
#include <string.h>
#include <intrin.h>
#include <stdint.h>
#include "NiRefObject.h"

// @f4 0x141cd4660
namespace f4m_141cd4660 {
// Engine globals and helpers used by this function.
extern "C" {
    extern int   DAT_1438cce00;
    extern char  DAT_1438cc980;
    extern char  DAT_142e312a8;   // ??_7BSNiNode@@6B@  (src: RTTI)
    void  FUN_141b0f450(void* guard, int* state);
    void* FUN_141b0efd0(void* allocator, unsigned int size, unsigned int align, bool flag);
    void  FUN_141b98920(void* object, int arg);
    void  FUN_141b984c0(void* self, void* child, void* arg);
}

// The node begins with its virtual-table pointer.  src: RTTI (??_7BSNiNode@@6B@)
struct BSNiNodeHeader {
    void* vtable;
};

// Vtable shape used for the virtual call at +0x198 (slot 51).  src: RTTI
struct BSNiNodeView {
    virtual void slot0() {}
    virtual void slot1() {}
    virtual void slot2() {}
    virtual void slot3() {}
    virtual void slot4() {}
    virtual void slot5() {}
    virtual void slot6() {}
    virtual void slot7() {}
    virtual void slot8() {}
    virtual void slot9() {}
    virtual void slot10() {}
    virtual void slot11() {}
    virtual void slot12() {}
    virtual void slot13() {}
    virtual void slot14() {}
    virtual void slot15() {}
    virtual void slot16() {}
    virtual void slot17() {}
    virtual void slot18() {}
    virtual void slot19() {}
    virtual void slot20() {}
    virtual void slot21() {}
    virtual void slot22() {}
    virtual void slot23() {}
    virtual void slot24() {}
    virtual void slot25() {}
    virtual void slot26() {}
    virtual void slot27() {}
    virtual void slot28() {}
    virtual void slot29() {}
    virtual void slot30() {}
    virtual void slot31() {}
    virtual void slot32() {}
    virtual void slot33() {}
    virtual void slot34() {}
    virtual void slot35() {}
    virtual void slot36() {}
    virtual void slot37() {}
    virtual void slot38() {}
    virtual void slot39() {}
    virtual void slot40() {}
    virtual void slot41() {}
    virtual void slot42() {}
    virtual void slot43() {}
    virtual void slot44() {}
    virtual void slot45() {}
    virtual void slot46() {}
    virtual void slot47() {}
    virtual void slot48() {}
    virtual void slot49() {}
    virtual void slot50() {}
    virtual void slot51() {}
};

// BSNiNode virtual slot 26: allocate a node, initialise it and attach it.
// src: RTTI (BSNiNode vtable slot 26)
void* FUN_141cd4660(void* self, void* arg) {
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    void* mem = FUN_141b0efd0(&DAT_1438cc980, 0x140, 0x10, true);
    void* node;
    if (mem) {
        FUN_141b98920(mem, 0);
        ((BSNiNodeHeader*)mem)->vtable = &DAT_142e312a8;
        node = mem;
    } else {
        node = 0;
    }

    FUN_141b984c0(self, node, arg);
    ((BSNiNodeView*)node)->slot51();
    return node;
}
}   // namespace f4m_141cd4660

// @f4 0x141cd4700
namespace f4m_141cd4700 {
void FUN_141b984c0();

void FUN_141cd4700(void)
{
    FUN_141b984c0();
    return;
}
}   // namespace f4m_141cd4700

// @f4 0x141cd4710
namespace f4m_141cd4710 {
struct Object;

struct Object
{
	void** pVtable;
};

extern void* DAT_142e312a8[];
void FUN_141b98920(Object*, unsigned int);

Object* FUN_141cd4710(Object* apThis)
{
	FUN_141b98920(apThis, 0);
	apThis->pVtable = DAT_142e312a8;
	return apThis;
}
}   // namespace f4m_141cd4710

// @f4 0x141cd4a20
namespace f4m_141cd4a20 {
struct DispatchObject141cd4a20 { const void* dispatch; };
extern const char DAT_142e312a8[];
void FUN_141b989c0(DispatchObject141cd4a20* self);

void FUN_141cd4a20(DispatchObject141cd4a20* self)
{
    self->dispatch = DAT_142e312a8;
    FUN_141b989c0(self);
}
}   // namespace f4m_141cd4a20

// @f4 0x141cd4a40
namespace f4m_141cd4a40 {
class NiRefObject {
public:
    virtual ~NiRefObject();
    unsigned int m_uiRefCount;
};
class NiObject : public NiRefObject {};
class NiTimeController;
class NiExtraDataContainer;
template<class T> class NiPointer { public: T* m_pObject; };
class NiObjectNET : public NiObject {
public:
    BSFixedString m_kName;
    NiPointer<NiTimeController> m_spControllers;
    NiExtraDataContainer* pExtra;
};
class NiAVObject : public NiObjectNET {};
class NiNode : public NiAVObject {};
class BSNiNode {
public:
    static void SetNewName(NiNode* apNode, const char* apAppend);
};
const char* FUN_141b41fe0(const BSFixedString* name);

// src: PC_PDB_2019 0x141cd4a40
void BSNiNode::SetNewName(NiNode* apNode, const char* apAppend)
{
    const char* name = FUN_141b41fe0(&apNode->m_kName);
    size_t nameLength;
    if (name) nameLength = static_cast<unsigned int>(strlen(name)); else nameLength = 0;
    size_t size = nameLength + strlen(apAppend) + 1;
    char* newName = static_cast<char*>(MemoryManager::Instance().Allocate(size, 0, false));
    if (name) strcpy_s(newName, size, name);
    strcat_s(newName, size, apAppend);
}
}   // namespace f4m_141cd4a40

// @f4 0x141cd4b00
namespace f4m_141cd4b00 {
extern const void* const DAT_142e312a8[];
void FUN_141b989c0(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* allocator, int* initializationState);
void FUN_141b0f2e0(void* allocator, void* storage, bool aligned);

// src: RTTI BSNiNode; REASONED; destroys the object and conditionally releases its storage.
void* DeleteBSNiNode(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142e312a8;
    FUN_141b989c0(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, true);
    }
    return object;
}
}   // namespace f4m_141cd4b00

// @f4 0x141cd4b60
namespace f4m_141cd4b60 {
struct NiRTTI;
extern const NiRTTI DAT_146099ff8;

class BSNiNode {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSNiNode::GetRTTI() const
{
    return &DAT_146099ff8;
}
}   // namespace f4m_141cd4b60

// @f4 0x141cd4c90
namespace f4m_141cd4c90 {
uint64_t FUN_141bb6090();
uint64_t FUN_141b94b00(uint64_t);
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface141cd4c90_4b {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

uint64_t FUN_141cd4c90(uint64_t arg1, uint64_t arg2)
{
    FUN_141bb6090();
    const uint64_t value211 = *reinterpret_cast<const uint64_t*>(arg1 + 0x170);
    const uint64_t callResult281 = FUN_141b94b00(value211);
    const uint64_t value331 = *reinterpret_cast<const uint64_t*>(arg2 + 0x170);
    if (!(value331 == callResult281)) {
        if (!(callResult281 == 0)) {
            _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(callResult281)->value);
        }
        *reinterpret_cast<uint64_t*>(arg2 + 0x170) = callResult281;
        if (!(value331 == 0)) {
            const uint32_t atomicValue661 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value331)->value));
            if (!(atomicValue661 != 0)) {
                const uint64_t value721 = *reinterpret_cast<const uint64_t*>(value331);
                const uint64_t callResult751 = reinterpret_cast<DispatchInterface141cd4c90_4b*>(value331)->Invoke();
                return callResult751;
            } else {
                return callResult281;
            }
        } else {
            return callResult281;
        }
    } else {
        return callResult281;
    }
}
}   // namespace f4m_141cd4c90

// @f4 0x141cd4cf0
namespace f4m_141cd4cf0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
    uint8_t pad11[0x15f];
    Object3* m170; // +0x170
};

struct Object2
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};

struct Object3
{
    virtual void vf0();
    virtual void* vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void* vf27(void*);
    int m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
};

struct Object4
{
    uint8_t pad0[0x208];
    unsigned char m208; // +0x208
};


extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* FUN_141b0efd0(void*, int, int, int);
void* FUN_141b0f450(void*, void*);
void* FUN_141b9b9d0(void*, void*, void*);
Object2* FUN_141b9c4b0(void*);
void FUN_141b9cd00(void*);
void* FUN_141bb6120(void*, void*);

void FUN_141cd4cf0(Object* apArg1, Object4* apArg2)
{
    FUN_141bb6120(apArg1, apArg2);
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    void* result3 = FUN_141b0efd0(DAT_1438cc980, 0 + 0x40, 0, 0);
    Object2* value5 = (Object2*)result3;
    if (result3 != 0)
    {
        Object2* result4 = (Object2*)FUN_141b9c4b0(result3);
        value5 = result4;
    }
    if ((void*)apArg1->m170 != (void*)value5)
    {
        Object3* value7 = apArg1->m170;
        if (value5 != 0)
        {
            void* value6 = apArg1->m170;
            _InterlockedIncrement((long*)&value5->m8);
            value7 = (Object3*)value6;
        }
        apArg1->m170 = (Object3*)value5;
        if (value7 != 0)
        {
            long count0 = _InterlockedDecrement((long*)&value7->m8);
            if (count0 == 0)
            {
                value7->vf1();
            }
        }
    }
    apArg1->m170->vf27(apArg2);
    if (apArg1->m170->m10 != 0)
    {
        FUN_141b9b9d0(apArg1->m170->m10, &apArg1->m10, &apArg2->m208);
    }
    FUN_141b9cd00(apArg1->m170);
}
}   // namespace f4m_141cd4cf0

// @f4 0x141cd4dc0
namespace f4m_141cd4dc0 {
struct Object;

struct Object
{
	char pad00[0x160];
	unsigned int u160;
	char pad164[0xc];
	unsigned __int64 u170;
};

void FUN_141bb6340();
void FUN_141cd57e0(unsigned __int64, unsigned int);

void FUN_141cd4dc0(Object* apThis)
{
	FUN_141bb6340();
	FUN_141cd57e0(apThis->u170, apThis->u160);
}
}   // namespace f4m_141cd4dc0

// @f4 0x141cd4df0
namespace f4m_141cd4df0 {
void FUN_141bb6350();

void FUN_141cd4df0(void)
{
    FUN_141bb6350();
    return;
}
}   // namespace f4m_141cd4df0

// @f4 0x141cd4e00
namespace f4m_141cd4e00 {
struct Object;
class Type1_170;

struct Object
{
	char pad00[0x170];
	Type1_170* p170;
};

class Type1_170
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
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
	virtual void V30(unsigned __int64);
};

void FUN_141bb6360();

void FUN_141cd4e00(Object* apThis, unsigned __int64 auiArg1)
{
	FUN_141bb6360();
	apThis->p170->V30(auiArg1);
}
}   // namespace f4m_141cd4e00

// @f4 0x141cd4e40
namespace f4m_141cd4e40 {
void FUN_141bb6510();

void FUN_141cd4e40(void)
{
    FUN_141bb6510();
    return;
}
}   // namespace f4m_141cd4e40

// @f4 0x141cd4e50
namespace f4m_141cd4e50 {
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

class MemoryManager
{
public:
    static MemoryManager& Instance()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    __declspec(nothrow) void* Allocate(size_t size, unsigned int alignment, bool aligned);
    void Deallocate(void* memory, bool aligned);

protected:
    static __declspec(nothrow) void UpdateInitState(char* buffer, unsigned int* fence);
};

enum MEM_CONTEXT : int
{
    kParticles = 0x3b
};

extern __declspec(thread) MEM_CONTEXT DAT_146a8c9c0;

class AutoMemContext
{
public:
    explicit AutoMemContext(MEM_CONTEXT context) : previousContext(DAT_146a8c9c0)
    {
        DAT_146a8c9c0 = context;
    }

    ~AutoMemContext()
    {
        DAT_146a8c9c0 = previousContext;
    }

private:
    MEM_CONTEXT previousContext;
};

class NiObject : public NiRefObject
{
public:
    static void* operator new(size_t size) throw()
    {
        return MemoryManager::Instance().Allocate(size, 0x10, true);
    }

    static void operator delete(void* memory)
    {
        MemoryManager::Instance().Deallocate(memory, false);
    }
};

class BSGeometry : public NiObject
{
public:
    unsigned char m_pad[0xf8];
    unsigned __int64 m_flags;
    unsigned char m_pad2[0x48];
    volatile unsigned char m_flagByte;
    unsigned char m_pad3[7];
};

class BSTriShape : public BSGeometry
{
public:
    __declspec(nothrow) BSTriShape();

private:
    unsigned char triState[16];
};

static_assert(sizeof(BSTriShape) == 368, "layout");

class BSGeometrySegmentData;
class BSGraphicsIndexBuffer;

class BSSubIndexTriShape : public BSTriShape
{
public:
    static NiObject* CreateObject();

private:
    __forceinline BSSubIndexTriShape() : BSTriShape()
    {
        spSegmentData = nullptr;
        pCustomIndexBuffer = nullptr;
        uiNumCustomIndices = 0;
        m_flagByte = 8;
    }

    BSGeometrySegmentData* spSegmentData;
    BSGraphicsIndexBuffer* pCustomIndexBuffer;
    unsigned int uiNumCustomIndices;
    unsigned char tail[12];
};

static_assert(sizeof(BSSubIndexTriShape) == 400, "layout");

// src: PC_PDB_2019 0x141cd4e50
NiObject* BSSubIndexTriShape::CreateObject()
{
    AutoMemContext context(kParticles);
    return new BSSubIndexTriShape;
}
}   // namespace f4m_141cd4e50

// @f4 0x141cd4fd0
namespace f4m_141cd4fd0 {
struct MemoryManager;
struct GeometryBuffers;
struct VertexDescription;
struct GeometryVTable;
struct SegmentReferenceVTable;
struct SegmentRange;

struct GeometrySegmentData
{
    const SegmentReferenceVTable* vtable;
    long referenceCount;
};

struct SubIndexShapeSegments
{
    GeometrySegmentData* data;
    SegmentRange* ranges;
    uint32_t rangeCount;
};

struct BSSubIndexTriShape
{
    const GeometryVTable* vtable;

    uint8_t& GeometryType()
    {
        return *(reinterpret_cast<uint8_t*>(this) + 0x158);
    }

    SubIndexShapeSegments& Segments()
    {
        return *reinterpret_cast<SubIndexShapeSegments*>(reinterpret_cast<uint8_t*>(this) + 0x170);
    }
};

extern const GeometryVTable DAT_142e314e8;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

BSSubIndexTriShape* FUN_141bb65f0(BSSubIndexTriShape* shape, GeometryBuffers* buffers,
    VertexDescription* description, uint32_t vertexCount, uint32_t triangleCount);
GeometrySegmentData* FUN_141b9c5c0(void* storage, uint32_t segmentCount, uint32_t triangleCount);
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

inline void* AllocateSegments()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return FUN_141b0efd0(&DAT_1438cc980, 0x40, 0, false);
}

BSSubIndexTriShape* FUN_141cd4fd0(BSSubIndexTriShape* shape, uint32_t triangleCount,
    uint32_t segmentCount, uint32_t vertexCount)
{
    FUN_141bb65f0(shape, 0, 0, vertexCount, triangleCount);
    shape->vtable = &DAT_142e314e8;

    void* storage = AllocateSegments();
    GeometrySegmentData* data = storage ? FUN_141b9c5c0(storage, segmentCount, triangleCount) : 0;
    shape->Segments().data = data;
    if (data)
        _InterlockedIncrement(&data->referenceCount);
    shape->Segments().ranges = 0;
    shape->Segments().rangeCount = 0;
    shape->GeometryType() = 8;
    return shape;
}
}   // namespace f4m_141cd4fd0
