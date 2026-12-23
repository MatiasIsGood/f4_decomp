// src/f4staging/f4blk_141f50000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "hkPlanarPrelude.h"

// @f4 0x141f5d0b0
namespace f4m_141f5d0b0 {
extern uint8_t DAT_142def588[];
extern uint8_t DAT_142ea3c08[];
void FUN_1418bb5a0();

uint64_t * FUN_141f5d0b0(uint64_t *argument1,int64_t argument2)

{
  FUN_1418bb5a0();
  *argument1 = (uint64_t)DAT_142def588;
  *(uint8_t *)(argument1 + 10) = *(uint8_t *)(argument2 + 0x50);
  *argument1 = (uint64_t)DAT_142ea3c08;
  *(uint32_t *)(argument1 + 0xb) = *(uint32_t *)(argument2 + 0x58);
  *(uint32_t *)((int64_t)argument1 + 0x5c) = *(uint32_t *)(argument2 + 0x5c);
  *(uint32_t *)(argument1 + 0xc) = *(uint32_t *)(argument2 + 0x60);
  *(uint32_t *)((int64_t)argument1 + 100) = *(uint32_t *)(argument2 + 100);
  *(uint32_t *)(argument1 + 0xd) = *(uint32_t *)(argument2 + 0x68);
  *(uint32_t *)((int64_t)argument1 + 0x6c) = *(uint32_t *)(argument2 + 0x6c);
  *(uint32_t *)(argument1 + 0xe) = *(uint32_t *)(argument2 + 0x70);
  *(uint32_t *)((int64_t)argument1 + 0x74) = *(uint32_t *)(argument2 + 0x74);
  *(uint32_t *)(argument1 + 0xf) = *(uint32_t *)(argument2 + 0x78);
  *(uint32_t *)((int64_t)argument1 + 0x7c) = *(uint32_t *)(argument2 + 0x7c);
  *(uint32_t *)(argument1 + 0x10) = *(uint32_t *)(argument2 + 0x80);
  *(uint32_t *)((int64_t)argument1 + 0x84) = *(uint32_t *)(argument2 + 0x84);
  *(uint32_t *)(argument1 + 0x11) = *(uint32_t *)(argument2 + 0x88);
  *(uint32_t *)((int64_t)argument1 + 0x8c) = *(uint32_t *)(argument2 + 0x8c);
  *(uint32_t *)(argument1 + 0x12) = *(uint32_t *)(argument2 + 0x90);
  *(uint32_t *)((int64_t)argument1 + 0x94) = *(uint32_t *)(argument2 + 0x94);
  *(uint32_t *)(argument1 + 0x13) = *(uint32_t *)(argument2 + 0x98);
  *(uint32_t *)((int64_t)argument1 + 0x9c) = *(uint32_t *)(argument2 + 0x9c);
  *(uint32_t *)(argument1 + 0x14) = *(uint32_t *)(argument2 + 0xa0);
  *(uint32_t *)((int64_t)argument1 + 0xa4) = *(uint32_t *)(argument2 + 0xa4);
  *(uint32_t *)(argument1 + 0x15) = *(uint32_t *)(argument2 + 0xa8);
  *(uint32_t *)((int64_t)argument1 + 0xac) = *(uint32_t *)(argument2 + 0xac);
  *(uint32_t *)(argument1 + 0x16) = *(uint32_t *)(argument2 + 0xb0);
  *(uint32_t *)((int64_t)argument1 + 0xb4) = *(uint32_t *)(argument2 + 0xb4);
  *(uint32_t *)(argument1 + 0x17) = *(uint32_t *)(argument2 + 0xb8);
  *(uint32_t *)((int64_t)argument1 + 0xbc) = *(uint32_t *)(argument2 + 0xbc);
  *(uint32_t *)(argument1 + 0x18) = *(uint32_t *)(argument2 + 0xc0);
  *(uint32_t *)((int64_t)argument1 + 0xc4) = *(uint32_t *)(argument2 + 0xc4);
  *(uint32_t *)(argument1 + 0x19) = *(uint32_t *)(argument2 + 200);
  *(uint32_t *)((int64_t)argument1 + 0xcc) = *(uint32_t *)(argument2 + 0xcc);
  *(uint32_t *)(argument1 + 0x1a) = *(uint32_t *)(argument2 + 0xd0);
  *(uint32_t *)((int64_t)argument1 + 0xd4) = *(uint32_t *)(argument2 + 0xd4);
  *(uint32_t *)(argument1 + 0x1b) = *(uint32_t *)(argument2 + 0xd8);
  *(uint32_t *)((int64_t)argument1 + 0xdc) = *(uint32_t *)(argument2 + 0xdc);
  *(uint32_t *)(argument1 + 0x1c) = *(uint32_t *)(argument2 + 0xe0);
  *(uint32_t *)((int64_t)argument1 + 0xe4) = *(uint32_t *)(argument2 + 0xe4);
  *(uint32_t *)(argument1 + 0x1d) = *(uint32_t *)(argument2 + 0xe8);
  *(uint32_t *)((int64_t)argument1 + 0xec) = *(uint32_t *)(argument2 + 0xec);
  *(uint32_t *)(argument1 + 0x1e) = *(uint32_t *)(argument2 + 0xf0);
  *(uint32_t *)((int64_t)argument1 + 0xf4) = *(uint32_t *)(argument2 + 0xf4);
  *(uint32_t *)(argument1 + 0x1f) = *(uint32_t *)(argument2 + 0xf8);
  *(uint32_t *)((int64_t)argument1 + 0xfc) = *(uint32_t *)(argument2 + 0xfc);
  *(uint32_t *)(argument1 + 0x20) = *(uint32_t *)(argument2 + 0x100);
  *(uint32_t *)((int64_t)argument1 + 0x104) = *(uint32_t *)(argument2 + 0x104);
  *(uint32_t *)(argument1 + 0x21) = *(uint32_t *)(argument2 + 0x108);
  *(uint32_t *)((int64_t)argument1 + 0x10c) = *(uint32_t *)(argument2 + 0x10c);
  *(uint32_t *)(argument1 + 0x22) = *(uint32_t *)(argument2 + 0x110);
  *(uint32_t *)((int64_t)argument1 + 0x114) = *(uint32_t *)(argument2 + 0x114);
  return argument1;
}
}   // namespace f4m_141f5d0b0

