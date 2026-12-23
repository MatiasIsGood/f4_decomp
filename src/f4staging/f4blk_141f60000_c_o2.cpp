// src/f4staging/f4blk_141f60000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>

// @f4 0x141f6c020
namespace f4m_141f6c020 {
void FUN_14171ccb0(void* object);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long DAT_145b02960;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI BSLimbIKModifier; REASONED destroys the object and conditionally releases its storage.
void* DeleteBSLimbIKModifier(void* object, uint32_t flags) {
    FUN_14171ccb0(object);
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 128 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(DAT_145b02960));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace f4m_141f6c020

// @f4 0x141f6c080
namespace f4m_141f6c080 {
// src: PDB 1.10.155
struct hkBool
{
    char m_bool;
};

// src: PDB 1.10.155
struct hkVector4f
{
    float x, y, z, w;
};

// src: PDB 1.10.155
struct BSLimbIKModifierCastInfo;

// src: PDB 1.10.155
struct BSILimbIKModifierSingleton
{
    virtual void dtr();
    virtual float GetConversionScaleImpl();
    virtual hkBool* ConstructPickCacheImpl(hkBool*, BSLimbIKModifierCastInfo**, const void*, const hkVector4f*, const hkVector4f*);
    virtual hkBool* CastRayImpl(hkBool*, BSLimbIKModifierCastInfo*, const hkVector4f*, const hkVector4f*, float*, hkVector4f*);
};

extern BSILimbIKModifierSingleton* DAT_145b067a0;

// BSILimbIKModifierSingleton::CastRay  // src: PDB 1.10.155
hkBool* FUN_141f6c080(hkBool* result, BSLimbIKModifierCastInfo* apCastInfo,
                      const hkVector4f* arFromWS, const hkVector4f* arToWS,
                      float* arHitFractionOut, hkVector4f* arNormalWSOut)
{
    result->m_bool = 0;
    if (DAT_145b067a0 != nullptr)
    {
        hkBool v8;
        result->m_bool = DAT_145b067a0->CastRayImpl(&v8, apCastInfo, arFromWS,
                            arToWS, arHitFractionOut, arNormalWSOut)->m_bool;
    }
    return result;
}
}   // namespace f4m_141f6c080

// @f4 0x141f6c0e0
namespace f4m_141f6c0e0 {
// FUN_141f6c0e0: reads the byte produced by the global lookup service into the caller's flag.

struct LookupVTable {
    void* reserved[2];
    bool* (__fastcall* lookup)(void* self, void* scratch, uint64_t value2, uint64_t value3, uint64_t value4, uint64_t key);
};

struct LookupService {
    LookupVTable* vtable;
};

extern LookupService* DAT_145b067a0;

bool* FUN_141f6c0e0(bool* result, uint64_t value2, uint64_t value3, uint64_t value4, uint64_t key)
{
    *result = false;
    LookupService* service = DAT_145b067a0;
    if (service != nullptr) {
        uint64_t scratch;
        *result = *service->vtable->lookup(service, &scratch, value2, value3, value4, key);
    }
    return result;
}
}   // namespace f4m_141f6c0e0

// @f4 0x141f6c190
namespace f4m_141f6c190 {
enum hkbNodeType { HKB_NODE_TYPE_BS_LOOK_AT_CAPTURE_POSE = 0x80 };

struct hkBool
{
    hkBool() {}
    hkBool(bool b) { m_bool = (char)b; }
    hkBool& operator=(bool b) { m_bool = (char)b; return *this; }
    char m_bool;
};

class hkbNode
{
public:
    hkbNode(hkbNodeType nodeType);
    virtual void Update();
protected:
    unsigned char nodeBody[0x48];
};

// src: RTTI
class hkbModifier : public hkbNode {
protected:
    hkbModifier(hkbNodeType nodeType) : hkbNode(nodeType), m_enable(true) {}
    hkBool m_enable;            // 0x50
    hkBool m_padModifier[3];
    char pad54[4];
};

// src: PC_PDB_2019 0x141f6c190
class BSLookAtCapturePoseModifier : public hkbModifier {
public:
    BSLookAtCapturePoseModifier();
private:
    int m_capturePoseEventId;           // 0x58
    hkBool m_capturePoseOnActivate;     // 0x5c
    hkBool m_capturePose;               // 0x5d
};

BSLookAtCapturePoseModifier::BSLookAtCapturePoseModifier()
    : hkbModifier(HKB_NODE_TYPE_BS_LOOK_AT_CAPTURE_POSE), m_capturePoseEventId(-1), m_capturePoseOnActivate(false), m_capturePose(false)
{
}
}   // namespace f4m_141f6c190

// @f4 0x141f6c1d0
namespace f4m_141f6c1d0 {
// src: PC_PDB_2019 0x141f6c1d0

struct hkFinishLoadedObjectFlag { int m_finishing; };
struct hkbNode { void* __ptr64 __pvtbl; };
struct hkbModifier : hkbNode {
    char pad_0x08[0x38];
    struct { char pad[3]; uint8_t m_storage; } m_type;
};
struct __declspec(align(16)) BSLookAtCapturePoseModifier : hkbModifier {
    char pad_0x48[0x50];
    BSLookAtCapturePoseModifier(hkFinishLoadedObjectFlag flag);
};
extern void __fastcall FUN_1418bb890(hkbNode* thisPtr, hkFinishLoadedObjectFlag flag);
extern const unsigned char DAT_142ea5698[];

__fastcall BSLookAtCapturePoseModifier::BSLookAtCapturePoseModifier(hkFinishLoadedObjectFlag flag) {
    FUN_1418bb890(this, flag);
    __pvtbl = const_cast<void*>(reinterpret_cast<const void*>(DAT_142ea5698));
    if (flag.m_finishing != 0) m_type.m_storage = 0x80;
}
}   // namespace f4m_141f6c1d0

// @f4 0x141f6c210
namespace f4m_141f6c210 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" extern uint32_t DAT_145b02960;
extern "C" void* FUN_141f6c940(void* mem, void* arg);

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
void* AllocAndConstruct_141f6c210(void* arg) {
    hkMemoryRouter* router = (hkMemoryRouter*)TlsGetValue(DAT_145b02960);
    void* mem = router->m_heap->blockAlloc(0x60);
    return mem ? FUN_141f6c940(mem, arg) : 0;
}
}   // namespace f4m_141f6c210

