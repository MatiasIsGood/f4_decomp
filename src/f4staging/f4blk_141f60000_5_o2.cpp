// src/f4staging/f4blk_141f60000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <emmintrin.h>
#include <stdint.h>
#include "hkPlanarPrelude.h"
#include <atomic>
#include <xmmintrin.h>

// @f4 0x141f65030
namespace f4m_141f65030 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" extern uint32_t DAT_145b02960;
extern "C" void* FUN_141f650a0(void* mem, void* arg);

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
void* AllocAndConstruct_141f65030(void* arg) {
    hkMemoryRouter* router = (hkMemoryRouter*)TlsGetValue(DAT_145b02960);
    void* mem = router->m_heap->blockAlloc(0x80);
    return mem ? FUN_141f650a0(mem, arg) : 0;
}
}   // namespace f4m_141f65030

// @f4 0x141f65080
namespace f4m_141f65080 {
// Four floats (a colour or a vector of four).
struct Float4
{
	float m_x;
	float m_y;
	float m_z;
	float m_w;
};

// An object keeping a present and a previous value of four floats.
struct Float4History
{
	uint64_t m_unk00;
	uint64_t m_unk08;
	uint64_t m_unk10;
	uint64_t m_unk18;
	uint64_t m_unk20;
	uint64_t m_unk28;
	uint64_t m_unk30;
	uint64_t m_unk38;
	uint64_t m_unk40;
	uint64_t m_unk48;
	uint64_t m_unk50;
	uint64_t m_unk58;
	Float4 m_current;
	Float4 m_previous;

	void FUN_141f65080();
};

// Keeps the present value as the previous one.
void Float4History::FUN_141f65080()
{
	m_previous = m_current;
}
}   // namespace f4m_141f65080

// @f4 0x141f650a0
namespace f4m_141f650a0 {
uint64_t FUN_1418bb5a0();

extern unsigned char DAT_142def588[];
extern unsigned char DAT_142ea4598[];

uint64_t FUN_141f650a0(uint64_t arg1, uint64_t arg2)
{
    FUN_1418bb5a0();
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142def588);
    const uint8_t value3 = *reinterpret_cast<const uint8_t*>(arg2 + 0x50);
    *reinterpret_cast<uint8_t*>(arg1 + 0x50) = static_cast<uint8_t>(static_cast<uint32_t>(value3));
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142ea4598);
    const __m128 value6 = _mm_load_ps(reinterpret_cast<const float*>(arg2 + 0x60));
    _mm_store_ps(reinterpret_cast<float*>(arg1 + 0x60), value6);
    const uint32_t value8 = *reinterpret_cast<const uint32_t*>(arg2 + 0x70);
    *reinterpret_cast<uint32_t*>(arg1 + 0x70) = value8;
    const uint32_t value10 = *reinterpret_cast<const uint32_t*>(arg2 + 0x74);
    *reinterpret_cast<uint32_t*>(arg1 + 0x74) = value10;
    const uint32_t value12 = *reinterpret_cast<const uint32_t*>(arg2 + 0x78);
    *reinterpret_cast<uint32_t*>(arg1 + 0x78) = value12;
    const uint32_t value14 = *reinterpret_cast<const uint32_t*>(arg2 + 0x7c);
    *reinterpret_cast<uint64_t*>(arg1 + 0x30) = (*reinterpret_cast<const uint64_t*>(arg1 + 0x30) | 2);
    *reinterpret_cast<uint32_t*>(arg1 + 0x7c) = value14;
    return arg1;
}
}   // namespace f4m_141f650a0

// @f4 0x141f65120
namespace f4m_141f65120 {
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
void* FUN_141f65120(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace f4m_141f65120

// @f4 0x141f65150
namespace f4m_141f65150 {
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
void FUN_141f65150(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_141f65150

// @f4 0x141f651a0
namespace f4m_141f651a0 {
void FUN_14171ccb0(void* object);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long DAT_145b02960;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI BSDecomposeVectorModifier; REASONED destroys the object and conditionally releases its storage.
void* DeleteBSDecomposeVectorModifier(void* object, uint32_t flags) {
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
}   // namespace f4m_141f651a0

// @f4 0x141f65200
namespace f4m_141f65200 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x48];
    unsigned char m50; // +0x50
    uint8_t pad51[0x7];
    unsigned int m58; // +0x58
    uint8_t m5c;
    uint8_t m5c_hi; // +0x5c
};

extern unsigned char DAT_142ea4678[];
void FUN_1418bb520(void*, int);

void* FUN_141f65200(Object* apArg1)
{
    FUN_1418bb520(apArg1, 0x81);
    apArg1->m50 = 1;
    (&apArg1->m0)[0] = DAT_142ea4678;
    (&apArg1->m58)[0] = 0xffffffff;
    (&apArg1->m5c)[0] = 0x0; apArg1->m5c_hi = 0x0;
    return apArg1;
}
}   // namespace f4m_141f65200

// @f4 0x141f65240
namespace f4m_141f65240 {
class hkFinishLoadedObjectFlag
{
public:
    int m_finishing;
};

class hkbNode
{
public:
    hkbNode(hkFinishLoadedObjectFlag flag);
    virtual ~hkbNode();

    unsigned char m_padding08_43[0x43 - 0x08];
    unsigned char m_flagsByte;
    unsigned char m_padding44_50[0x50 - 0x44];
};

class BSDirectAtCapturePoseModifier : public hkbNode
{
public:
    BSDirectAtCapturePoseModifier(hkFinishLoadedObjectFlag flag);
};

// src: PC_PDB_2019 0x141f65240
BSDirectAtCapturePoseModifier::BSDirectAtCapturePoseModifier(hkFinishLoadedObjectFlag flag)
    : hkbNode(flag)
{
    if (flag.m_finishing)
    {
        m_flagsByte = 0x81;
    }
}
}   // namespace f4m_141f65240

// @f4 0x141f65280
namespace f4m_141f65280 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" extern uint32_t DAT_145b02960;
extern "C" void* FUN_141f656e0(void* mem, void* arg);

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
void* AllocAndConstruct_141f65280(void* arg) {
    hkMemoryRouter* router = (hkMemoryRouter*)TlsGetValue(DAT_145b02960);
    void* mem = router->m_heap->blockAlloc(0x60);
    return mem ? FUN_141f656e0(mem, arg) : 0;
}
}   // namespace f4m_141f65280

// @f4 0x141f652d0
namespace f4m_141f652d0 {
// src: RTTI
// BSDirectAtCapturePoseModifier, virtual function slot 7.
// Layout: vtable pointer at 0x00, state bytes at 0x5C/0x5D.

class BSDirectAtCapturePoseModifier
{
public:
    virtual int FUN_141f652d0();

