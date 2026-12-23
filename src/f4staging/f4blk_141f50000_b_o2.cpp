// src/f4staging/f4blk_141f50000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <intrin.h>

// @f4 0x141f5b020
namespace f4m_141f5b020 {
extern unsigned char DAT_14656d750[];

void* FUN_141f5b020()
{
    return DAT_14656d750;
}
}   // namespace f4m_141f5b020

// @f4 0x141f5b030
namespace f4m_141f5b030 {
struct hkMemoryMeshMaterial {
    float f00, f04, f08, f0c, f10, f14, f18, f1c;
    float f20, f24, f28, f2c, f30, f34, f38, f3c;
    float f40, f44, f48, f4c, f50, f54, f58, f5c;
    float f60, f64, f68, f6c, f70, f74, f78;
    float f7c;
};

float FUN_141f5b030(hkMemoryMeshMaterial* p) {
    return p->f7c;
}
}   // namespace f4m_141f5b030

// @f4 0x141f5b040
namespace f4m_141f5b040 {
// src: PC_PDB_2019 0x141f5b040
class hkMeshMaterial {
public:
    virtual float getDisplacementAmount() const;
};

float hkMeshMaterial::getDisplacementAmount() const
{
    return 0.0f;
}
}   // namespace f4m_141f5b040

// @f4 0x141f5b050
namespace f4m_141f5b050 {
struct Obj_141f5b050
{
    char pad[8];
    int f;
};

int FUN_141f5b050(Obj_141f5b050* p)
{
    return p->f;
}
}   // namespace f4m_141f5b050

// @f4 0x141f5b060
namespace f4m_141f5b060 {
struct Record_141f5b060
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
    float value;
};
float FUN_141f5b060(const Record_141f5b060* record)
{
    return record->value;
}
}   // namespace f4m_141f5b060

// @f4 0x141f5b070
namespace f4m_141f5b070 {
// src: PC_PDB_2019 0x141f5b070
class hkMeshMaterial {
public:
    virtual float getTesselationFactor() const;
};

float hkMeshMaterial::getTesselationFactor() const
{
    return 0.0f;
}
}   // namespace f4m_141f5b070

// @f4 0x141f5b080
namespace f4m_141f5b080 {
class hkMemoryMeshMaterial {
public:
    virtual unsigned __int64 getUserData() const;
};

unsigned __int64 hkMemoryMeshMaterial::getUserData() const
{
    return *reinterpret_cast<const unsigned __int64*>(reinterpret_cast<const char*>(this) + 0x70);
}
}   // namespace f4m_141f5b080

// @f4 0x141f5b090
namespace f4m_141f5b090 {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int FUN_141f5b090();
};

int BGSActionData::FUN_141f5b090() {
    return 0;
}
}   // namespace f4m_141f5b090

// @f4 0x141f5b0a0
namespace f4m_141f5b0a0 {
extern unsigned char DAT_14382a4d0[];
void FUN_141f5aa20(void*, void*, int, void*);

void FUN_141f5b0a0(void* apArg1, int apArg2, void* apArg3)
{
    FUN_141f5aa20(apArg1, DAT_14382a4d0, apArg2, apArg3);
}
}   // namespace f4m_141f5b0a0

// @f4 0x141f5b0c0
namespace f4m_141f5b0c0 {
class hkMemoryMeshMaterial { public: unsigned int prefix[29]; float displacementAmount; virtual void setDisplacementAmount(float f); };
// src: PC_PDB_2019 0x141f5b0c0
void hkMemoryMeshMaterial::setDisplacementAmount(float f) { displacementAmount = f; }
}   // namespace f4m_141f5b0c0

// @f4 0x141f5b0d0
namespace f4m_141f5b0d0 {
// Empty stub: returns immediately without touching any state.
void FUN_141f5b0d0() {
}
}   // namespace f4m_141f5b0d0

