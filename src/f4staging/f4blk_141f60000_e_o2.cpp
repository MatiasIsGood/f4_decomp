// src/f4staging/f4blk_141f60000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include <intrin.h>

// @f4 0x141f6e5d0
namespace f4m_141f6e5d0 {
struct hkVector4
{
    __m128 quad;

    hkVector4& operator=(const hkVector4& other)
    {
        quad = other.quad;
        return *this;
    }
};

struct hkMatrix3
{
    hkVector4 col0;
    hkVector4 col1;
    hkVector4 col2;
};

struct LimitedTransform
{
    hkMatrix3 first;
    hkMatrix3 second;
    uint32_t unk60;
    uint32_t unk64;
};

struct ConstraintSettings
{
    uint16_t unk00;
    hkVector4 unk10;
    hkVector4 unk20;
    uint8_t unk30;
    uint8_t unk31;
    uint8_t unk32;
    uint32_t unk34;
    uint32_t unk38;
    uint32_t unk3C;
    uint32_t unk40;
    uint32_t unk44;
    uint32_t unk48;
    uint32_t unk4C;
    uint32_t unk50;
    uint32_t unk54;
    uint8_t unk58;
    uint8_t unk59;
    uint8_t unk5A;
    hkVector4 unk60;
    hkVector4 unk70;
    hkVector4 unk80;
    hkVector4 unk90;
    hkVector4 unkA0;
    uint32_t unkB0;
    LimitedTransform transforms[3];

};

// Copies every member of one settings block into another.
ConstraintSettings* FUN_141f6e5d0(ConstraintSettings* target, const ConstraintSettings* source)
{
    target->unk00 = source->unk00;
    target->unk10 = source->unk10;
    target->unk20 = source->unk20;
    target->unk30 = source->unk30;
    target->unk31 = source->unk31;
    target->unk32 = source->unk32;
    target->unk34 = source->unk34;
    target->unk38 = source->unk38;
    target->unk3C = source->unk3C;
    target->unk40 = source->unk40;
    target->unk44 = source->unk44;
    target->unk48 = source->unk48;
    target->unk4C = source->unk4C;
    target->unk50 = source->unk50;
    target->unk54 = source->unk54;
    target->unk58 = source->unk58;
    target->unk59 = source->unk59;
    target->unk5A = source->unk5A;
    target->unk60 = source->unk60;
    target->unk70 = source->unk70;
    target->unk80 = source->unk80;
    target->unk90 = source->unk90;
    target->unkA0 = source->unkA0;
    target->unkB0 = source->unkB0;
    target->transforms[0] = source->transforms[0];
    target->transforms[1] = source->transforms[1];
    target->transforms[2] = source->transforms[2];
    return target;
}
}   // namespace f4m_141f6e5d0

// @f4 0x141f6e7e0
namespace f4m_141f6e7e0 {
struct _141f6e7e0_Alloc {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void Free(void* p, int32_t bytes) = 0;
};

extern "C" uint8_t DAT_14382a4d0[];

struct _141f6e7e0_Array {
    void* data;
    int32_t size;
    int32_t capAndFlags;

    // Resets element count to zero and deallocates owned array storage.
    // src: reasoned name
    void ClearAndDeallocate();
};

void _141f6e7e0_Array::ClearAndDeallocate() {
    int32_t cap = capAndFlags;
    size = 0;
    if (cap >= 0) {
        ((_141f6e7e0_Alloc*)DAT_14382a4d0)->Free(data, (cap & 0x3fffffff) * 0x210);
        data = 0;
        capAndFlags = (int32_t)0x80000000u;
    } else {
        data = 0;
        capAndFlags = (int32_t)0x80000000u;
    }
}
}   // namespace f4m_141f6e7e0