// @f4 0x141f5d310
namespace f4m_141f5d310 {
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
void* FUN_141f5d310(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace f4m_141f5d310

// @f4 0x141f5d340
namespace f4m_141f5d340 {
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
void FUN_141f5d340(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_141f5d340

// @f4 0x141f5d390
namespace f4m_141f5d390 {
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

extern void FUN_14171ccb0(hkReferencedObject* self);   // the class's destructor, out of line

// scalar deleting destructor of a Havok referenced object (HK_DECLARE_CLASS_ALLOCATOR delete)
void* FUN_141f5d390(hkReferencedObject* self, unsigned int flags)
{
    FUN_14171ccb0(self);
    if (flags & 1)
    {
        hkReferencedObject::operator delete(self, 0x118);
    }
    return self;
}
}   // namespace f4m_141f5d390

// @f4 0x141f5d3f0
namespace f4m_141f5d3f0 {
// Empty stub: returns immediately without touching any state.
void FUN_141f5d3f0() {
}
}   // namespace f4m_141f5d3f0

// @f4 0x141f5d400
namespace f4m_141f5d400 {
// src: PC_PDB_2019 0x141f5d400
// hkMemoryMeshTexture::Sampler::getImage

class hkImage;

// A string that keeps static data as a tagged pointer; c_str() clears the tag.
class hkStringPtr
{
public:
    const char* c_str() const
    {
        return reinterpret_cast<const char*>(reinterpret_cast<uintptr_t>(m_string) & ~static_cast<uintptr_t>(1));
    }

private:
    const char* m_string;
};

class hkImageDecoderUtil
{
public:
    static hkImage* loadFromFile(const char* filename);
};

class hkMeshTexture
{
public:
    class Sampler
    {
    public:
        virtual ~Sampler();

    private:
        void* m_params;         // 0x08
    };
};

class hkMemoryMeshTexture
{
public:
    class Sampler : public hkMeshTexture::Sampler
    {
    public:
        virtual void reservedSlot();
        virtual hkImage* getImage(int mipLevel) const;

    private:
        hkStringPtr m_imgFilename;      // 0x10
    };
};

hkImage* hkMemoryMeshTexture::Sampler::getImage(int mipLevel) const
{
    return hkImageDecoderUtil::loadFromFile(m_imgFilename.c_str());
}
}   // namespace f4m_141f5d400

// @f4 0x141f5d420
namespace f4m_141f5d420 {
extern uint8_t DAT_142ea3ce8[];
extern void FUN_1414b0180(uint64_t, uint64_t);
extern void FUN_141ffff20(void);

uint64_t * FUN_141f5d420(uint64_t *argument1,uint64_t argument2)
{
  FUN_141ffff20();
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ea3ce8);
  FUN_1414b0180((uint64_t)(argument1 + 2), (uint64_t)(argument2));
  return argument1;
}
}   // namespace f4m_141f5d420

// @f4 0x141f5d4b0
namespace f4m_141f5d4b0 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

class hkMeshTexture {
public:
    enum Format {
        INVALID = 0,
        RGBA8 = 1
    };
    uint8_t unknown000[8];
    uint8_t unknown008[8];
};

class hkMemoryMeshTexture : public hkMeshTexture {
public:
    uint8_t unknown010[8];
    unsigned char* data;
    int size;
    uint8_t unknown024[4];
    signed char format;
    uint8_t unknown029[7];
};

void FUN_141f5d4b0(hkMemoryMeshTexture* const object, unsigned char*& data, int& size, hkMeshTexture::Format& format)
{
    data = object->data;
    size = object->size;
    format = (hkMeshTexture::Format)object->format;
}
}   // namespace f4m_141f5d4b0

// @f4 0x141f5d4d0
namespace f4m_141f5d4d0 {
struct hkResult { int res; hkResult() : res(0) {} };
class hkMemoryAllocator { public: virtual void v0(); };
extern hkMemoryAllocator DAT_14382a4d0;

struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* arr, int numElem, int sizeElem);
};

template <typename T> struct hkArrayBase {
    void _append(hkMemoryAllocator& alloc, const T* src, int numElems);
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkMeshTexture {
public:
    enum Format { F0, F1, F2, F3, F4, F5 };
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void setData(unsigned char* data, int size, Format format) = 0;
    uint64_t pad8;
};

class hkMemoryMeshTexture : public hkMeshTexture {
public:
    virtual void setData(unsigned char* data, int size, Format format);
    void* m_filename;                        // 0x10
    hkArrayBase<unsigned char> m_data;       // 0x18
    signed char m_format;                    // 0x28
};

// src: PC_PDB_2019 0x141f5d4d0
void hkMemoryMeshTexture::setData(unsigned char* data, int size, Format format)
{
    m_format = (signed char)format;
    if (format == 5)
    {
        hkArrayBase<unsigned char>& arr = m_data;
        int capacity = arr.m_capacityAndFlags & 0x3fffffff;
        if (capacity < 0)
        {
            int newCapacity = capacity * 2 > 0 ? capacity * 2 : 0;
            hkArrayUtil::_reserve(DAT_14382a4d0, &arr, newCapacity, 1);
        }
        arr.m_size = 0;
        arr._append(DAT_14382a4d0, data, size);
    }
    else
    {
        m_data.m_data = data;
        m_data.m_size = size;
        m_data.m_capacityAndFlags = size | 0x80000000;
    }
}
}   // namespace f4m_141f5d4d0

// @f4 0x141f5d570
namespace f4m_141f5d570 {
struct Obj_141f5d570 { char pad[40]; signed char f; int FUN_141f5d570(); };
int Obj_141f5d570::FUN_141f5d570() { return f; }
}   // namespace f4m_141f5d570

// @f4 0x141f5d580
namespace f4m_141f5d580 {
struct UnkObject_141f5d580 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

uint64_t FUN_141f5d580(UnkObject_141f5d580* obj)
{
    return obj->unk10 & ~(uint64_t)1;
}
}   // namespace f4m_141f5d580

// @f4 0x141f5d590
namespace f4m_141f5d590 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

void FUN_1414b01e0(void*);

void FUN_141f5d590(Object* apArg1)
{
    FUN_1414b01e0(&apArg1->m10);
}
}   // namespace f4m_141f5d590