// @f4 0x141f6c260
namespace f4m_141f6c260 {
// Copies the byte at +0x5C into the byte at +0x5D.
// src: reasoned name

class ByteLagCopy_141f6c260
{
public:
    void Apply();

    char pad00[0x5C];
    unsigned char m_source;   // +0x5C
    unsigned char m_target;   // +0x5D
};

void ByteLagCopy_141f6c260::Apply()
{
    m_target = m_source;
}
}   // namespace f4m_141f6c260

// @f4 0x141f6c270
namespace f4m_141f6c270 {
class BSLookAtCapturePoseModifier;

extern char DAT_14382a4d0;  // the bone set

void FUN_1416dca50(void* context, void* set, int64_t bone, int count);

// src: RTTI (slot 21 of BSLookAtCapturePoseModifier's vtable); the function's name is not known. Registers the
// modifier's bone (+0x58, when valid) in the context with FUN_1416dca50.
void FUN_141f6c270(BSLookAtCapturePoseModifier* object, void* context)
{
    int bone = *reinterpret_cast<int*>(reinterpret_cast<char*>(object) + 0x58);
    if (bone >= 0) {
        FUN_1416dca50(context, &DAT_14382a4d0, bone, 1);
    }
}
}   // namespace f4m_141f6c270

// @f4 0x141f6c2a0
namespace f4m_141f6c2a0 {
class BSLookAtCapturePoseModifier;

extern uint8_t DAT_142dc26c1;  // the "pose captured" flag bits

// src: RTTI (slot 9 of BSLookAtCapturePoseModifier's vtable); the function's name is not known. When the event is the
// one the modifier waits for (+0x58, not -1), marks it captured (+0x5D) and sets the capture bits in the context.
void FUN_141f6c2a0(BSLookAtCapturePoseModifier* object, char* context, const int* event)
{
    char* bytes = reinterpret_cast<char*>(object);
    int id = *reinterpret_cast<int*>(bytes + 0x58);
    if (id != -1 && id == *event) {
        bytes[0x5D] = 1;
        context[0x40] |= DAT_142dc26c1;
    }
}
}   // namespace f4m_141f6c2a0

// @f4 0x141f6c940
namespace f4m_141f6c940 {
struct Object;
struct Arg1;

struct Object
{
	void** pVtable;
	char pad08[0x48];
	unsigned char u50;
	char pad51[0x7];
	unsigned int u58;
	unsigned char u5c;
	unsigned char u5d;
};

struct Arg1
{
	char pad00[0x50];
	unsigned char u50;
	char pad51[0x7];
	unsigned int u58;
	unsigned char u5c;
	unsigned char u5d;
};

extern void* DAT_142def588[];
extern void* DAT_142ea5698[];
void FUN_1418bb5a0();

Object* FUN_141f6c940(Object* apThis, Arg1* apArg1)
{
	FUN_1418bb5a0();
	apThis->pVtable = DAT_142def588;
	apThis->u50 = (unsigned char)apArg1->u50;
	apThis->pVtable = DAT_142ea5698;
	apThis->u58 = apArg1->u58;
	apThis->u5c = (unsigned char)apArg1->u5c;
	apThis->u5d = (unsigned char)apArg1->u5d;
	return apThis;
}
}   // namespace f4m_141f6c940