// @f4 0x141f6e860
namespace f4m_141f6e860 {
// src: checked FO4 array-release reference; target packed reference release, 528-byte element stride, member offsets and base cleanup recovered independently.
struct Allocator{virtual void slot0();virtual void slot1();virtual void slot2();virtual void slot3();virtual void Free(void*,unsigned);};extern Allocator DAT_14382a4d0;
struct Ref{virtual void slot0();virtual void slot1();virtual void slot2();virtual void DeleteThis();union Count{long bits;struct{unsigned short references,size;}words;struct{unsigned references:16;unsigned size:16;}fields;}count;void RemoveReference(){if(count.words.size){long before,after;do{before=count.bits;Count next;next.bits=before;--next.fields.references;after=next.bits;}while(_InterlockedCompareExchange(&count.bits,after,before)!=before);if((unsigned short)after==0)DeleteThis();}}};
struct RefPtr{Ref* value;void Reset(){if(value)value->RemoveReference();value=0;}~RefPtr(){Reset();}};
template<class T>struct Array{T* data;int count;unsigned capacity;void Clear(Allocator& allocator){unsigned cap=capacity;count=0;if((cap&0x80000000u)==0)allocator.Free(data,(cap&0x3fffffffu)*sizeof(T));data=0;capacity=0x80000000u;}};
struct Record{void* unk000;void* unk008;void* unk010;void* unk018;void* unk020;void* unk028;void* unk030;void* unk038;void* unk040;void* unk048;void* unk050;void* unk058;void* unk060;void* unk068;void* unk070;void* unk078;void* unk080;void* unk088;void* unk090;void* unk098;void* unk0a0;void* unk0a8;void* unk0b0;void* unk0b8;void* unk0c0;void* unk0c8;void* unk0d0;void* unk0d8;void* unk0e0;void* unk0e8;void* unk0f0;void* unk0f8;void* unk100;void* unk108;void* unk110;void* unk118;void* unk120;void* unk128;void* unk130;void* unk138;void* unk140;void* unk148;void* unk150;void* unk158;void* unk160;void* unk168;void* unk170;void* unk178;void* unk180;void* unk188;void* unk190;void* unk198;void* unk1a0;void* unk1a8;void* unk1b0;void* unk1b8;void* unk1c0;void* unk1c8;void* unk1d0;void* unk1d8;void* unk1e0;void* unk1e8;void* unk1f0;void* unk1f8;void* unk200;void* unk208;};
struct Object{void* unk000;void* unk008;void* unk010;void* unk018;void* unk020;void* unk028;void* unk030;void* unk038;void* unk040;void* unk048;void* unk050;void* unk058;void* unk060;void* unk068;void* unk070;void* unk078;void* unk080;void* unk088;void* unk090;void* unk098;void* unk0a0;void* unk0a8;void* unk0b0;void* unk0b8;void* unk0c0;void* unk0c8;void* unk0d0;void* unk0d8;void* unk0e0;void* unk0e8;void* unk0f0;void* unk0f8;void* unk100;void* unk108;void* unk110;void* unk118;void* unk120;void* unk128;void* unk130;void* unk138;void* unk140;void* unk148;void* unk150;void* unk158;void* unk160;void* unk168;void* unk170;void* unk178;void* unk180;void* unk188;void* unk190;void* unk198;void* unk1a0;void* unk1a8;void* unk1b0;void* unk1b8;void* unk1c0;void* unk1c8;void* unk1d0;void* unk1d8;void* unk1e0;void* unk1e8;void* unk1f0;void* unk1f8;void* unk200;void* unk208;void* unk210;void* unk218;void* unk220;void* unk228;void* unk230;void* unk238;void* unk240;void* unk248;void* unk250;void* unk258;void* unk260;void* unk268;Array<Record> array270,array280;void* unk290;void* unk298;void* unk2a0;void* unk2a8;void* unk2b0;void* unk2b8;void* unk2c0;void* unk2c8;void* unk2d0;void* unk2d8;RefPtr reference;void FUN_14171ccb0();void FUN_141f6e860();};
void Object::FUN_141f6e860(){reference.Reset();array280.Clear(DAT_14382a4d0);array270.Clear(DAT_14382a4d0);FUN_14171ccb0();}
}   // namespace f4m_141f6e860

