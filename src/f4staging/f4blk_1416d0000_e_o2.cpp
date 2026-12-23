// src/f4staging/f4blk_1416d0000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x1416de030
namespace f4m_1416de030 {
class Type_145b03130;

class Type_145b03130
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4(unsigned int, unsigned int, unsigned __int64, unsigned __int64, unsigned int);
};

extern Type_145b03130* DAT_145b03130;

void FUN_1416de030(unsigned int auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned int auiArg3)
{
	Type_145b03130* v0 = DAT_145b03130;
	v0->V4(3, (unsigned int)auiArg0, auiArg1, auiArg2, (unsigned int)auiArg3);
}
}   // namespace f4m_1416de030

// @f4 0x1416de070
namespace f4m_1416de070 {
class hkClass;

// src: Havok 2014.1.0 SDK (Common/Base/Object/hkBaseObject.h)
class hkBaseObject {
public:
    virtual ~hkBaseObject();
    virtual void __first_virtual_table_function__();
};

// src: Havok 2014.1.0 SDK (Common/Base/Object/hkReferencedObject.h and .inl)
class hkReferencedObject : public hkBaseObject {
public:
    virtual const hkClass* getClassType() const;
    virtual void deleteThisReferencedObject() const;

    void removeReference() const {
        if ((memSizeAndRefCount >> 16 & 0xFFFF) != 0) {
            uint32_t oldVal;
            uint32_t newVal;
            do {
                oldVal = memSizeAndRefCount;
                newVal = (oldVal & 0xFFFF0000) | (((oldVal & 0xFFFF) - 1) & 0xFFFF);
            } while (_InterlockedCompareExchange(reinterpret_cast<long*>(const_cast<uint32_t*>(&memSizeAndRefCount)), newVal, oldVal) != oldVal);
            if ((newVal & 0xFFFF) == 0) {
                deleteThisReferencedObject();
            }
        }
    }

    uint32_t memSizeAndRefCount;
};

// src: Havok 2014.1.0 SDK (Common/Base/System/Io/Writer/hkStreamWriter.h)
class hkStreamWriter : public hkReferencedObject {
};

// Stand-in for the error stream: a ref-counted object whose writer sits at offset 0x10.
// src: Havok 2014.1.0 SDK (Common/Base/System/Error/hkError.h, hkErrStream; Common/Base/System/Io/OStream/hkOStream.h, hkOstream)
struct hkErrStream {
    void* vtable;
    uint32_t memSizeAndRefCount;
    uint32_t field_0c;
    hkStreamWriter* writer;
};

extern char DAT_142dc0e20;

hkErrStream* FUN_14174cb40(hkErrStream* stream, int flag);
// A boolean wrapped in a class so that its size is fixed.  src: Havok 2014.1.0 SDK
class hkBool {
public:
    hkBool(bool b) { m_bool = static_cast<char>(b); }

    char m_bool;
};

hkStreamWriter* FUN_141897210(void* memory, void* buf, int bufSize, hkBool isString);

// Builds a writer in the buffer's tail over the rest of the buffer and installs it as the stream's writer.
hkErrStream* FUN_1416de070(hkErrStream* stream, void* buf, int bufSize)
{
    FUN_14174cb40(stream, 0);
    stream->vtable = &DAT_142dc0e20;
    char* memory = static_cast<char*>(buf) - 0x30 + bufSize;
    hkStreamWriter* newWriter = memory ? FUN_141897210(memory, buf, bufSize - 0x30, true) : 0;
    if (stream->writer && stream->writer != newWriter) {
        stream->writer->removeReference();
    }
    stream->writer = newWriter;
    return stream;
}
}   // namespace f4m_1416de070

// @f4 0x1416de130
namespace f4m_1416de130 {
struct Object
{
	void** pVtable;
	char pad08[0x8];
	unsigned __int64 u10;
};
extern void* DAT_142dc0e20[];
void FUN_14174ceb0(Object* apThis);

void FUN_1416de130(Object* apThis)
{
	apThis->u10 = 0;
	apThis->pVtable = DAT_142dc0e20;
	FUN_14174ceb0(apThis);
}
}   // namespace f4m_1416de130

// @f4 0x1416de150
namespace f4m_1416de150 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned short m8;
    void FUN_1416de150(void* apArg2);
};