    int unk08;
    int unk0C;
    int unk10;
    int unk14;
    int unk18;
    int unk1C;
    int unk20;
    int unk24;
    int unk28;
    int unk2C;
    int unk30;
    int unk34;
    int unk38;
    int unk3C;
    int unk40;
    int unk44;
    int unk48;
    int unk4C;
    int unk50;
    int unk54;
    int unk58;
    unsigned char unk5C;
    unsigned char unk5D;
};

static_assert(offsetof(BSDirectAtCapturePoseModifier, unk5C) == 0x5C, "");
static_assert(offsetof(BSDirectAtCapturePoseModifier, unk5D) == 0x5D, "");

// Reads one byte of state and copies it to the adjacent byte, returning the value.
int BSDirectAtCapturePoseModifier::FUN_141f652d0()
{
    int result = unk5C;
    unk5D = result;
    return result;
}
}   // namespace f4m_141f652d0

// @f4 0x141f652e0
namespace f4m_141f652e0 {
class BSDirectAtCapturePoseModifier;

extern char DAT_14382a4d0;  // the bone set

void FUN_1416dca50(void* context, void* set, int64_t bone, int count);

// src: RTTI (slot 21 of BSDirectAtCapturePoseModifier's vtable); the function's name is not known. Registers the
// modifier's bone (+0x58, when valid) in the context with FUN_1416dca50.
void FUN_141f652e0(BSDirectAtCapturePoseModifier* object, void* context)
{
    int bone = *reinterpret_cast<int*>(reinterpret_cast<char*>(object) + 0x58);
    if (bone >= 0) {
        FUN_1416dca50(context, &DAT_14382a4d0, bone, 1);
    }
}
}   // namespace f4m_141f652e0

// @f4 0x141f65310
namespace f4m_141f65310 {
class BSDirectAtCapturePoseModifier;

extern uint8_t DAT_142dc26c1;  // the "pose captured" flag bits

// src: RTTI (slot 9 of BSDirectAtCapturePoseModifier's vtable); the function's name is not known. When the event is
// the one the modifier waits for (+0x58, not -1), marks it captured (+0x5D) and sets the capture bits in the context.
void FUN_141f65310(BSDirectAtCapturePoseModifier* object, char* context, const int* event)
{
    char* bytes = reinterpret_cast<char*>(object);
    int id = *reinterpret_cast<int*>(bytes + 0x58);
    if (id != -1 && id == *event) {
        bytes[0x5D] = 1;
        context[0x40] |= DAT_142dc26c1;
    }
}
}   // namespace f4m_141f65310

// @f4 0x141f656e0
namespace f4m_141f656e0 {
// src: RTTI (BSDirectAtCapturePoseModifier vftable at 0x142ea4678); copy
// constructor of the Havok behavior modifier.

extern "C" char DAT_142def588[];  // ??_7hkbModifier@@6B@
extern "C" char DAT_142ea4678[];  // ??_7BSDirectAtCapturePoseModifier@@6B@

// Base node copy constructor.
extern "C" void FUN_1418bb5a0(void* self, const void* other);

struct hkbNode
{
    uint8_t m_auData[0x50];

    hkbNode(const hkbNode& other)
    {
        FUN_1418bb5a0(this, &other);
    }
};

struct __declspec(align(8)) hkbModifier : hkbNode
{
    uint8_t m_bFlag50;      // 0x50
    uint8_t m_auPadding[7]; // 0x51..0x57

    hkbModifier(const hkbModifier& other)
        : hkbNode(other)
    {
        *(char**)this = DAT_142def588;
        m_bFlag50 = other.m_bFlag50;
    }
};

struct BSDirectAtCapturePoseModifier : hkbModifier
{
    int32_t m_iValue58;  // 0x58
    uint8_t m_bFlag5c;   // 0x5c
    uint8_t m_bFlag5d;   // 0x5d