// @f4 0x141f5d5a0
namespace f4m_141f5d5a0 {
struct Object;

struct Object
{
    uint8_t pad0[0x29];
    unsigned char m29; // +0x29
};


bool FUN_141f5d5a0(Object* apArg1)
{
    return (apArg1->m29 != 0);
}
}   // namespace f4m_141f5d5a0

// @f4 0x141f5d5b0
namespace f4m_141f5d5b0 {
struct Obj_141f5d5b0
{
    char pad[41];
    char f;
};

void FUN_141f5d5b0(Obj_141f5d5b0* p, char v)
{
    p->f = v;
}
}   // namespace f4m_141f5d5b0

// @f4 0x141f5d5c0
namespace f4m_141f5d5c0 {
struct Obj_141f5d5c0 { char pad[42]; signed char f; int FUN_141f5d5c0(); };
int Obj_141f5d5c0::FUN_141f5d5c0() { return f; }
}   // namespace f4m_141f5d5c0

// @f4 0x141f5d5d0
namespace f4m_141f5d5d0 {
struct Obj_141f5d5d0
{
    char pad[42];
    char f;
};

void FUN_141f5d5d0(Obj_141f5d5d0* p, char v)
{
    p->f = v;
}
}   // namespace f4m_141f5d5d0

// @f4 0x141f5d5e0
namespace f4m_141f5d5e0 {
struct Record_141f5d5e0
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 unk20;
    unsigned short unk28;
    unsigned char unk2a;
    signed char value;
};
int FUN_141f5d5e0(const Record_141f5d5e0* record)
{
    return record->value;
}
}   // namespace f4m_141f5d5e0

// @f4 0x141f5d5f0
namespace f4m_141f5d5f0 {
struct Obj_141f5d5f0
{
    char pad[43];
    char f;
};

void FUN_141f5d5f0(Obj_141f5d5f0* p, char v)
{
    p->f = v;
}
}   // namespace f4m_141f5d5f0

// @f4 0x141f5d600
namespace f4m_141f5d600 {
// src: PC_PDB_2019 0x141f5d600
class hkMemoryMeshTexture {
public:
    virtual int getTextureCoordChannel() const;
};

int hkMemoryMeshTexture::getTextureCoordChannel() const
{
    return *reinterpret_cast<const int*>(reinterpret_cast<const char*>(this) + 0x2c);
}
}   // namespace f4m_141f5d600

// @f4 0x141f5d610
namespace f4m_141f5d610 {
// src: PC_PDB_2019 0x141f5d610
class hkMemoryMeshTexture {
public:
    virtual void setTextureCoordChannel(int);
};

void hkMemoryMeshTexture::setTextureCoordChannel(int value)
{
    *reinterpret_cast<int*>(const_cast<char*>(reinterpret_cast<const char*>(this)) + 0x2c) = value;
}
}   // namespace f4m_141f5d610

// @f4 0x141f5d620
namespace f4m_141f5d620 {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void FUN_141f5d420(uint64_t, uint64_t);

void FUN_141f5d620(int64_t argument1)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(DAT_145b02960));
  value1 = ((Callback2R)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x18));
  if (value1 == 0) {
    return;
  }
  FUN_141f5d420((uint64_t)(value1), (uint64_t)(argument1 + 0x10));
  return;
}
}   // namespace f4m_141f5d620

// @f4 0x141f5d670
namespace f4m_141f5d670 {
// src: PC_PDB_2019 0x141f5d670 (hkMemoryMeshTexture::equals)

// src: Havok (hkClass)
class hkClass
{
public:
    bool equals(const hkClass* other) const;
};

extern const hkClass DAT_14656da00;   // hkMemoryMeshTextureClass

// src: Havok (hkString)
class hkString
{
public:
    static int __cdecl memCmp(const void* buf1, const void* buf2, int n);
};

// src: Havok (hkString::strCmp; bound as a namespace-level function, so it cannot sit beside the class above)
int FUN_141654840(const char* a, const char* b);

// src: Havok (hkBool)
class hkBool
{
public:
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    operator bool() const { return m_bool != 0; }
    hkBool operator==(bool e) const { return (m_bool != 0) == e; }
    hkBool operator!=(bool e) const { return (m_bool != 0) != e; }