// @f4 0x141f5b0e0
#pragma push_macro("HK_FORCE_INLINE")
namespace f4m_141f5b0e0 {
// src: PC_PDB_2019 0x141f5b0e0 (hkArray<hkRefPtr<hkMeshTexture>,hkContainerHeapAllocator>::setSize,
// Havok/Common/GeometryUtilities/Mesh/Memory/hkMemoryMeshMaterial.cpp)

#define HK_FORCE_INLINE __forceinline

class hkMemoryAllocator;

// src: Havok (hkResult)
struct hkResult
{
    hkResult() {}

    int m_enum;
};

// src: Havok (hkArrayUtil)
struct hkArrayUtil
{
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);

    template <class T>
    HK_FORCE_INLINE static void construct(T* t, int numElements)
    {
        for (int i = 0; i < numElements; ++i)
        {
            ::new (static_cast<void*>(t + i)) T();
        }
    }

    template <class T>
    HK_FORCE_INLINE static void destruct(T* t, int numElements)
    {
        for (int i = numElements - 1; i >= 0; --i)
        {
            t[i].~T();
        }
    }
};

// hkContainerHeapAllocator::s_alloc
extern hkMemoryAllocator DAT_14382a4d0;

// src: Havok (hkContainerHeapAllocator)
struct hkContainerHeapAllocator
{
    hkMemoryAllocator& get() { return DAT_14382a4d0; }
};

// src: Havok (hkReferencedObject: 16-bit reference count in the low half of the word at +8, memory size
// and flags in the high half; a size of 0 marks an object that is never freed)
class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void Unk01();
    virtual void Unk02();
    virtual void deleteThisReferencedObject() const throw();   // slot 3

    HK_FORCE_INLINE void removeReference() const
    {
        if (m_memSizeAndFlags != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_countAndSize;
                newValue = ((oldValue - 1) ^ oldValue) & 0xffff ^ oldValue;
            } while (_InterlockedCompareExchange(&m_countAndSize, newValue, oldValue) != oldValue);
            if ((short)newValue == 0)
                deleteThisReferencedObject();
        }
    }

    union
    {
        mutable volatile long m_countAndSize;   // 08
        struct
        {
            short m_referenceCount;             // 08
            unsigned short m_memSizeAndFlags;   // 0a
        };
    };
};

// src: Havok (hkMeshTexture)
class hkMeshTexture : public hkReferencedObject
{
};

// src: Havok (hkRefPtr<T>)
template <class T>
class hkRefPtr
{
public:
    HK_FORCE_INLINE hkRefPtr() : m_pntr(0) {}
    HK_FORCE_INLINE ~hkRefPtr()
    {
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = 0;
    }

    T* m_pntr;
};

// src: Havok (hkArrayBase<T>)
template <class T>
class hkArrayBase
{
public:
    int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }

    T* m_data;                  // 00
    int m_size;                 // 08
    int m_capacityAndFlags;     // 0c
};

// src: PC_PDB_2019 0x141f5b0e0
template <class T, class Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    void setSize(int n)
    {
        int cap = this->getCapacity();
        if (cap < n)
        {
            int cap2 = 2 * cap;
            int newCap = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(Allocator().get(), this, newCap, sizeof(T));
        }
        hkArrayUtil::destruct<T>(this->m_data + n, this->m_size - n);
        hkArrayUtil::construct<T>(this->m_data + this->m_size, n - this->m_size);
        this->m_size = n;
    }
};

template void hkArray<hkRefPtr<hkMeshTexture>, hkContainerHeapAllocator>::setSize(int);
}   // namespace f4m_141f5b0e0
#pragma pop_macro("HK_FORCE_INLINE")

// @f4 0x141f5b320
namespace f4m_141f5b320 {
// Stand-in layout for hkMemoryMeshMaterial (size 128). Only the field written by
// this method is given its real name; the rest keep their offsets.
class hkMemoryMeshMaterial {
public:
    virtual void setTesselationFactor(float f);