// @f4 0x141f6e970
namespace f4m_141f6e970 {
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
void* FUN_141f6e970(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace f4m_141f6e970

// @f4 0x141f6e9a0
namespace f4m_141f6e9a0 {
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
void FUN_141f6e9a0(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_141f6e9a0

// @f4 0x141f6eaf0
namespace f4m_141f6eaf0 {
namespace constraint_detail {
struct hkVector4
{
    __m128 quad;

    hkVector4& operator=(const hkVector4& other)
    {
        quad = other.quad;
        return *this;
    }
};

struct hkMatrix3
{
    hkVector4 col0;
    hkVector4 col1;
    hkVector4 col2;
};

struct LimitedTransform
{
    hkMatrix3 first;
    hkMatrix3 second;
    uint32_t unk60;
    uint32_t unk64;
};

struct ConstraintSettings
{
    uint16_t unk00;
    hkVector4 unk10;
    hkVector4 unk20;
    uint8_t unk30;
    uint8_t unk31;
    uint8_t unk32;
    uint32_t unk34;
    uint32_t unk38;
    uint32_t unk3C;
    uint32_t unk40;
    uint32_t unk44;
    uint32_t unk48;
    uint32_t unk4C;
    uint32_t unk50;
    uint32_t unk54;
    uint8_t unk58;
    uint8_t unk59;
    uint8_t unk5A;
    hkVector4 unk60;
    hkVector4 unk70;
    hkVector4 unk80;
    hkVector4 unk90;
    hkVector4 unkA0;
    uint32_t unkB0;
    LimitedTransform transforms[3];

};

}

// src: reasoned name from the field-wise copy and destination return.
constraint_detail::ConstraintSettings* CopyConstraintSettings(constraint_detail::ConstraintSettings* target, const constraint_detail::ConstraintSettings* source)
{
    target->unk00 = source->unk00;
    target->unk10 = source->unk10;
    target->unk20 = source->unk20;
    target->unk30 = source->unk30;
    target->unk31 = source->unk31;
    target->unk32 = source->unk32;
    target->unk34 = source->unk34;
    target->unk38 = source->unk38;
    target->unk3C = source->unk3C;
    target->unk40 = source->unk40;
    target->unk44 = source->unk44;
    target->unk48 = source->unk48;
    target->unk4C = source->unk4C;
    target->unk50 = source->unk50;
    target->unk54 = source->unk54;
    target->unk58 = source->unk58;
    target->unk59 = source->unk59;
    target->unk5A = source->unk5A;
    target->unk60 = source->unk60;
    target->unk70 = source->unk70;
    target->unk80 = source->unk80;
    target->unk90 = source->unk90;
    target->unkA0 = source->unkA0;
    target->unkB0 = source->unkB0;
    target->transforms[0] = source->transforms[0];
    target->transforms[1] = source->transforms[1];
    target->transforms[2] = source->transforms[2];
    return target;
}
}   // namespace f4m_141f6eaf0

// @f4 0x141f6ed00
namespace f4m_141f6ed00 {
struct Item_141f6ed00 {
    char bytes[0x210];
};

// Returns the address of 0x210-byte item `index` of the array the object points to.
Item_141f6ed00* FUN_141f6ed00(Item_141f6ed00** array, int index)
{
    return *array + index;
}
}   // namespace f4m_141f6ed00

// @f4 0x141f6ed10
namespace f4m_141f6ed10 {
int FUN_141f6ed10(const signed char* value)
{
    return *value;
}
}   // namespace f4m_141f6ed10

// @f4 0x141f6ed20
namespace f4m_141f6ed20 {
void FUN_141f6e860(void* object);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long DAT_145b02960;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI BSLookAtModifier; REASONED destroys the object and conditionally releases its storage.
void* DeleteBSLookAtModifier(void* object, uint32_t flags) {
    FUN_141f6e860(object);
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 816 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(DAT_145b02960));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace f4m_141f6ed20

// @f4 0x141f6edd0
namespace f4m_141f6edd0 {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);           // 0x20
};

struct Element_141f6edd0
{
    char data[0x210];
};

template <class T>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    void clearAndDeallocate(hkMemoryAllocator& allocator)
    {
        m_size = 0;
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        {
            allocator.bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(T));
        }
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    T* m_data;                  // 0x00
    int m_size;                 // 0x08
    int m_capacityAndFlags;     // 0x0C
};

void FUN_141f6edd0(hkArray<Element_141f6edd0>* array, hkMemoryAllocator* allocator)
{
    array->clearAndDeallocate(*allocator);
}
}   // namespace f4m_141f6edd0

// @f4 0x141f6ee30
namespace f4m_141f6ee30 {
// Havok's heap allocator interface.  src: modding community (Buffout 4 PDB)
class hkMemoryAllocator;

// Success or failure.  src: modding community (Buffout 4 PDB)
enum hkResultEnum {
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

// src: modding community (Buffout 4 PDB)
struct hkResult {
    hkResult(hkResultEnum value) : m_enum(value) {}

    hkResultEnum m_enum;
};

// Havok's untyped array growth.  src: modding community (Buffout 4 PDB)
struct hkArrayUtil {
    // hkArrayUtil::_reserve  // src: modding community (Buffout 4 PDB)
    static hkResult FUN_1414d7140(hkMemoryAllocator& allocator, void* array, int requestedCapacity, int elementSize);
    // hkArrayUtil::_reserveMore  // src: modding community (Buffout 4 PDB)
    static void FUN_1414d7200(hkMemoryAllocator& allocator, void* array, int elementSize);
};

// class key unknown (no RTTI)
struct BSLookAtModifierBoneData {
    uint8_t data[0x210];  // src: reasoned (the size the code uses)
};

// The storage of Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    hkResult _reserve(hkMemoryAllocator& allocator, int n);
    T& _expandOne(hkMemoryAllocator& allocator);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// Grows the block to room for at least n items (doubling).  src: modding community (Buffout 4 PDB)
template <>
hkResult hkArrayBase<BSLookAtModifierBoneData>::_reserve(hkMemoryAllocator& allocator, int n)
{
    int capacity = getCapacity();
    if (capacity < n) {
        int doubled = capacity * 2;
        int newCapacity = n < doubled ? doubled : n;
        return hkArrayUtil::FUN_1414d7140(allocator, this, newCapacity, sizeof(BSLookAtModifierBoneData));
    }
    return HK_SUCCESS;
}
}   // namespace f4m_141f6ee30

// @f4 0x141f6ee90
namespace f4m_141f6ee90 {
struct _141f6ee90_Alloc {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void Free(void* p, int32_t bytes) = 0;
};

extern "C" uint8_t DAT_14382a4d0[];

struct _141f6ee90_Array {
    void* data;
    int32_t size;
    int32_t capAndFlags;

    // Resets element count to zero and deallocates owned array storage.
    // src: reasoned name
    void ClearAndDeallocate();
};

void _141f6ee90_Array::ClearAndDeallocate() {
    int32_t cap = capAndFlags;
    size = 0;
    if (cap >= 0) {
        ((_141f6ee90_Alloc*)DAT_14382a4d0)->Free(data, (cap & 0x3fffffff) * 0x210);
        data = 0;
        capAndFlags = (int32_t)0x80000000u;
    } else {
        data = 0;
        capAndFlags = (int32_t)0x80000000u;
    }
}
}   // namespace f4m_141f6ee90