    char m_bool;
};

// src: Havok (hkEnum<ENUM, STORAGE>)
template <class ENUM, class STORAGE>
class hkEnum
{
public:
    bool operator!=(const hkEnum& e) const { return m_storage != e.m_storage; }

    STORAGE m_storage;
};

// src: Havok (hkStringPtr: string pointer with an ownership flag in bit 0)
class hkStringPtr
{
public:
    const char* cString() const { return reinterpret_cast<const char*>(m_stringAndFlag & ~(unsigned __int64)1); }

    unsigned __int64 m_stringAndFlag;
};

// src: Havok (hkString::strCmp on strings that may be null)
inline int compareStrings(const char* a, const char* b)
{
    if (a) {
        if (b)
            return FUN_141654840(a, b);
        return 1;
    }
    return b ? -1 : 0;
}

// src: Havok (hkArray<T>)
template <class T>
class hkArray
{
public:
    int getSize() const { return m_size; }
    const T* begin() const { return m_data; }

    T* m_data;                 // 00
    int m_size;                // 08
    int m_capacityAndFlags;    // 0c
};

// src: Havok (hkReferencedObject)
class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void __first_virtual_table_function__();
    virtual const hkClass* getClassType() const;

    unsigned int m_memSizeAndRefCount;   // 08
};

// src: PC_PDB_2019 (hkMeshTexture)
class hkMeshTexture : public hkReferencedObject
{
public:
    enum Format {};
    enum FilterMode {};
    enum TextureUsageType {};
};

// src: PC_PDB_2019 (hkMemoryMeshTexture)
class hkMemoryMeshTexture : public hkMeshTexture
{
public:
    virtual bool equals(const hkMeshTexture* other) const;

    hkStringPtr m_filename;                                   // 10
    hkArray<unsigned char> m_data;                            // 18
    hkEnum<hkMeshTexture::Format, signed char> m_format;      // 28
    hkBool m_hasMipMaps;                                      // 29
    hkEnum<hkMeshTexture::FilterMode, signed char> m_filterMode;        // 2a
    hkEnum<hkMeshTexture::TextureUsageType, signed char> m_usageHint;   // 2b
    int m_textureCoordChannel;                                // 2c
};

bool hkMemoryMeshTexture::equals(const hkMeshTexture* other) const
{
    if (!other || !DAT_14656da00.equals(other->getClassType())) {
        return false;
    }
    const hkMemoryMeshTexture* otherTexture = static_cast<const hkMemoryMeshTexture*>(other);
    if (m_format != otherTexture->m_format || m_hasMipMaps != otherTexture->m_hasMipMaps
        || m_filterMode != otherTexture->m_filterMode || m_usageHint != otherTexture->m_usageHint
        || m_data.getSize() != otherTexture->m_data.getSize()
        || compareStrings(m_filename.cString(), otherTexture->m_filename.cString()) != 0
        || m_textureCoordChannel != otherTexture->m_textureCoordChannel) {
        return false;
    }
    return hkString::memCmp(m_data.begin(), otherTexture->m_data.begin(), m_data.getSize()) == 0;
}
}   // namespace f4m_141f5d670

// @f4 0x141f5d770
namespace f4m_141f5d770 {
extern unsigned char DAT_14656da00[];

void* FUN_141f5d770()
{
    return DAT_14656da00;
}
}   // namespace f4m_141f5d770

// @f4 0x141f5d780
namespace f4m_141f5d780 {
void FUN_141f5d780(uint8_t *argument1,int argument2,int64_t argument3)
{
  uint8_t *value1;
  int64_t value2;

  value2 = (int64_t)argument2;
  if (0 < argument2) {
    value1 = argument1;
    do {
      *value1 = value1[argument3 - (int64_t)argument1];
      value2 = value2 + -1;
      value1 = value1 + 1;
    } while (value2 != 0);
  }
  return;
}
}   // namespace f4m_141f5d780

// @f4 0x141f5d7b0
namespace f4m_141f5d7b0 {
// src: PC_PDB_2019 0x141f5d7b0

namespace hkMeshTexture {
    enum TextureUsageType {
        TEXTURE_USAGE_UNKNOWN = 0
    };
}

template <typename E, typename S>
struct hkEnum {
    S m_storage;
    hkEnum(E e) : m_storage(static_cast<S>(e)) {}
};

template struct hkEnum<hkMeshTexture::TextureUsageType, signed char>;
}   // namespace f4m_141f5d7b0

// @f4 0x141f5d7c0
namespace f4m_141f5d7c0 {
unsigned char* FUN_141f5d7c0(unsigned char* destination, unsigned char value)
{
    *destination = value;
    return destination;
}
}   // namespace f4m_141f5d7c0

// @f4 0x141f5d7d0
namespace f4m_141f5d7d0 {
unsigned char* FUN_141f5d7d0(unsigned char* destination, unsigned char value)
{
    *destination = value;
    return destination;
}
}   // namespace f4m_141f5d7d0

// @f4 0x141f5d7e0
namespace f4m_141f5d7e0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
};

extern unsigned char DAT_142e739d8[];

Object* FUN_141f5d7e0(Object* apArg1)
{
    apArg1->m8 = 0xffff0001;
    apArg1->m0 = DAT_142e739d8;
    return apArg1;
}
}   // namespace f4m_141f5d7e0

// @f4 0x141f5d800
namespace f4m_141f5d800 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    unsigned char m10; // +0x10
};

extern unsigned char DAT_142c4a7c0[];
void FUN_1414b01c0(void*);