    unsigned __int64 unk08;          //  8
    unsigned __int64 m_materialName; // 16
    unsigned __int64 unk18;          // 24
    unsigned __int64 unk20;          // 32
    unsigned __int64 unk28;          // 40
    unsigned __int64 unk30;          // 48
    unsigned __int64 unk38;          // 56
    unsigned __int64 unk40;          // 64
    unsigned __int64 unk48;          // 72
    unsigned __int64 unk50;          // 80
    unsigned __int64 unk58;          // 88
    unsigned __int64 unk60;          // 96
    unsigned __int64 unk68;          //104
    unsigned __int64 m_userData;     //112
    float m_tesselationFactor;       //120
    float m_displacementAmount;      //124
};

// src: PC_PDB_2019 0x141f5b320
void hkMemoryMeshMaterial::setTesselationFactor(float f)
{
    m_tesselationFactor = f;
}
}   // namespace f4m_141f5b320

// @f4 0x141f5b330
namespace f4m_141f5b330 {
// Empty stub: returns immediately without touching any state.
void FUN_141f5b330() {
}
}   // namespace f4m_141f5b330

// @f4 0x141f5b340
namespace f4m_141f5b340 {
class hkMemoryMeshMaterial {
public:
    virtual void setUserData(unsigned __int64);
};

void hkMemoryMeshMaterial::setUserData(unsigned __int64 value)
{
    *reinterpret_cast<unsigned __int64*>(const_cast<char*>(reinterpret_cast<const char*>(this)) + 0x70) = value;
}
}   // namespace f4m_141f5b340

// @f4 0x141f5b350
namespace f4m_141f5b350 {
// Empty stub: returns immediately without touching any state.
void FUN_141f5b350() {
}
}   // namespace f4m_141f5b350

// @f4 0x141f5b360
namespace f4m_141f5b360 {
__int64 FUN_141f5b360(const __int64* value)
{
    return *value;
}
}   // namespace f4m_141f5b360

// @f4 0x141f5b420
namespace f4m_141f5b420 {
// Havok part of the modifier (an interface class); its out-of-line set-up builds the base object.
class __declspec(novtable) hkbAlignBoneModifier {
public:
    hkbAlignBoneModifier()
    {
        FUN_1418bb890();
    }
    void FUN_1418bb890();
    virtual void Update();

    char pad08[0x43 - 8];
    uint8_t flags;          // 43
    char pad44[0x60 - 0x44];
};

// Alignment mode, passed by value as a one-field struct.
struct AlignMode141f5b420 {
    int value;
};

struct AlignTarget141f5b420 {
    AlignTarget141f5b420(AlignMode141f5b420 mode)
    {
        FUN_1414b01b0(mode);
    }
    void FUN_1414b01b0(AlignMode141f5b420 mode);

    void* data;
};

// src: RTTI (BSAlignBoneModifier vtable); the Havok base hkbAlignBoneModifier is reasoned from the RTTI names
class BSAlignBoneModifier : public hkbAlignBoneModifier {
public:
    BSAlignBoneModifier(AlignMode141f5b420 mode);
    virtual void Update();

    AlignTarget141f5b420 target;    // 60
};

// Builds the modifier; a non-zero mode also sets the 0x7e flag bits.
BSAlignBoneModifier::BSAlignBoneModifier(AlignMode141f5b420 mode) : target(mode)
{
    if (mode.value)
        flags = 0x7e;
}
}   // namespace f4m_141f5b420

// @f4 0x141f5b470
namespace f4m_141f5b470 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long DAT_145b02960;  // the TLS slot of the thread's memory router

struct Allocator_141f5b470 {
    virtual void Unused0();
    virtual void* BlockAlloc(int size);
};

struct BSAlignBoneModifier_141f5b470;

void* FUN_141f5b9a0(void* memory, const BSAlignBoneModifier_141f5b470* source);