extern unsigned char DAT_142dc0e48[];
extern unsigned char DAT_142dc0e70[];
extern unsigned char DAT_142dc0e84[];
extern unsigned char DAT_142dc0e8c[];
extern unsigned char DAT_142dc0e90[];
extern unsigned char DAT_142dc0ec8[];
extern unsigned char DAT_142dc0f00[];
extern unsigned char DAT_142dc0f70[];
extern unsigned char DAT_142dc0f90[];
extern unsigned char DAT_142dc0fc8[];

int FUN_1416de030(int, void*, const char*, int) throw();
void* FUN_1416de070(void*, void*, int);
void FUN_1416de130(void*);
void* FUN_14174cf70(void*, void*);
void* FUN_14174d030(void*, void*);
void* FUN_14174d100(void*, int);
template<class T> inline T QLoad(const T& v) { return v; }

void Object::FUN_1416de150(void* apArg2)
{
    unsigned char tmp[512];
    Object& self = *this;
    unsigned char tmp2[32];
    FUN_1416de070(tmp2, tmp, 0x200);
    int32_t value2 = QLoad(self.m8);
    void* result2 = FUN_14174d030(tmp2, DAT_142dc0e48);
    
    void* result3 = FUN_14174cf70(result2, this);
    void* result5 = FUN_14174d100((FUN_14174d030(result3, DAT_142dc0e70)), value2);
    void* result6 = FUN_14174d030(result5, DAT_142dc0e84);
    void* result7 = FUN_14174d030(result6, apArg2);
    void* __restrict result8 = FUN_14174d030(result7, DAT_142dc0e8c);
    void* result9 = FUN_14174d030(result8, DAT_142dc0e90);
    void* result10 = FUN_14174d030(result9, DAT_142dc0ec8);
    void* result11 = FUN_14174d030(result10, DAT_142dc0f00);
    void* result12 = FUN_14174d030(result11, DAT_142dc0f70);
    FUN_14174d030(result12, DAT_142dc0f90);
    int result14 = FUN_1416de030(0x2c66f2d8, tmp, (const char *)(DAT_142dc0fc8), 0x26);
    if (result14)
    {
        __debugbreak();
    }
    FUN_1416de130(tmp2);
}
}   // namespace f4m_1416de150

// @f4 0x1416de270
namespace f4m_1416de270 {
extern "C" void FUN_1416de070(void* self, void* buf, uint32_t size);
extern "C" void FUN_14174d030(void* self, void* out);
extern "C" int FUN_1416de030(uint32_t id, void* buf, const char* file, uint32_t line);
extern "C" void FUN_1416de130(void* self);

extern "C" const char DAT_142dc0fc8[];

extern "C" void FUN_1416de270(void* self)
{
    uint8_t buf40[0x200];
    uint8_t buf20[0x20];
    FUN_1416de070(buf20, buf40, 0x200);
    FUN_14174d030(buf20, self);
    if (FUN_1416de030(0x2636fe25U, buf40, DAT_142dc0fc8, 0x2d) != 0) {
        __debugbreak();
    }
    FUN_1416de130(buf20);
}
}   // namespace f4m_1416de270

// @f4 0x1416de2f0
namespace f4m_1416de2f0 {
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
void FUN_1416de2f0(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_1416de2f0

// @f4 0x1416de340
namespace f4m_1416de340 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_1416de130(void* self);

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

hkObj* target_1416de340(hkObj* self, uint32_t flags) {
    FUN_1416de130(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x18 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_1416de340

// @f4 0x1416de3c0
namespace f4m_1416de3c0 {
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();

    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };

    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long* word = const_cast<long*>(&m_memSizeAndRefCount);
            long oldVal;
            long newVal;
            do {
                oldVal = *word;
                newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(newVal) == 0) {
                const_cast<hkReferencedObject*>(this)->deleteObj();
            }
        }
    }
};

struct Obj_1416de3c0 : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void setAndDontIncrementRefCount(T* e);
};

// src: PC_PDB_2019 0x1416de3c0
template <>
void hkRefPtr<Obj_1416de3c0>::setAndDontIncrementRefCount(Obj_1416de3c0* e) {
    if (m_pntr && m_pntr != e) {
        m_pntr->removeReference();
    }
    m_pntr = e;
}
}   // namespace f4m_1416de3c0