void* FUN_141f5d800(Object* apArg1)
{
    FUN_1414b01c0(&apArg1->m10);
    apArg1->m0 = DAT_142c4a7c0;
    return DAT_142c4a7c0;
}
}   // namespace f4m_141f5d800

// @f4 0x141f5d840
namespace f4m_141f5d840 {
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

void FUN_141f5d840(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(DAT_145b02960));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_141f5d840

// @f4 0x141f5d870
namespace f4m_141f5d870 {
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

void FUN_141f5d870(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141f5d870

// @f4 0x141f5d950
namespace f4m_141f5d950 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

// TLS slot holding the calling thread's hkMemoryRouter.
extern unsigned long DAT_145b02960;
// hkBaseObject vtable.
extern const void* DAT_142c4a7c0[];

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

// The router's heap allocator pointer sits at +0x58.
inline hkMemoryAllocator& GetThreadHeap()
{
    void* router = TlsGetValue(DAT_145b02960);
    return **reinterpret_cast<hkMemoryAllocator**>(static_cast<uint8_t*>(router) + 0x58);
}

class hkStringPtr
{
public:
    ~hkStringPtr();

    const char* m_stringAndFlag;
};

class hkMemoryMeshTexture
{
public:
    struct Sampler
    {
        const void* const* vtable;
        uint16_t m_referenceCount;
        uint16_t m_memSize;
        hkStringPtr m_imgFilename;

        static void Free(void* p, size_t nbytes)
        {
            Sampler* object = static_cast<Sampler*>(p);
            if (object->m_memSize != 0xffff)
            {
                nbytes = object->m_memSize;
            }
            GetThreadHeap().blockFree(p, static_cast<int>(nbytes));
        }

        void* FUN_141f5d950(unsigned int flags);
    };
};

void* hkMemoryMeshTexture::Sampler::FUN_141f5d950(unsigned int flags)
{
    m_imgFilename.~hkStringPtr();
    vtable = DAT_142c4a7c0;
    if (flags & 1)
    {
        Free(this, sizeof(Sampler));
    }
    return this;
}
}   // namespace f4m_141f5d950

// @f4 0x141f5d9c0
namespace f4m_141f5d9c0 {
enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResult(hkResultEnum b) : m_enum(b) {}

    hkResultEnum m_enum;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqElem, int sizeElem);

    template<typename T>
    static void copy(T* dst, const T* src, int n)
    {
        for (int i = 0; i < n; ++i)
        {
            dst[i] = src[i];
        }
    }
};


template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }

    // src: PC_PDB_2019 0x141f5d9c0
    void _append(hkMemoryAllocator& alloc, const T* a, int numtoinsert)
    {
        const int newsize = m_size + numtoinsert;
        if (newsize > getCapacity())
        {
            _reserve(alloc, newsize);
        }
        hkArrayUtil::copy<T>(m_data + m_size, a, numtoinsert);
        m_size = newsize;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

template void hkArrayBase<unsigned char>::_append(hkMemoryAllocator& alloc, unsigned char const* a, int numtoinsert);
}   // namespace f4m_141f5d9c0

// @f4 0x141f5dab0
namespace f4m_141f5dab0 {
class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    hkReferencedObject() : m_memSizeAndRefCount(0xffff0001) {}
    unsigned int m_memSizeAndRefCount;
};

class hkMeshVertexBuffer : public hkReferencedObject
{
public:
};

class hkVertexFormat
{
public:
    hkVertexFormat() throw();
    char data[0x104];
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) : m_bool(static_cast<char>(b)) {}
    hkBool& operator=(bool b) { m_bool = static_cast<char>(b); return *this; }
    char m_bool;
};

template <class T>
struct hkArray
{
    hkArray() : m_data(0), m_size(0), m_capacityAndFlags(0x80000000) {}
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkMemoryMeshVertexBuffer : public hkMeshVertexBuffer
{
public:
    hkMemoryMeshVertexBuffer();

    hkVertexFormat m_format;                // 0x10
    int m_elementOffsets[32];               // 0x114
    hkArray<unsigned char> m_memory;        // 0x198
    int m_vertexStride;                     // 0x1a8
    hkBool m_locked;                          // 0x1ac
    int m_numVertices;                      // 0x1b0
    hkBool m_isBigEndian;                     // 0x1b4
    hkBool m_isSharable;                      // 0x1b5
};

// src: PC_PDB_2019 0x141f5dab0
hkMemoryMeshVertexBuffer::hkMemoryMeshVertexBuffer()
    : m_locked(false), m_numVertices(0), m_isBigEndian(false), m_isSharable(true)
{
    m_vertexStride = 0;
}
}   // namespace f4m_141f5dab0

// @f4 0x141f5dbb0
namespace f4m_141f5dbb0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x190];
    void* m198; // +0x198
    int m1a0; // +0x1a0
    int m1a4; // +0x1a4
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4(void*, int);
};

extern unsigned char DAT_142c4a7c0[];
extern unsigned char DAT_142ea3da8[];
extern unsigned char DAT_14382a4d0[];

void* FUN_141f5dbb0(Object* apArg1)
{
    apArg1->m0 = DAT_142ea3da8;
    int value = (&apArg1->m1a4)[0];
    apArg1->m1a0 = 0;
    if (value >= 0)
    {
        ((Object2*)DAT_14382a4d0)->vf4(apArg1->m198, value & 0x3fffffff);
    }
    apArg1->m198 = 0;
    apArg1->m1a4 = 0x80000000;
    apArg1->m0 = DAT_142c4a7c0;
    return DAT_142c4a7c0;
}
}   // namespace f4m_141f5dbb0