    BSDirectAtCapturePoseModifier(const BSDirectAtCapturePoseModifier& other);
};

BSDirectAtCapturePoseModifier::BSDirectAtCapturePoseModifier(
    const BSDirectAtCapturePoseModifier& other)
    : hkbModifier(other)
{
    *(char**)this = DAT_142ea4678;
    m_iValue58 = other.m_iValue58;
    m_bFlag5c = other.m_bFlag5c;
    m_bFlag5d = other.m_bFlag5d;
}
}   // namespace f4m_141f656e0

// @f4 0x141f65750
namespace f4m_141f65750 {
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
void* FUN_141f65750(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace f4m_141f65750

// @f4 0x141f65780
namespace f4m_141f65780 {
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
void FUN_141f65780(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_141f65780

// @f4 0x141f657d0
namespace f4m_141f657d0 {
void FUN_14171ccb0(void* object);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long DAT_145b02960;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI BSDirectAtCapturePoseModifier; REASONED destroys the object and conditionally releases its storage.
void* DeleteBSDirectAtCapturePoseModifier(void* object, uint32_t flags) {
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
}   // namespace f4m_141f657d0

// @f4 0x141f65830
namespace f4m_141f65830 {
// src: PC_PDB_2019 0x141f65830
// BSDirectAtModifier::BSDirectAtModifier()
// Default state of the direct-at behaviour modifier: aiming limits, gains,
// bone indices and the identity reference transforms it works from.


// Identity rotation and unit scale of the Havok math library, and the local
// direction the modifier starts from.
extern const __m128 DAT_143828650;   // (0, 0, 0, 1)
extern const __m128 DAT_143828480;   // (1, 1, 1, 1)

enum hkbNodeType
{
    HKB_NODE_TYPE_DIRECT_AT_MODIFIER = 0x6a
};

class hkbNode
{
public:
    hkbNode(hkbNodeType type);
    virtual ~hkbNode();

    char m_nodeState[0x48];
};

class hkbModifier : public hkbNode
{
public:
    hkbModifier(hkbNodeType type) : hkbNode(type)
    {
        m_enable = true;
    }

    hkBool m_enable;   // 0x50
};

class BSDirectAtModifier : public hkbModifier
{
public:
    enum TARGET
    {
        TARGET_NONE = 0
    };

    enum CONTEXT
    {
        CONTEXT_NONE = 0
    };

    BSDirectAtModifier();

    hkBool m_directAtOn;                            // 0x058
    hkEnum<TARGET, signed char> m_target;           // 0x059
    hkEnum<CONTEXT, signed char> m_context;         // 0x05a
    short m_sourceBoneIndex;                        // 0x05c
    hkBool m_offsetsCharacterRelative;              // 0x05e
    short m_startBoneIndex;                         // 0x060
    short m_endBoneIndex;                           // 0x062
    float m_limitHeadingDegreesCCW;                 // 0x064
    float m_limitHeadingDegreesCW;                  // 0x068
    float m_limitPitchDegreesUp;                    // 0x06c
    float m_limitPitchDegreesDown;                  // 0x070
    float m_onGain;                                 // 0x074
    float m_offGain;                                // 0x078
    float m_onLeadIn;                               // 0x07c
    float m_offLeadIn;                              // 0x080
    float m_initialHeadingOffset;                   // 0x084
    float m_initialPitchOffset;                     // 0x088
    float m_initialGain;                            // 0x08c
    hkBool m_allowSourceBonePoseCapture;            // 0x090
    float m_sourceBonePoseCaptureBlendGain;         // 0x094
    int m_useCurrentSourceBonePoseEventId;          // 0x098
    hkBool m_counteractSourceBoneWorldSpaceDelta;   // 0x09c
    int m_snapToTargetEventId;                      // 0x0a0
    float m_directAtCameraX;                        // 0x0a4
    float m_directAtCameraY;                        // 0x0a8
    float m_directAtCameraZ;                        // 0x0ac
    hkBool m_drawDebugInfo;                         // 0x0b0
    hkBool m_active;                                // 0x0b1
    float m_currentHeadingOffset;                   // 0x0b4
    float m_currentPitchOffset;                     // 0x0b8
    float m_currentGain;                            // 0x0bc
    hkBool m_firstModify;                           // 0x0c0
    float m_headingOffset;                          // 0x0c4
    float m_pitchOffset;                            // 0x0c8
    hkBool m_buseSourceBonePoseCapture;             // 0x0cc
    float m_sourceBonePoseGain;                     // 0x0d0
    hkQsTransformf m_sourceBonePoseCapture;         // 0x0e0
    hkQsTransformf m_sourceBonePose;                // 0x110
    hkVector4f m_sourceBoneDirWS;                   // 0x140
    hkBool m_snapToTarget;                          // 0x150
    float m_timeStep;                               // 0x154
    hkBool m_directAtTarget;                        // 0x158
    hkVector4f m_targetLocation;                    // 0x160
    hkQsTransformf m_worldTransform;                // 0x170
    hkArray<short, hkContainerHeapAllocator> m_boneChainIndices;   // 0x1a0
};

static __forceinline hkQsTransformf IdentityTransform()
{
    hkQsTransformf transform;
    transform.m_translation.m_quad = _mm_setzero_ps();
    transform.m_rotation.m_vec.m_quad = DAT_143828650;
    transform.m_scale.m_quad = DAT_143828480;
    return transform;
}

BSDirectAtModifier::BSDirectAtModifier()
    : hkbModifier(HKB_NODE_TYPE_DIRECT_AT_MODIFIER)
    , m_directAtOn(true)
    , m_target(TARGET_NONE)
    , m_context(CONTEXT_NONE)
    , m_sourceBoneIndex(-1)
    , m_offsetsCharacterRelative(true)
    , m_startBoneIndex(-1)
    , m_endBoneIndex(-1)
    , m_limitHeadingDegreesCCW(90.0f)
    , m_limitHeadingDegreesCW(90.0f)
    , m_limitPitchDegreesUp(90.0f)
    , m_limitPitchDegreesDown(90.0f)
    , m_onGain(0.05f)
    , m_offGain(0.05f)
    , m_onLeadIn(1.0f)
    , m_offLeadIn(1.0f)
    , m_initialHeadingOffset(0.0f)
    , m_initialPitchOffset(0.0f)
    , m_initialGain(0.0f)
    , m_allowSourceBonePoseCapture(true)
    , m_sourceBonePoseCaptureBlendGain(0.05f)
    , m_useCurrentSourceBonePoseEventId(-1)
    , m_counteractSourceBoneWorldSpaceDelta(false)
    , m_snapToTargetEventId(-1)
    , m_directAtCameraX(0.0f)
    , m_directAtCameraY(0.0f)
    , m_directAtCameraZ(0.0f)
    , m_drawDebugInfo(false)
    , m_active(false)
    , m_currentHeadingOffset(0.0f)
    , m_currentPitchOffset(0.0f)
    , m_currentGain(0.0f)
    , m_firstModify(true)
    , m_headingOffset(0.0f)
    , m_pitchOffset(0.0f)
    , m_buseSourceBonePoseCapture(false)
    , m_sourceBonePoseGain(1.0f)
    , m_sourceBonePoseCapture(IdentityTransform())
    , m_sourceBonePose(IdentityTransform())
    , m_sourceBoneDirWS(hkVector4f(0.0f, 1.0f, 0.0f, 0.0f))
    , m_snapToTarget(false)
    , m_timeStep(0.0f)
    , m_directAtTarget(false)
    , m_targetLocation(hkVector4f(0.0f, 0.0f, 0.0f, 0.0f))
    , m_worldTransform(IdentityTransform())
{
}
}   // namespace f4m_141f65830

// @f4 0x141f659e0
namespace f4m_141f659e0 {
class hkbVariableBindingSet : public hkReferencedObject {};
class hkbBindable : public hkReferencedObject {
public:
 hkRefPtr<hkbVariableBindingSet> m_variableBindingSet;
 hkArray<hkbBindable*> m_cachedBindables;
 hkBool m_areBindablesCached,m_hasEnableChanged;
};
enum hkbNodeType { NODE_BS_LOOK_AT_MODIFIER=116 };
class hkbNodeInfo;
class hkbNode : public hkbBindable {
public:
 enum CloneState { CLONE_DEFAULT=0 };
 hkbNode(hkbNodeType);
 hkbNode(hkFinishLoadedObjectFlag);
 hkUlong m_userData;
 hkStringPtr m_name;
 hkUint16 m_id;
 hkEnum<CloneState,signed char> m_cloneState;
 hkEnum<hkbNodeType,unsigned char> m_type;
 hkbNodeInfo* m_nodeInfo;
};
class hkbModifier : public hkbNode {
public:
 hkbModifier(hkbNodeType type):hkbNode(type),m_enable(true) {}
 hkbModifier(hkFinishLoadedObjectFlag flag):hkbNode(flag) {}
 hkBool m_enable,m_padModifier[3];
};
class BSDirectAtModifier : public hkbModifier {
public:
 enum TARGET { TARGET_DEFAULT=0 }; enum CONTEXT { CONTEXT_DEFAULT=0 };
 BSDirectAtModifier(hkFinishLoadedObjectFlag);
 virtual ~BSDirectAtModifier();
 hkBool m_directAtOn;
 hkEnum<TARGET,signed char> m_target;
 hkEnum<CONTEXT,signed char> m_context;
 short m_sourceBoneIndex;
 hkBool m_offsetsCharacterRelative;
 short m_startBoneIndex;
 short m_endBoneIndex;
 float m_limitHeadingDegreesCCW;
 float m_limitHeadingDegreesCW;
 float m_limitPitchDegreesUp;
 float m_limitPitchDegreesDown;
 float m_onGain;
 float m_offGain;
 float m_onLeadIn;
 float m_offLeadIn;
 float m_initialHeadingOffset;
 float m_initialPitchOffset;
 float m_initialGain;
 hkBool m_allowSourceBonePoseCapture;
 float m_sourceBonePoseCaptureBlendGain;
 int m_useCurrentSourceBonePoseEventId;
 hkBool m_counteractSourceBoneWorldSpaceDelta;
 int m_snapToTargetEventId;
 float m_directAtCameraX;
 float m_directAtCameraY;
 float m_directAtCameraZ;
 hkBool m_drawDebugInfo;
 hkBool m_active;
 float m_currentHeadingOffset;
 float m_currentPitchOffset;
 float m_currentGain;
 hkBool m_firstModify;
 float m_headingOffset;
 float m_pitchOffset;
 hkBool m_buseSourceBonePoseCapture;
 float m_sourceBonePoseGain;
 hkQsTransformf m_sourceBonePoseCapture;
 hkQsTransformf m_sourceBonePose;
 hkVector4f m_sourceBoneDirWS;
 hkBool m_snapToTarget;
 float m_timeStep;
 hkBool m_directAtTarget;
 hkVector4f m_targetLocation;
 hkQsTransformf m_worldTransform;
 hkArray<short> m_boneChainIndices;
};
static_assert(sizeof(BSDirectAtModifier)==432,"modifier layout");
// src: PC_PDB_2019 0x141f659e0
BSDirectAtModifier::BSDirectAtModifier(hkFinishLoadedObjectFlag flag):hkbModifier(flag),
 m_firstModify(true),m_headingOffset(0),m_pitchOffset(0),m_buseSourceBonePoseCapture(false),
 m_sourceBonePoseGain(1),m_sourceBonePoseCapture(hkQsTransformf::IDENTITY),m_sourceBonePose(hkQsTransformf::IDENTITY),
 m_sourceBoneDirWS(0,1,0,0),m_snapToTarget(false),m_timeStep(0),m_directAtTarget(false),
 m_targetLocation(0,0,0,0),m_worldTransform(hkQsTransformf::IDENTITY),m_boneChainIndices(flag)
{
 if(flag.m_finishing) m_type=static_cast<hkbNodeType>(106);
}

}   // namespace f4m_141f659e0

// @f4 0x141f65ad0
namespace f4m_141f65ad0 {
float FUN_141f65ad0(uint64_t arg1)
{
    const uint8_t value1 = *reinterpret_cast<const uint8_t*>(arg1 + 0x50);
    const float value2 = *reinterpret_cast<const float*>(arg1 + 0x84);
    const float value3 = *reinterpret_cast<const float*>(arg1 + 0x88);
    *reinterpret_cast<uint8_t*>(arg1 + 0xb1) = static_cast<uint8_t>(static_cast<uint32_t>(value1));
    const uint32_t value5 = *reinterpret_cast<const uint32_t*>(arg1 + 0x8c);
    *reinterpret_cast<float*>(arg1 + 0xc4) = value2;
    *reinterpret_cast<float*>(arg1 + 0xc8) = value3;
    *reinterpret_cast<float*>(arg1 + 0xb4) = value2;
    *reinterpret_cast<uint32_t*>(arg1 + 0xbc) = value5;
    *reinterpret_cast<float*>(arg1 + 0xb8) = value3;
    return value3;
}
}   // namespace f4m_141f65ad0

// @f4 0x141f65b20
namespace f4m_141f65b20 {
struct Cls_141f65b20 {
    uint8_t unk00[0xb1];
    uint8_t unk_b1;
    uint8_t unk_b2[2];
    uint32_t unk_b4;
    uint64_t unk_b8;
    uint8_t unk_c0;
    uint8_t unk_c1[3];
    uint32_t unk_c4;
    uint32_t unk_c8;
    uint8_t unk_cc[0x88];
    uint32_t unk_154;
};

extern "C" void FUN_141f65b20(Cls_141f65b20* self)
{
    uint32_t zero = 0;
    self->unk_b1 = 0;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    self->unk_154 = zero;
    self->unk_b8 = 0;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    self->unk_c0 = 1;
    self->unk_c4 = zero;
    self->unk_c8 = zero;
    self->unk_b4 = zero;
}
}   // namespace f4m_141f65b20

// @f4 0x141f65b60
namespace f4m_141f65b60 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" extern uint32_t DAT_145b02960;
extern "C" void* FUN_141f65f80(void* mem, void* arg);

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
void* AllocAndConstruct_141f65b60(void* arg) {
    hkMemoryRouter* router = (hkMemoryRouter*)TlsGetValue(DAT_145b02960);
    void* mem = router->m_heap->blockAlloc(0x1b0);
    return mem ? FUN_141f65f80(mem, arg) : 0;
}
}   // namespace f4m_141f65b60

// @f4 0x141f65bb0
namespace f4m_141f65bb0 {
struct Object;

struct Object
{
	char pad00[0x98];
	int u98;
	char pad9c[0x4];
	int ua0;
};

extern char DAT_14382a4d0[];
void FUN_1416dca50(unsigned __int64, void*, unsigned __int64, unsigned int);

void FUN_141f65bb0(Object* apThis, unsigned __int64 auiArg1)
{
	int v0 = apThis->u98;
	if ((int)((unsigned int)v0) >= 0)
	{
	FUN_1416dca50(auiArg1, DAT_14382a4d0, v0, 1);
	}
	int v1 = apThis->ua0;
	if ((int)((unsigned int)v1) >= 0)
	{
	FUN_1416dca50(auiArg1, DAT_14382a4d0, v1, 1);
	}
}
}   // namespace f4m_141f65bb0

// @f4 0x141f65c20
namespace f4m_141f65c20 {
extern "C" uint8_t DAT_142dc26c1;

extern "C" void FUN_141f65c20(uint8_t* self, uint8_t* obj, uint32_t* id)
{
    uint32_t a = *reinterpret_cast<uint32_t*>(self + 0x98);
    if (a != 0xFFFFFFFF && a == *id) {
        self[0xCC] = 0;
        *reinterpret_cast<uint32_t*>(self + 0xD0) = 0;
        obj[0x40] |= DAT_142dc26c1;
        return;
    }
    uint32_t b = *reinterpret_cast<uint32_t*>(self + 0xA0);
    if (b != 0xFFFFFFFF && b == *id) {
        self[0x150] = 1;
    }
}
}   // namespace f4m_141f65c20

// @f4 0x141f65c70
namespace f4m_141f65c70 {
class hkaSkeleton {
public:
    uint64_t m_unk00;           // meaning unknown
    uint64_t m_unk08;
    hkStringPtr m_name;
};

class hkaSkeletonUtils {
public:
    static hkBool getBoneChain(const hkaSkeleton& skeleton, hkInt16 startBone, hkInt16 endBone, hkArray<hkInt16, hkContainerHeapAllocator>& boneChain);
};

class hkbCharacterSetup {
public:
    uint64_t m_unk00;
    uint64_t m_unk08;
    uint64_t m_unk10;
    uint64_t m_unk18;
    hkaSkeleton* m_animationSkeleton;
};

class hkbCharacter {
public:
    uint64_t m_unk00;
    uint64_t m_unk08;
    uint64_t m_unk10;
    uint64_t m_unk18;
    uint64_t m_unk20;
    uint64_t m_unk28;
    uint64_t m_unk30;
    uint64_t m_unk38;
    uint64_t m_unk40;
    uint64_t m_unk48;
    uint64_t m_unk50;
    uint64_t m_unk58;
    uint64_t m_unk60;
    uint64_t m_unk68;
    uint64_t m_unk70;
    hkbCharacterSetup* m_setup;
};

class hkbContext {
public:
    hkbCharacter* m_character;
};

// Source of the direct-at target.  Name and slot meanings are guesses.
class hkbDirectAtTargetProvider {
public:
    virtual void unusedSlot0();
    virtual void getTarget(const hkbContext& context, int targetContext, hkBool& directAtTarget, hkVector4f& targetLocation, hkQsTransformf& worldTransform);
    virtual void adjustTarget(const hkbContext& context, hkVector4f& targetLocation);
};

class hkbModifier {
public:
    virtual void update(const hkbContext& context, float timestep);
    uint64_t m_unk08;
    uint64_t m_unk10;
    uint64_t m_unk18;
    uint64_t m_unk20;
    uint64_t m_unk28;
    uint64_t m_unk30;
    uint64_t m_unk38;
    uint64_t m_unk40;
    uint64_t m_unk48;
    hkBool m_enable;
};

class BSDirectAtModifier : public hkbModifier {
public:
    hkBool m_directAtOn;   // 0x58
    int8_t m_target;   // 0x59
    int8_t m_context;   // 0x5A
    int16_t m_sourceBoneIndex;   // 0x5C
    hkBool m_offsetsCharacterRelative;   // 0x5E
    int16_t m_startBoneIndex;   // 0x60
    int16_t m_endBoneIndex;   // 0x62
    float m_limitHeadingDegreesCCW;   // 0x64
    float m_limitHeadingDegreesCW;   // 0x68
    float m_limitPitchDegreesUp;   // 0x6C
    float m_limitPitchDegreesDown;   // 0x70
    float m_onGain;   // 0x74
    float m_offGain;   // 0x78
    float m_onLeadIn;   // 0x7C
    float m_offLeadIn;   // 0x80
    float m_initialHeadingOffset;   // 0x84
    float m_initialPitchOffset;   // 0x88
    float m_initialGain;   // 0x8C
    hkBool m_allowSourceBonePoseCapture;   // 0x90
    float m_sourceBonePoseCaptureBlendGain;   // 0x94
    int m_useCurrentSourceBonePoseEventId;   // 0x98
    hkBool m_counteractSourceBoneWorldSpaceDelta;   // 0x9C
    int m_snapToTargetEventId;   // 0xA0
    float m_directAtCameraX;   // 0xA4
    float m_directAtCameraY;   // 0xA8
    float m_directAtCameraZ;   // 0xAC
    hkBool m_drawDebugInfo;   // 0xB0
    hkBool m_active;   // 0xB1
    float m_currentHeadingOffset;   // 0xB4
    float m_currentPitchOffset;   // 0xB8
    float m_currentGain;   // 0xBC
    hkBool m_firstModify;   // 0xC0
    float m_headingOffset;   // 0xC4
    float m_pitchOffset;   // 0xC8
    hkBool m_buseSourceBonePoseCapture;   // 0xCC
    float m_sourceBonePoseGain;   // 0xD0
    hkQsTransformf m_sourceBonePoseCapture;   // 0xE0
    hkQsTransformf m_sourceBonePose;   // 0x110
    hkVector4f m_sourceBoneDirWS;   // 0x140
    hkBool m_snapToTarget;   // 0x150
    float m_timeStep;   // 0x154
    hkBool m_directAtTarget;   // 0x158
    hkVector4f m_targetLocation;   // 0x160
    hkQsTransformf m_worldTransform;   // 0x170
    hkArray<hkInt16, hkContainerHeapAllocator> m_boneChainIndices;   // 0x1A0

    virtual void update(const hkbContext& context, float timestep);
};

extern hkbDirectAtTargetProvider* DAT_145b06908;
extern const char DAT_142ea4830[];

// src: PC_PDB_2019 0x141f65c70
void BSDirectAtModifier::update(const hkbContext& context, float timestep)
{
    m_active = m_enable;
    m_timeStep = timestep;

    switch (m_target) {
    case 0:
        if (DAT_145b06908) {
            DAT_145b06908->getTarget(context, m_context, m_directAtTarget, m_targetLocation, m_worldTransform);
        }
        break;
    case 1:
        m_directAtTarget = true;
        m_targetLocation.set(m_directAtCameraX, m_directAtCameraY, m_directAtCameraZ, 0.0f);
        m_worldTransform = hkQsTransformf(hkQsTransformf::IDENTITY);
        break;
    }

    if (m_directAtTarget && DAT_145b06908) {
        DAT_145b06908->adjustTarget(context, m_targetLocation);
    }

    const hkaSkeleton* skeleton = context.m_character->m_setup->m_animationSkeleton;
    if (skeleton) {
        m_boneChainIndices.clear();
        if (!hkaSkeletonUtils::getBoneChain(*skeleton, m_startBoneIndex, m_endBoneIndex, m_boneChainIndices)) {
            char pwarning[512];
            hkString::sprintf(pwarning, DAT_142ea4830, skeleton->m_name.cString());
        }
    }
}
}   // namespace f4m_141f65c70

// @f4 0x141f65de0
namespace f4m_141f65de0 {
// src: PC_PDB_2019 0x141f65de0
// virtual void BSDirectAtModifier::modify(const hkbContext& context, hkbGeneratorOutput& inOut)
// (Havok/Behavior/Custom/Modifier/BSDirectAt/BSDirectAtModifier.cpp): captures the source bone's pose from the
// generator output when capture is allowed, then runs the shared direct-at update, inside a Havok timer.

class hkaSkeleton;
// src: Havok (hkMonitorStream, reduced: the timer list commands)
class hkMonitorStream;
// hkMonitorStream::m_instance
extern hkThreadLocalData<hkMonitorStream*> DAT_145b02f18;

class hkMonitorStream
{
public:
    struct Command
    {
        const char* m_commandAndMonitor;
    };

    struct TimerCommand : public Command
    {
        void setTime() { m_time0 = (unsigned int)__rdtsc(); }

        unsigned int m_time0;
    };

    struct TimerBeginListCommand : public TimerCommand
    {
        const char* m_nameOfFirstSplit;
    };

    static hkMonitorStream& getInstance() { return *DAT_145b02f18.getData(); }

    char* getEnd() { return m_end; }
    void setEnd(char* ptr) { m_end = ptr; }
    bool memoryAvailable() const { return m_end < m_capacityMinus16; }

    // HK_TIMER_SPLIT_LIST / HK_TIMER_END_LIST
    void timerCommand(const char* commandAndName)
    {
        if (memoryAvailable())
        {
            TimerCommand* h = reinterpret_cast<TimerCommand*>(getEnd());
            h->m_commandAndMonitor = commandAndName;
            h->setTime();
            setEnd(reinterpret_cast<char*>(h + 1));
        }
    }

    char* m_start;              // 00
    char* m_end;                // 08
    char* m_capacity;           // 10
    char* m_capacityMinus16;    // 18
};

// src: Havok (hkbGeneratorOutput, reduced)
class hkbGeneratorOutput
{
public:
    enum StandardTracks
    {
        TRACK_WORLD_FROM_MODEL = 0,
        TRACK_EXTRACTED_MOTION = 1,
        TRACK_POSE = 2,
        TRACK_FLOAT_SLOTS = 3,
        TRACK_SOURCE_BONE_POSE = 4,   // reasoned name: per-bone transforms read for the source bone capture
    };

    enum TrackFlags
    {
        TRACK_FLAG_INVALID = 0x10,    // reasoned name
    };

    struct TrackHeader
    {
        short m_capacity;           // 00
        short m_numData;            // 02
        short m_dataOffset;         // 04
        short m_elementSizeBytes;   // 06
        float m_onFraction;         // 08
        signed char m_flags;        // 0c
        signed char m_type;         // 0d
    };

    struct TrackMasterHeader
    {
        int m_numBytes;    // 00
        int m_numTracks;   // 04
        char m_unused[8];  // 08
    };

    struct Tracks
    {
        TrackMasterHeader m_masterHeader;   // 00
        TrackHeader m_trackHeaders[1];      // 10
    };

    bool isValid(int id) const
    {
        return (m_tracks->m_masterHeader.m_numTracks > id) && !(m_tracks->m_trackHeaders[id].m_flags & TRACK_FLAG_INVALID);
    }

    bool isActive(int id) const
    {
        if (isValid(id))
            return !(m_tracks->m_trackHeaders[id].m_onFraction <= 0.0f);
        return false;
    }

    const void* getTrackData(int id) const
    {
        return (const char*)m_tracks + m_tracks->m_trackHeaders[id].m_dataOffset;
    }

    int getNumPoseLocal() const
    {
        return isValid(TRACK_POSE) ? m_tracks->m_trackHeaders[TRACK_POSE].m_numData : 0;
    }

    const hkQsTransformf& getWorldFromModel() const
    {
        return *(const hkQsTransformf*)getTrackData(TRACK_WORLD_FROM_MODEL);
    }

    // src: Havok (hkbGeneratorOutput::ConstTrack, reduced)
    class ConstTrack
    {
    public:
        ConstTrack(const TrackHeader* header, const void* data) : m_header(header), m_data(data) {}

        short getCapacity() const { return m_header->m_capacity; }
        const hkQsTransformf* getDataQsTransform() const { return (const hkQsTransformf*)m_data; }

        const TrackHeader* m_header;
        const void* m_data;
    };

    ConstTrack getTrack(int id) const { return ConstTrack(&m_tracks->m_trackHeaders[id], getTrackData(id)); }

    Tracks* m_tracks;       // 00
    hkBool m_deleteTracks;  // 08
};

// src: Havok (hkbCharacterSetup, reduced)
class hkbCharacterSetup : public hkReferencedObject
{
public:
    char m_unk10[0x20 - 0x10];
    hkaSkeleton* m_animationSkeleton;   // 20
};

// src: Havok (hkbCharacter, reduced)
class hkbCharacter : public hkReferencedObject
{
public:
    char m_unk10[0x30 - 0x10];
    hkbGeneratorOutput* m_generatorOutput;   // 30
    char m_unk38[0x78 - 0x38];
    hkbCharacterSetup* m_setup;              // 78
};

// src: Havok (hkbContext, reduced)
class hkbContext
{
public:
    const hkVector4f& getWorldUpWS() const;

    hkbCharacter* m_character;   // 00
};

// src: Havok (hkbModifier, reduced)
class hkbModifier : public hkReferencedObject
{
public:
    char m_unk10[0x58 - 0x10];
};

class BSDirectAtModifier;

// src: PC_PDB_2019 (BSDirectAtModifierUtils)
class BSDirectAtModifierUtils
{
public:
    static void modifyInternal(BSDirectAtModifier& modifier, const hkaSkeleton* skeleton, const hkQsTransformf& worldFromModel,
        const hkVector4f& worldUp, hkbGeneratorOutput& inOut);
};

// src: PC_PDB_2019 (BSDirectAtModifier, reduced)
class BSDirectAtModifier : public hkbModifier
{
public:
    virtual void modify(const hkbContext& context, hkbGeneratorOutput& inOut);

    char m_unk58[0x5c - 0x58];
    short m_sourceBoneIndex;                       // 5c
    char m_unk5e[0x90 - 0x5e];
    hkBool m_allowSourceBonePoseCapture;           // 90
    char m_unk91[0xcc - 0x91];
    hkBool m_buseSourceBonePoseCapture;            // cc
    float m_sourceBonePoseGain;                    // d0
    hkQsTransformf m_sourceBonePoseCapture;        // e0
};

void BSDirectAtModifier::modify(const hkbContext& context, hkbGeneratorOutput& inOut)
{
    hkMonitorStream::getInstance().timerCommand("TtBSDirectAtModifier");

    if (m_allowSourceBonePoseCapture && m_sourceBoneIndex >= 0) {
        if (m_sourceBoneIndex < inOut.getNumPoseLocal() && inOut.isActive(hkbGeneratorOutput::TRACK_SOURCE_BONE_POSE)) {
            hkbGeneratorOutput::ConstTrack track = inOut.getTrack(hkbGeneratorOutput::TRACK_SOURCE_BONE_POSE);
                        if (m_sourceBoneIndex <= track.getCapacity()) {
                m_sourceBonePoseCapture = track.getDataQsTransform()[m_sourceBoneIndex];
                m_buseSourceBonePoseCapture = true;
                m_sourceBonePoseGain = 0.0f;
            }
        }
    }

    const hkQsTransformf& worldFromModel = context.m_character->m_generatorOutput->getWorldFromModel();
    const hkaSkeleton* pSkeleton = context.m_character->m_setup->m_animationSkeleton;
    BSDirectAtModifierUtils::modifyInternal(*this, pSkeleton, worldFromModel, context.getWorldUpWS(), inOut);

    hkMonitorStream::getInstance().timerCommand("Et");
}
}   // namespace f4m_141f65de0

// @f4 0x141f65f80
namespace f4m_141f65f80 {
// src: RTTI, copy constructors in the modifier hierarchy.
class hkbNode_FUN_1418bb5a0 {
public:
    hkbNode_FUN_1418bb5a0(const hkbNode_FUN_1418bb5a0&);
    virtual ~hkbNode_FUN_1418bb5a0();
    char nodeState[0x48];
};

class hkbModifier : public hkbNode_FUN_1418bb5a0 {
public:
    hkbModifier(const hkbModifier& other)
        : hkbNode_FUN_1418bb5a0(other), enabled(other.enabled) {}
    virtual ~hkbModifier();
    uint8_t enabled;
};

struct DirectAtRuntimeChain {
    enum { NoOwnership = 0x80000000 };
    void* bones;
    uint32_t size;
    uint32_t capacityAndFlags;
    DirectAtRuntimeChain() : bones(0), size(0), capacityAndFlags(NoOwnership) {}
};

struct DirectAtVectorState {
    __m128 field110;
    __m128 field120;
    __m128 field130;
    __m128 field140;
    DirectAtVectorState(const DirectAtVectorState& other)
        : field110(other.field110), field120(other.field120), field130(other.field130), field140(other.field140) {}
};

struct DirectAtVectorFrame {
    __m128 field170;
    __m128 field180;
    __m128 field190;
    DirectAtVectorFrame(const DirectAtVectorFrame& other)
        : field170(other.field170), field180(other.field180), field190(other.field190) {}
};

// src: RTTI and Havok behavior field documentation for the bone indices and angular settings.
// Unknown fields are named by their offsets.
class BSDirectAtModifier : public hkbModifier {
public:
    BSDirectAtModifier(const BSDirectAtModifier&);
    virtual ~BSDirectAtModifier();

    uint8_t field58;
    uint8_t field59;
    uint8_t field5A;
    uint16_t sourceBoneIndex;
    uint8_t field5E;
    uint16_t startBoneIndex;
    uint16_t endBoneIndex;
    float limitHeadingDegrees;
    float limitPitchDegrees;
    float offsetHeadingDegrees;
    float offsetPitchDegrees;
    float onGain;
    float offGain;
    uint32_t field7C;
    uint32_t field80;
    uint32_t field84;
    uint32_t field88;
    uint32_t field8C;
    uint8_t field90;
    uint32_t field94;
    uint32_t field98;
    uint8_t field9C;
    uint32_t fieldA0;
    uint32_t fieldA4;
    uint32_t fieldA8;
    uint32_t fieldAC;
    uint8_t fieldB0;
    uint8_t fieldB1;
    uint32_t fieldB4;
    uint32_t fieldB8;
    uint32_t fieldBC;
    uint8_t fieldC0;
    uint32_t fieldC4;
    uint32_t fieldC8;
    uint8_t fieldCC;
    uint32_t fieldD0;
    __m128 fieldE0;
    __m128 fieldF0;
    __m128 field100;
    DirectAtVectorState tracking;
    uint8_t field150;
    uint32_t field154;
    uint8_t field158;
    __m128 field160;
    DirectAtVectorFrame reference;
    DirectAtRuntimeChain runtimeChain;
};

BSDirectAtModifier::BSDirectAtModifier(const BSDirectAtModifier& other)
    : hkbModifier(other),
      field58(other.field58),
      field59(other.field59),
      field5A(other.field5A),
      sourceBoneIndex(other.sourceBoneIndex),
      field5E(other.field5E),
      startBoneIndex(other.startBoneIndex),
      endBoneIndex(other.endBoneIndex),
      limitHeadingDegrees(other.limitHeadingDegrees),
      limitPitchDegrees(other.limitPitchDegrees),
      offsetHeadingDegrees(other.offsetHeadingDegrees),
      offsetPitchDegrees(other.offsetPitchDegrees),
      onGain(other.onGain),
      offGain(other.offGain),
      field7C(other.field7C),
      field80(other.field80),
      field84(other.field84),
      field88(other.field88),
      field8C(other.field8C),
      field90(other.field90),
      field94(other.field94),
      field98(other.field98),
      field9C(other.field9C),
      fieldA0(other.fieldA0),
      fieldA4(other.fieldA4),
      fieldA8(other.fieldA8),
      fieldAC(other.fieldAC),
      fieldB0(other.fieldB0),
      fieldB1(other.fieldB1),
      fieldB4(other.fieldB4),
      fieldB8(other.fieldB8),
      fieldBC(other.fieldBC),
      fieldC0(other.fieldC0),
      fieldC4(other.fieldC4),
      fieldC8(other.fieldC8),
      fieldCC(other.fieldCC),
      fieldD0(other.fieldD0),
      fieldE0(other.fieldE0),
      fieldF0(other.fieldF0),
      field100(other.field100),
      tracking(other.tracking),
      field150(other.field150),
      field154(other.field154),
      field158(other.field158),
      field160(other.field160),
      reference(other.reference)
{
}
}   // namespace f4m_141f65f80