// @f4 0x1416de480
namespace f4m_1416de480 {
struct PathHolder_1416de480
{
    uint64_t unk00;
    const char* path;
};

const char* FUN_141654c00(const char* text, int character);

const char* FUN_1416de480(PathHolder_1416de480* holder)
{
    const char* found = FUN_141654c00((const char*)((uintptr_t)holder->path & ~(uintptr_t)1), 0x2f);
    if (found != 0)
    {
        const char* p = found;
        do
        {
            ++p;
        } while (*p == '/');
        if (*p != 0)
            return p;
    }
    return (const char*)((uintptr_t)holder->path & ~(uintptr_t)1);
}
}   // namespace f4m_1416de480

// @f4 0x1416de4f0
namespace f4m_1416de4f0 {
class hkStringPtr
{
public:
	hkStringPtr& operator=(const char* s);
	const char* m_stringAndFlag;
};

template <class BITS, class STORAGE>
class hkFlags
{
public:
	STORAGE m_storage;
};

class hkFileSystem
{
public:
	typedef __int64 TimeStamp;

	class Entry
	{
	public:
		enum FlagValues {};
		void setAll(hkFileSystem* fs, const char* fullPath, hkFlags<FlagValues, unsigned int> flags, TimeStamp mt, __int64 sz);

		hkFileSystem* m_fs;                          // 00
		hkStringPtr m_path;                          // 08
		TimeStamp m_mtime;                           // 10
		__int64 m_size;                              // 18
		hkFlags<FlagValues, unsigned int> m_flags;   // 20
	};
};

// src: PC_PDB_2019 0x1416de4f0
void hkFileSystem::Entry::setAll(hkFileSystem* fs, const char* fullPath, hkFlags<FlagValues, unsigned int> flags, TimeStamp mt, __int64 sz)
{
	m_fs = fs;
	m_path = fullPath;
	m_flags = flags;
	m_mtime = mt;
	m_size = sz;
}
}   // namespace f4m_1416de4f0

// @f4 0x1416de540
namespace f4m_1416de540 {
typedef void (*Callback4V)(uint64_t, uint64_t, uint64_t, uint64_t);

uint64_t FUN_1416de540(uint64_t *argument1,uint64_t argument2,uint32_t argument3)
{
  ((Callback4V)(*(uint64_t *)(*(int64_t *)*argument1 + 0x20)))((uint64_t)((int64_t *)*argument1), (uint64_t)(argument2), (uint64_t)(argument1[1] & 0xfffffffffffffffe), (uint64_t)(argument3));
  return argument2;
}
}   // namespace f4m_1416de540

// @f4 0x1416de570
namespace f4m_1416de570 {
typedef void (*Callback4V)(uint64_t, uint64_t, uint64_t, uint64_t);

uint64_t FUN_1416de570(uint64_t *argument1,uint64_t argument2,uint32_t argument3)
{
  ((Callback4V)(*(uint64_t *)(*(int64_t *)*argument1 + 0x28)))((uint64_t)((int64_t *)*argument1), (uint64_t)(argument2), (uint64_t)(argument1[1] & 0xfffffffffffffffe), (uint64_t)(argument3));
  return argument2;
}
}   // namespace f4m_1416de570

// @f4 0x1416de6a0
namespace f4m_1416de6a0 {
// src: PC_PDB_2019 0x1416de6a0

class hkFileSystem
{
public:
    struct Entry
    {
        hkStringPtr m_name;
        unsigned char m_pad[0x28 - sizeof(hkStringPtr)];
    };

    struct Impl : public hkReferencedObject
    {
        virtual bool getNext(Entry& entry);
    };

    class Iterator
    {
    public:
        bool advance();

        hkRefPtr<hkFileSystem> m_fs;
        const char* m_wildcard;
        hkRefPtr<Impl> m_impl;
        Entry m_entry;
        hkArray<hkStringPtr, hkContainerHeapAllocator> m_todo;
    };

    virtual void vf00();
    virtual void vf08();
    virtual void vf10();
    virtual void vf18();
    virtual void vf20();
    virtual void vf28();
    virtual void vf30();
    virtual void vf38();
    virtual void vf40();
    virtual hkRefNew<Impl> createIterator(const char* name, const char* wildcard);
};

// src: PC_PDB_2019 0x1416de6a0
bool hkFileSystem::Iterator::advance()
{
    for (;;)
    {
        if (m_impl.val())
        {
            if (m_impl->getNext(m_entry))
                return true;

            m_impl = (Impl*)0;
        }

        if (m_todo.getSize() == 0)
            return false;

        hkStringPtr& top = m_todo.back();
        m_impl = m_fs->createIterator(top.cString(), m_wildcard);

        m_todo.popBack(1);
    }
}
}   // namespace f4m_1416de6a0