// @f4 0x141f5dc30
namespace f4m_141f5dc30 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x1ac];
    unsigned char m1ac; // +0x1ac
};

struct Object2
{
    int m0; // +0x0
    int m4; // +0x4
};

void FUN_141f5dec0(Object*, int, int, void*);

int FUN_141f5dc30(Object* apArg1, Object2* apArg2, void* apArg3)
{
    if (apArg1->m1ac != 0)
    {
        return 0;
    }
    FUN_141f5dec0(apArg1, apArg2->m0, apArg2->m4, apArg3);
    apArg1->m1ac = 1;
    return 1;
}
}   // namespace f4m_141f5dc30

// @f4 0x141f5dc70
namespace f4m_141f5dc70 {
struct hkVertexFormat
{
	struct Element
	{
		hkUint8 m_dataType;
		hkUint8 m_numValues;
		hkUint8 m_usage;
		hkUint8 m_subUsage;
		hkUint32 m_flags;
	};

	Element m_elements[32];
	int m_numElements;
};

class hkMeshVertexBuffer : public hkReferencedObject
{
public:
	enum LockResult
	{
		RESULT_FAILURE = 0,
		RESULT_OK = 1
	};

	struct LockInput
	{
		int m_startVertex;
		int m_numVertices;
		hkBool m_noWait;
		hkBool m_contiguousAccess;
		int m_lockFlags;
	};

	struct PartialLockInput
	{
		int m_numLockFlags;
		int m_elementIndices[32];
		hkUint8 m_lockFlags[32];
	};

	struct LockedVertices
	{
		struct Buffer
		{
			void* m_start;
			int m_stride;
			hkVertexFormat::Element m_element;
		};

		Buffer m_buffers[32];
		int m_numBuffers;
		int m_numVertices;
		hkBool m_isInterleaved;
	};

	virtual LockResult partialLock(const LockInput& input, const PartialLockInput& partialInput,
	                               LockedVertices& lockedOut) = 0;
};

class hkMemoryMeshVertexBuffer : public hkMeshVertexBuffer
{
public:
	virtual LockResult partialLock(const LockInput& input, const PartialLockInput& partialInput,
	                               LockedVertices& lockedOut);

private:
	hkVertexFormat m_format;
	int m_elementOffsets[32];
	hkArray<hkUint8, hkContainerHeapAllocator> m_memory;
	int m_vertexStride;
	hkBool m_locked;
	int m_numVertices;
	hkBool m_isBigEndian;
	hkBool m_isSharable;
};

// src: PC_PDB_2019 0x141f5dc70
hkMeshVertexBuffer::LockResult hkMemoryMeshVertexBuffer::partialLock(const LockInput& input,
                                                                     const PartialLockInput& partialInput,
                                                                     LockedVertices& lockedOut)
{
	if (m_locked)
	{
		return RESULT_FAILURE;
	}

	int numVertices = input.m_numVertices;
	if (numVertices < 0)
	{
		numVertices = m_numVertices - input.m_startVertex;
	}

	hkUint8* base = m_memory.begin() + m_vertexStride * input.m_startVertex;
	lockedOut.m_isInterleaved = true;
	lockedOut.m_numVertices = numVertices;
	int numBuffers = partialInput.m_numLockFlags;
	lockedOut.m_numBuffers = numBuffers;

	for (int i = 0; i < numBuffers; ++i)
	{
		int idx = partialInput.m_elementIndices[i];
		LockedVertices::Buffer& buf = lockedOut.m_buffers[i];
		buf.m_start = base + m_elementOffsets[idx];
		buf.m_stride = m_vertexStride;
		buf.m_element = m_format.m_elements[idx];
	}

	m_locked = true;
	return RESULT_OK;
}
}   // namespace f4m_141f5dc70

// @f4 0x141f5dd30
namespace f4m_141f5dd30 {
// Result of an operation that can fail.
struct hkResult
{
    hkResult() {}
    ~hkResult() {}

    unsigned char m_result;   // 0x00
};

class hkMeshVertexBuffer
{
public:
    struct LockedVertices;
};

// Helpers that read and write vertex arrays.
class hkMeshVertexBufferUtil
{
public:
    static hkResult getElementVectorArray(const hkMeshVertexBuffer::LockedVertices& lockedVertices,
                                          int elementIndex, float* data);
};

// Vertex buffer held in main memory.
class hkMemoryMeshVertexBuffer : public hkMeshVertexBuffer
{
public:
    virtual void setElementVectorArray(const hkMeshVertexBuffer::LockedVertices& lockedVertices,
                                       int elementIndex, const float* data);
};

// src: PC_PDB_2019 0x141f5dd30
void hkMemoryMeshVertexBuffer::setElementVectorArray(
    const hkMeshVertexBuffer::LockedVertices& lockedVertices, int elementIndex, const float* data)
{
    hkMeshVertexBufferUtil::getElementVectorArray(lockedVertices, elementIndex, const_cast<float*>(data));
}
}   // namespace f4m_141f5dd30

// @f4 0x141f5dd50
namespace f4m_141f5dd50 {
// src: PC_PDB_2019 0x141f5dd50
// Forwards to the shared vertex-buffer utility; the returned hkResult is ignored.

namespace hkMeshVertexBuffer
{
    struct LockedVertices
    {
        int m_numBuffers;
        int m_numVertices;
    };
}

struct hkResult
{
    enum Result
    {
        HK_FAILURE = 0,
        HK_SUCCESS = 1
    };

    Result m_result;