// src: RTTI (slot 15 of BSAlignBoneModifier's vtable); the function's name is not known. Clones the modifier: a
// 0xE0-byte block from the thread's heap, copy-constructed with FUN_141f5b9a0 (null when out of memory).
void* FUN_141f5b470(const BSAlignBoneModifier_141f5b470* object)
{
    char* router = static_cast<char*>(TlsGetValue(DAT_145b02960));
    void* memory = (*reinterpret_cast<Allocator_141f5b470**>(router + 0x58))->BlockAlloc(0xE0);
    if (memory) {
        return FUN_141f5b9a0(memory, object);
    }
    return 0;
}
}   // namespace f4m_141f5b470

// @f4 0x141f5baa0
namespace f4m_141f5baa0 {
// FUN_141f5baa0: runs FUN_1414b01c0 on its part at +0x60, then FUN_14171ccb0 on itself.
// src: reasoned (name unknown)
struct Inner_141f5baa0 {
    uint64_t unk00;  // 00

    void FUN_1414b01c0();
};

struct Object_141f5baa0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    Inner_141f5baa0 part;  // 60

    void FUN_14171ccb0();
    void FUN_141f5baa0();
};

void Object_141f5baa0::FUN_141f5baa0()
{
    part.FUN_1414b01c0();
    FUN_14171ccb0();
}
}   // namespace f4m_141f5baa0

// @f4 0x141f5bac0
namespace f4m_141f5bac0 {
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
void* FUN_141f5bac0(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace f4m_141f5bac0

// @f4 0x141f5baf0
namespace f4m_141f5baf0 {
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
void FUN_141f5baf0(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_141f5baf0

// @f4 0x141f5bb50
namespace f4m_141f5bb50 {
struct Object;
struct Result2;
class Type2_58;

struct Member60_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0xa];
	unsigned short ua;
	char pad0c[0x54];
	Member60_Object k60;
};

struct Result2
{
	char pad00[0x58];
	Type2_58* p58;
};

class Type2_58
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2(Object*, unsigned int);
};

extern unsigned int DAT_145b02960;
void FUN_1414b01c0(void*);
void FUN_14171ccb0(Object*);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);

Object* FUN_141f5bb50(Object* apThis, unsigned int auiArg1)
{
	FUN_1414b01c0(&apThis->k60);
	FUN_14171ccb0(apThis);
	if (((unsigned char)((unsigned int)auiArg1) & 1))
	{
	unsigned short v0 = apThis->ua;
	unsigned int v1;
	v1 = 0xe0;
	if ((unsigned short)v0 != 0xffff)
	{
	v1 = (unsigned short)v0;
	}
	Result2* r2 = (Result2*)TlsGetValue(DAT_145b02960);
	r2->p58->V2(apThis, v1);
	}
	return apThis;
}
}   // namespace f4m_141f5bb50

// @f4 0x141f5bbc0
namespace f4m_141f5bbc0 {
class Type_145b067d8;

class Type_145b067d8
{

public:
	virtual void V0();
	virtual void V1(unsigned __int64, unsigned int, unsigned __int64, unsigned char, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64);
};

extern Type_145b067d8* DAT_145b067d8;

void FUN_141f5bbc0(unsigned __int64 auiArg0, unsigned int auiArg1, unsigned __int64 auiArg2, unsigned char auiArg3, unsigned __int64 auiArg4, unsigned __int64 auiArg5, unsigned __int64 auiArg6, unsigned __int64 auiArg7, unsigned __int64 auiArg8)
{
	Type_145b067d8* v0 = DAT_145b067d8;
	if (v0)
	{
	v0->V1(auiArg0, (unsigned int)auiArg1, auiArg2, (unsigned char)auiArg3, auiArg4, auiArg5, auiArg6, auiArg7, auiArg8);
	}
}
}   // namespace f4m_141f5bbc0