// @f4 0x1416de7d0
namespace f4m_1416de7d0 {
extern "C" char* FUN_141654cc0(char* result, const char* str, const char* suffix);

typedef struct
{
    typedef struct
    {
        static bool nameAcceptable(const char* name, const char* wildcard);
    } Iterator;
} hkFileSystem;

bool hkFileSystem::Iterator::nameAcceptable(const char* name, const char* wildcard) // src: PC_PDB_2019 0x1416de7d0
{
    const char first = name[0];
    if (first == 0)
        return false;
    if (first == '.')
    {
        const char second = name[1];
        if (second == 0 || (second == '.' && name[2] == 0))
            return false;
    }
    if (wildcard == nullptr)
        return true;
    char result;
    return FUN_141654cc0(&result, name, wildcard + 1)[0] != 0;
}
}   // namespace f4m_1416de7d0

// @f4 0x1416dead0
namespace f4m_1416dead0 {
struct Item8_1416dead0 {
    void* unk00; 
};

void FUN_1414b0180(Item8_1416dead0* item, void* arg);

void FUN_1416dead0(Item8_1416dead0* items, int count, void* arg)
{
    for (int i = 0; i < count; ++i) {
        if (items != 0) {
            FUN_1414b0180(items, arg);
        }
        ++items;
    }
}
}   // namespace f4m_1416dead0

// @f4 0x1416deba0
namespace f4m_1416deba0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    unsigned char m8; // +0x8
    uint8_t pad9[0x7];
    void* m10; // +0x10
    void* m18; // +0x18
    int m20; // +0x20
};

struct Object2
{
    void* m0; // +0x0
    unsigned char m8; // +0x8
    uint8_t pad9[0x7];
    void* m10; // +0x10
    void* m18; // +0x18
    int m20; // +0x20
};

void FUN_1414b0180(void*, void*);

void* FUN_1416deba0(Object2* apArg1, Object* apArg2)
{
    apArg1->m0 = apArg2->m0;
    FUN_1414b0180(&apArg1->m8, &apArg2->m8);
    apArg1->m10 = apArg2->m10;
    apArg1->m18 = apArg2->m18;
    apArg1->m20 = apArg2->m20;
    return apArg1;
}
}   // namespace f4m_1416deba0

// @f4 0x1416debf0
namespace f4m_1416debf0 {
struct Container_1416debf0
{
    void* unk00;                     
    uint64_t unk08;                  
    void* unk10;                     
    int64_t unk18;                   
    uint32_t unk20;                  
};

void FUN_1414b0100(void* self);

Container_1416debf0* FUN_1416debf0(Container_1416debf0* self)
{
    self->unk00 = 0;
    FUN_1414b0100(&self->unk08);
    self->unk10 = 0;
    self->unk18 = -1;
    self->unk20 = 0;
    return self;
}
}   // namespace f4m_1416debf0

// @f4 0x1416dec40
namespace f4m_1416dec40 {
struct hkReferencedObject {
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };
};

struct hkRefPtr_1416dec40 {
    hkReferencedObject* m_pntr;
    ~hkRefPtr_1416dec40();
};

hkRefPtr_1416dec40::~hkRefPtr_1416dec40() {
    hkReferencedObject* ptr = m_pntr;
    if (ptr && ptr->m_memSizeAndFlags != 0) {
        long oldVal;
        long newVal;
        do {
            oldVal = ptr->m_memSizeAndRefCount;
            newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
        } while (_InterlockedCompareExchange(&ptr->m_memSizeAndRefCount, newVal, oldVal) != oldVal);
        if ((uint16_t)newVal == 0) {
            ptr->deleteObj();
        }
    }
    m_pntr = nullptr;
}
}   // namespace f4m_1416dec40

// @f4 0x1416deca0
namespace f4m_1416deca0 {
struct hkReferencedObject {
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };
};

struct hkRefPtr_1416deca0 {
    hkReferencedObject* m_pntr;
    ~hkRefPtr_1416deca0();
};