    hkResult() : m_result(HK_SUCCESS) {}
    hkResult(const hkResult& other) : m_result(other.m_result) {}
};

struct hkMeshVertexBufferUtil
{
    static hkResult setElementVectorArray(const hkMeshVertexBuffer::LockedVertices& lockedVertices,
                                          int elementIndex, const float* data);
};

class hkMemoryMeshVertexBuffer
{
public:
    void FUN_141f5dd50(const hkMeshVertexBuffer::LockedVertices& lockedVertices,
                       int elementIndex, const float* data);
};

void hkMemoryMeshVertexBuffer::FUN_141f5dd50(const hkMeshVertexBuffer::LockedVertices& lockedVertices,
                                             int elementIndex, const float* data)
{
    hkMeshVertexBufferUtil::setElementVectorArray(lockedVertices, elementIndex, data);
}
}   // namespace f4m_141f5dd50

// @f4 0x141f5dd70
namespace f4m_141f5dd70 {
// Result of an operation that can fail.
struct hkResult
{
    hkResult() {}
    ~hkResult() {}

    unsigned char m_result;   // 0x00
};

class hkMeshVertexBuffer
{
public:
    struct LockedVertices;
};

// Helpers that read and write vertex arrays.
class hkMeshVertexBufferUtil
{
public:
    static hkResult getElementIntArray(const hkMeshVertexBuffer::LockedVertices& lockedVertices,
                                       int elementIndex, int* data);
};

// Vertex buffer held in main memory.
class hkMemoryMeshVertexBuffer : public hkMeshVertexBuffer
{
public:
    virtual void setElementIntArray(const hkMeshVertexBuffer::LockedVertices& lockedVertices,
                                    int elementIndex, const int* data);
};

// src: PC_PDB_2019 0x141f5dd70
void hkMemoryMeshVertexBuffer::setElementIntArray(
    const hkMeshVertexBuffer::LockedVertices& lockedVertices, int elementIndex, const int* data)
{
    hkMeshVertexBufferUtil::getElementIntArray(lockedVertices, elementIndex, const_cast<int*>(data));
}
}   // namespace f4m_141f5dd70

// @f4 0x141f5dd90
namespace f4m_141f5dd90 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct hkResult
{
    hkResult(int e) : m_enum(e) {}
    int m_enum;
};

class hkMeshVertexBuffer
{
public:
    struct LockedVertices;
};

class hkMeshVertexBufferUtil
{
public:
    static hkResult setElementIntArray(const hkMeshVertexBuffer::LockedVertices& lockedVertices, int elementIndex, const int* data);
};

class hkMemoryMeshVertexBuffer
{
public:
    void setElementIntArray(const hkMeshVertexBuffer::LockedVertices& lockedVertices, int elementIndex, const int* data);
};

// src: PC_PDB_2019 0x141f5dd90
void hkMemoryMeshVertexBuffer::setElementIntArray(const hkMeshVertexBuffer::LockedVertices& lockedVertices, int elementIndex, const int* data)
{
    hkMeshVertexBufferUtil::setElementIntArray(lockedVertices, elementIndex, data);
}
}   // namespace f4m_141f5dd90

// @f4 0x141f5ddb0
namespace f4m_141f5ddb0 {
struct Object;

struct Object
{
    uint8_t pad0[0x1ac];
    unsigned char m1ac; // +0x1ac
};


void FUN_141f5ddb0(Object* apArg1)
{
    apArg1->m1ac = 0;
}
}   // namespace f4m_141f5ddb0

// @f4 0x141f5de90
namespace f4m_141f5de90 {
void FUN_141f5de90(int64_t argument1,int argument2,int64_t *argument3)
{
  *argument3 = (int64_t)*(int *)(argument1 + 0x114 + (int64_t)argument2 * 4) +
             *(int64_t *)(argument1 + 0x198);
  *(uint32_t *)(argument3 + 1) = *(uint32_t *)(argument1 + 0x1a8);
  *(uint64_t *)((int64_t)argument3 + 0xc) = *(uint64_t *)(argument1 + 0x10 + (int64_t)argument2 * 8)
  ;
  return;
}
}   // namespace f4m_141f5de90

// @f4 0x141f5dec0
namespace f4m_141f5dec0 {
struct Element { unsigned char unk00[8]; };
struct hkVertexFormat
{
    Element m_elements[32];
    int m_numElements;
};
struct hkMeshVertexBuffer
{
    struct LockedVertices
    {
        struct Buffer
        {
            const char* m_start;
            int m_strideInBytes;
            Element m_element;
        };
        Buffer m_buffers[32];
        int m_numBuffers;
        int m_numVertices;
        bool m_isInterleaved;
    };
};
class hkMemoryMeshVertexBuffer
{
public:
    void* vtbl;
    char unk08[8];
    hkVertexFormat m_format;
    int m_elementOffsets[32];
    char unk194[4];
    char* m_memory;
    char unk1a0[8];
    int m_vertexStride;
    char unk1ac[4];
    int m_numVertices;
    void FUN_141f5dec0(int startVertex, int numVertices, hkMeshVertexBuffer::LockedVertices& lockedVerticesOut);
};
// src: PC_PDB_2019 0x141f5dec0
void hkMemoryMeshVertexBuffer::FUN_141f5dec0(int startVertex, int numVertices, hkMeshVertexBuffer::LockedVertices& lockedVerticesOut)
{
    if (numVertices < 0)
        numVertices = m_numVertices - startVertex;
    const char* base = m_memory + m_vertexStride * startVertex;
    lockedVerticesOut.m_isInterleaved = true;
    lockedVerticesOut.m_numVertices = numVertices;
    int n = m_format.m_numElements;
    lockedVerticesOut.m_numBuffers = n;
    for (int i = 0; i < n; i++)
    {
        hkMeshVertexBuffer::LockedVertices::Buffer& b = lockedVerticesOut.m_buffers[i];
        b.m_start = base + m_elementOffsets[i];
        b.m_strideInBytes = m_vertexStride;
        b.m_element = m_format.m_elements[i];
    }
}
}   // namespace f4m_141f5dec0