// @f4 0x141f6c9b0
namespace f4m_141f6c9b0 {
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
void* FUN_141f6c9b0(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace f4m_141f6c9b0

// @f4 0x141f6c9e0
namespace f4m_141f6c9e0 {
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
void FUN_141f6c9e0(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_141f6c9e0

// @f4 0x141f6ca30
namespace f4m_141f6ca30 {
void FUN_14171ccb0(void* object);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long DAT_145b02960;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI BSLookAtCapturePoseModifier; REASONED destroys the object and conditionally releases its storage.
void* DeleteBSLookAtCapturePoseModifier(void* object, uint32_t flags) {
    FUN_14171ccb0(object);
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 96 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(DAT_145b02960));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace f4m_141f6ca30

// @f4 0x141f6cc20
namespace f4m_141f6cc20 {
// src: RTTI (BSLookAtModifier : hkbModifier : hkbNode) and Havok's serialization shape: the
// hkFinishLoadedObjectFlag constructor. Rebuilds the node part (FUN_1418bb890) and the bone data at +0x60
// (FUN_141f77970), resets the runtime look-at state, clears the node flags (+0x30), and when the object is being
// finished, sets the node type 0x74 (+0x43).

// src: Havok (hkFinishLoadedObjectFlag)
struct hkFinishLoadedObjectFlag
{
    int m_finishing;
};

class hkbNode;
void FUN_1418bb890(hkbNode* node, hkFinishLoadedObjectFlag flag) throw();   // hkbNode(hkFinishLoadedObjectFlag)

// src: Havok (hkbNode)
class __declspec(novtable) hkbNode
{
public:
    hkbNode(hkFinishLoadedObjectFlag flag) { FUN_1418bb890(this, flag); }
    virtual ~hkbNode();

    char unk08[0x30 - 0x08];
    uint64_t flags;   // 30
    char unk38[0x43 - 0x38];
    uint8_t m_type;   // 43
    char unk44[0x50 - 0x44];
};

// src: Havok (hkbModifier)
class __declspec(novtable) hkbModifier : public hkbNode
{
public:
    hkbModifier(hkFinishLoadedObjectFlag flag) : hkbNode(flag) {}

    bool m_enable;   // 50
};

struct BoneData141f6cc20
{
    BoneData141f6cc20(hkFinishLoadedObjectFlag flag) { FUN_141f77970(flag); }
    void FUN_141f77970(hkFinishLoadedObjectFlag flag) throw();

    char unk000[0x2fd - 0x60];
};

struct LookAtFlags141f6cc20
{
    LookAtFlags141f6cc20() : active(false), lookAtTarget(false), targetFound(false) {}

    bool active;          // 00
    bool lookAtTarget;    // 01
    bool targetFound;     // 02
};

struct LookAtWeight141f6cc20
{
    LookAtWeight141f6cc20() : weight(1.0f), started(false) {}

    float weight;         // 00
    bool started;         // 04
};

struct LookAtTarget141f6cc20
{
    LookAtTarget141f6cc20() : position(_mm_setzero_ps()) {}

    __m128 position;      // 00
};

// src: RTTI (BSLookAtModifier)
class BSLookAtModifier : public hkbModifier
{
public:
    BSLookAtModifier(hkFinishLoadedObjectFlag flag);
    virtual ~BSLookAtModifier();

    char unk58[0x60 - 0x58];
    BoneData141f6cc20 bones;      // 060
    LookAtFlags141f6cc20 state;   // 2fd
    LookAtWeight141f6cc20 blend;  // 300
    int32_t eventCount;           // 308
    bool eventSent;               // 30c
    LookAtTarget141f6cc20 target; // 310
    bool hasTargetPosition;       // 320
};

BSLookAtModifier::BSLookAtModifier(hkFinishLoadedObjectFlag flag)
    : hkbModifier(flag), bones(flag), eventCount(0), eventSent(false), hasTargetPosition(false)
{
    flags = 0;
    if (flag.m_finishing)
        m_type = 0x74;
}
}   // namespace f4m_141f6cc20