hkRefPtr_1416deca0::~hkRefPtr_1416deca0() {
    hkReferencedObject* ptr = m_pntr;
    if (ptr && ptr->m_memSizeAndFlags != 0) {
        long oldVal;
        long newVal;
        do {
            oldVal = ptr->m_memSizeAndRefCount;
            newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
        } while (_InterlockedCompareExchange(&ptr->m_memSizeAndRefCount, newVal, oldVal) != oldVal);
        if ((uint16_t)newVal == 0) {
            ptr->deleteObj();
        }
    }
    m_pntr = nullptr;
}
}   // namespace f4m_1416deca0

// @f4 0x1416ded10
namespace f4m_1416ded10 {
typedef volatile long LockedLong;
extern "C" void FUN_1414b01c0(void* p);

union hkRefCountBits {
    uint32_t m_raw;
    struct { uint16_t m_lo; uint16_t m_hi; } m_words;
    struct { unsigned m_count : 16; unsigned m_flags : 16; } m_bits;
};

struct hkMemoryAllocator {
    virtual void slot0() = 0;
    virtual void slot1() = 0;
    virtual void slot2() = 0;
    virtual void slot3() = 0;
    virtual void deallocate(void* p, uint32_t bytes) = 0;
};
extern "C" unsigned char DAT_14382a4d0[8];

struct hkStringPtr { const char* m_string; };

struct hkRefCounted {
    virtual void slot0() = 0;
    virtual void slot1() = 0;
    virtual void slot2() = 0;
    virtual void destroy() = 0;
    hkRefCountBits m_refCount;
};

__forceinline void removeRef(hkRefCounted* obj)
{
    if (obj == nullptr || obj->m_refCount.m_words.m_hi == 0)
        return;
    uint32_t newValue;
    for (;;) {
        const uint32_t oldValue = obj->m_refCount.m_raw;
        hkRefCountBits next;
        next.m_raw = oldValue;
        --next.m_bits.m_count;
        newValue = next.m_raw;
        if ((uint32_t)_InterlockedCompareExchange((LockedLong*)&obj->m_refCount.m_raw, (long)newValue, (long)oldValue) == oldValue)
            break;
    }
    if ((uint16_t)newValue == 0)
        obj->destroy();
}

__forceinline void clearRefPtr(hkRefCounted*& ptr)
{
    hkRefCounted* const obj = ptr;
    if (obj != nullptr && obj->m_refCount.m_words.m_hi != 0) {
        uint32_t newValue;
        for (;;) {
            const uint32_t oldValue = obj->m_refCount.m_raw;
            hkRefCountBits next;
            next.m_raw = oldValue;
            --next.m_bits.m_count;
            newValue = next.m_raw;
            if ((uint32_t)_InterlockedCompareExchange((LockedLong*)&obj->m_refCount.m_raw, (long)newValue, (long)oldValue) == oldValue)
                break;
        }
        if ((uint16_t)newValue == 0)
            obj->destroy();
    }
    ptr = nullptr;
}

template <int MASK, int ITEM_SIZE>
__forceinline void deallocateBlock(void* block, int capacity)
{
    const uint32_t bytes = (uint32_t)((capacity & MASK) * ITEM_SIZE);
    reinterpret_cast<hkMemoryAllocator*>(DAT_14382a4d0)->deallocate(block, bytes);
}

struct hkArray {
    hkStringPtr* m_data;
    int m_size;
    int m_capacity;
    int getSize() const { return m_size; }
};

namespace hkFileSystem {
class Iterator {
public:
    ~Iterator();
    void* m_fs;
    const char* m_wildcard;
    hkRefCounted* m_impl;
    unsigned char m_entry[40];
    hkArray m_todo;
};

// src: PC_PDB_2019 0x1416ded10
Iterator::~Iterator()
{
    hkStringPtr* const data = m_todo.m_data;
    for (int i = m_todo.getSize() - 1; i >= 0; --i) {
        FUN_1414b01c0(&data[i]);
    }

    const int cap = m_todo.m_capacity;
    m_todo.m_size = 0;
    if (cap >= 0) {
        void* const block = m_todo.m_data;
        deallocateBlock<0x3fffffff, (int)sizeof(hkStringPtr)>(block, cap);
    }

    hkStringPtr* const entry = (hkStringPtr*)((unsigned char*)this + 0x20);
    m_todo.m_data = nullptr;
    m_todo.m_capacity = (int)0x80000000u;
    FUN_1414b01c0(entry);

    clearRefPtr(m_impl);
    clearRefPtr((hkRefCounted*&)m_fs);
}
}
}   // namespace f4m_1416ded10