// @f4 0x141f5df60
namespace f4m_141f5df60 {
extern void FUN_141ac7ae0(uint64_t);
extern uint64_t FUN_141ac7cf0(uint64_t);
extern uint64_t FUN_141f5e0b0(uint64_t, uint64_t);

void FUN_141f5df60(int64_t argument1,uint64_t argument2)
{
  uint32_t value1;
  int value2;

  FUN_141ac7ae0((uint64_t)(argument1 + 0x10));
  *(uint32_t *)(argument1 + 0x1b0) = 0;
  value1 = (uint32_t)FUN_141f5e0b0((uint64_t)(argument2), (uint64_t)(argument1 + 0x114));
  *(uint32_t *)(argument1 + 0x1a8) = value1;
  value2 = (int)FUN_141ac7cf0((uint64_t)(argument2));
  *(bool *)(argument1 + 0x1b5) = value2 == 0;
  return;
}
}   // namespace f4m_141f5df60

// @f4 0x141f5dfc0
namespace f4m_141f5dfc0 {
// Havok 2014.1: hkMeshVertexBuffer.h

struct hkVertexFormat
{
	enum { MAX_ELEMENTS = 32 };

	struct Element
	{
		hkUint8 m_dataType;
		hkUint8 m_numValues;
		hkUint8 m_usage;
		hkUint8 m_subUsage;
		hkUint8 m_flags;
		hkUint8 m_pad[3];
	};

	hkVertexFormat();
	hkVertexFormat(const hkVertexFormat& rhs);

	struct Element m_elements[hkVertexFormat::MAX_ELEMENTS];
	int m_numElements;
};

class hkMeshVertexBuffer : public hkReferencedObject
{
	public:
		struct LockedVertices;
		struct LockInput;
		struct PartialLockInput;
		enum LockResult { RESULT_FAILURE = 0, RESULT_SUCCESS = 1, RESULT_IN_USE = 2 };

		hkMeshVertexBuffer() {}

		virtual hkMeshVertexBuffer* clone() = 0;
		virtual bool isSharable() = 0;
		virtual void getVertexFormat( hkVertexFormat& formatOut ) = 0;
		virtual int getNumVertices() = 0;
		virtual LockResult lock( const LockInput& input, LockedVertices& lockedVerticesOut ) = 0;
		virtual LockResult partialLock( const LockInput& input, const PartialLockInput& partialInput, LockedVertices& lockedOut) = 0;
		virtual void getElementVectorArray(const LockedVertices& lockedVertices, int elementIndex, hkFloat32* compData) = 0;
		virtual void setElementVectorArray(const LockedVertices& lockedVertices, int elementIndex, const hkFloat32* compData) = 0;
		virtual void getElementIntArray(const LockedVertices& lockedVertices, int elementIndex, int* compData) = 0;
		virtual void setElementIntArray(const LockedVertices& lockedVertices, int elementIndex, const int* compData) = 0;
		virtual void unlock( const LockedVertices& lockedVertices ) = 0;
};

// Havok 2014.1: hkMemoryMeshVertexBuffer.h
class hkMemoryMeshVertexBuffer : public hkMeshVertexBuffer
{
	public:
		hkMemoryMeshVertexBuffer(const hkVertexFormat& format, int numVertices);
		virtual ~hkMemoryMeshVertexBuffer();

		void setNumVerticesAndZero(int numVertices);


		virtual void getVertexFormat( hkVertexFormat& formatOut );
		virtual int getNumVertices() { return m_numVertices; }
		virtual LockResult lock( const LockInput& input, LockedVertices& lockedVerticesOut );
		virtual LockResult partialLock( const LockInput& input, const PartialLockInput& partialInput, LockedVertices& lockedOut);
		virtual void getElementVectorArray(const LockedVertices& lockedVertices, int elementIndex, hkFloat32* compData);
		virtual void setElementVectorArray(const LockedVertices& lockedVertices, int elementIndex, const hkFloat32* compData);
		virtual void getElementIntArray(const LockedVertices& lockedVertices, int elementIndex, int* compData);
		virtual void setElementIntArray(const LockedVertices& lockedVertices, int elementIndex, const int* compData);
		virtual void unlock( const LockedVertices& lockedVertices );
		virtual hkMeshVertexBuffer* clone();
		virtual bool isSharable() { return m_isSharable; }

	protected:
		struct hkVertexFormat m_format;
		int m_elementOffsets[hkVertexFormat::MAX_ELEMENTS];
		hkArray<hkUint8> m_memory;
		int m_vertexStride;
		hkBool m_locked;
		int m_numVertices;
		hkBool m_isBigEndian;
		hkBool m_isSharable;
};

// src: PC_PDB_2019 0x141f5dfc0
void hkMemoryMeshVertexBuffer::setNumVerticesAndZero(int numVertices)
{
	const int size = m_vertexStride * numVertices;
	const int alignedSize = (size + 15) & ~15;
	m_memory.setSize(alignedSize);
	hkString::memClear16(m_memory.begin(), alignedSize >> 4);
	m_numVertices = numVertices;
	m_memory.setSizeUnchecked(size);
}
}   // namespace f4m_141f5dfc0