// @f4 0x1416dee20
namespace f4m_1416dee20 {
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

void FUN_1416dee20(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(DAT_145b02960));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_1416dee20

// @f4 0x1416dee50
namespace f4m_1416dee50 {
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

void FUN_1416dee50(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(DAT_145b02960));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_1416dee50

// @f4 0x1416dee80
namespace f4m_1416dee80 {
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();

    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };

    void addReference() const {
        if (m_memSizeAndFlags != 0) {
            long* word = const_cast<long*>(&m_memSizeAndRefCount);
            long oldVal;
            long newVal;
            do {
                oldVal = *word;
                newVal = oldVal ^ ((oldVal ^ (oldVal + 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        }
    }

    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long* word = const_cast<long*>(&m_memSizeAndRefCount);
            long oldVal;
            long newVal;
            do {
                oldVal = *word;
                newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(newVal) == 0) {
                const_cast<hkReferencedObject*>(this)->deleteObj();
            }
        }
    }
};

class Obj_1416dee80 : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void operator=(T* e);
};

// src: PC_PDB_2019 0x1416dee80
template <>
void hkRefPtr<Obj_1416dee80>::operator=(Obj_1416dee80* e) {
    if (e) {
        e->addReference();
    }
    if (m_pntr) {
        m_pntr->removeReference();
    }
    m_pntr = e;
}
}   // namespace f4m_1416dee80

// @f4 0x1416def10
namespace f4m_1416def10 {
// src: reasoned 0x1416def10
class hkRefObj {
public:
    virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void deleteThisInternal();
    long m_refDword;
    void removeReference()
    {
        if ((short)(m_refDword >> 16)) {
            long cur, nxt;
            do {
                cur = m_refDword;
                nxt = cur ^ (((cur - 1) ^ cur) & 0xffff);
            } while (_InterlockedCompareExchange(&m_refDword, nxt, cur) != cur);
            if ((short)nxt == 0)
                deleteThisInternal();
        }
    }
};
struct hkRefNew_x { hkRefObj* m_pntr; };
struct hkRefPtr_x { hkRefObj* m_pntr; };
void FUN_1416def10(hkRefPtr_x* self, hkRefNew_x e)
{
    hkRefObj* old = self->m_pntr;
    if (old) {
        old->removeReference();
    }
    self->m_pntr = e.m_pntr;
}
}   // namespace f4m_1416def10

// @f4 0x1416defa0
namespace f4m_1416defa0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    int mc; // +0xc
};

struct Object2
{
    void* m0; // +0x0
    unsigned char m8; // +0x8
    uint8_t pad9[0x7];
    void* m10; // +0x10
    void* m18; // +0x18
    int m20; // +0x20
};

struct Object3
{
    void* m0; // +0x0
    unsigned char m8; // +0x8
    uint8_t pad9[0x7];
    void* m10; // +0x10
    void* m18; // +0x18
    int m20; // +0x20
};

void FUN_1414b0180(void*, void*);
void FUN_1414d7200(void*, Object*, int);

void FUN_1416defa0(Object* apArg1, void* apArg2, Object2* apArg3)
{
    if (apArg1->m8 == (apArg1->mc & 0x3fffffff))
    {
        FUN_1414d7200(apArg2, apArg1, 0x28);
    }
    Object3* value4 = (Object3*)((uint8_t*)apArg1->m0 + (__int64)apArg1->m8 * 40);
    if (((uint8_t*)apArg1->m0 + (__int64)apArg1->m8 * 40) != 0)
    {
        Object3* sub = (Object3*)((uint8_t*)apArg1->m0 + (__int64)apArg1->m8 * 40);
        sub->m0 = apArg3->m0;
        FUN_1414b0180(&sub->m8, &apArg3->m8);
        sub->m10 = apArg3->m10;
        sub->m18 = apArg3->m18;
        sub->m20 = apArg3->m20;
        value4 = sub;
    }
    ++apArg1->m8;
}
}   // namespace f4m_1416defa0
