// src/f4staging/f4blk_1428f0000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stddef.h>
#include <new>
#include <intrin.h>
#include <string.h>

// @f4 0x1428f6040
namespace f4m_1428f6040 {
extern "C" void* FUN_1428f6040(void* self, uint64_t offset, uint32_t align, void* arg)
{
    void** vtable = *reinterpret_cast<void***>(self);
    void* result = reinterpret_cast<void*(*)(void*, uint64_t, void*)>(vtable[1])(self, offset + 4 + align, arg);
    if (result == nullptr) {
        return nullptr;
    }
    uint64_t aligned = (reinterpret_cast<uint64_t>(result) + align + 3) & ~(static_cast<uint64_t>(align) - 1);
    *reinterpret_cast<uint32_t*>(aligned - 4) = static_cast<uint32_t>(aligned - reinterpret_cast<uint64_t>(result));
    return reinterpret_cast<void*>(aligned);
}
}   // namespace f4m_1428f6040

// @f4 0x1428f61c0
namespace f4m_1428f61c0 {
void FUN_1428e63d0(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* FUN_1428f61c0(void* apArg1, int apArg2)
{
    FUN_1428e63d0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1428f61c0

// @f4 0x1428f6200
namespace f4m_1428f6200 {
namespace Umbra {

class Allocator {
  public:
    virtual ~Allocator() {}
    virtual void *allocate(size_t size, const char *info) = 0;
    virtual void deallocate(void *ptr) = 0;
};

class OutOfMemoryException {};

struct Vector3 {
    float x, y, z;
    Vector3() {}
    Vector3(const Vector3 &v) : x(v.x), y(v.y), z(v.z) {}
};

struct AABB {
    Vector3 mn;
    Vector3 mx;
    __forceinline bool isOK() const { return mn.x <= mx.x && mn.y <= mx.y && mn.z <= mx.z; }
    __forceinline bool contains(const AABB &o) const {
        return o.mn.x >= mn.x && mx.x >= o.mx.x && o.mn.y >= mn.y && mx.y >= o.mx.y && o.mn.z >= mn.z &&
               mx.z >= o.mx.z;
    }
};

class TomeCollection {
  public:
    enum ErrorCode { Success = 0, OutOfMemory = 1, InvalidParam = 2, CorruptTome = 4 };
};

struct ImpTome {
    unsigned char pad_00[0x14];
    AABB aabb; // 0x14
};

struct CollectionData {
    Allocator *allocator; // 0x38 in the collection
    const void *data;     // 0x40
    unsigned indexOffset, objectOffset;
    int tomeCount;
};

struct TomeCollectionContext {
    void *owner;    // 0x10
    void *id;       // 0x18
    void *buffer;   // 0x20
    void *reserved; // 0x28
};

// The adapter forwards allocation requests to the caller.
extern const void *const DAT_14309b3e8[];
class __declspec(novtable) UserAllocator : public Allocator {
  public:
    Allocator *m_user;
    UserAllocator(Allocator *user) {
        *reinterpret_cast<const void *const **>(this) = DAT_14309b3e8;
        m_user = user;
    }
    void *allocate(size_t size, const char *info);
    void deallocate(void *ptr);
};

// Only the constructor has this address. The other methods have separate bindings.
class CollectionBuilder_FUN_1428e5840 {
  public:
    CollectionBuilder_FUN_1428e5840(Allocator *allocator, void *context, void *scratch, const ImpTome **tomes,
                                    int numTomes, const AABB &bounds);
};
typedef CollectionBuilder_FUN_1428e5840 CollectionBuilder;
extern TomeCollection::ErrorCode FUN_1428e69c0(CollectionBuilder *self, CollectionData *out,
                                               const CollectionData *prev,
                                               void *buffer); // CollectionBuilder::build
extern void FUN_1428e63d0(CollectionBuilder *self);           // CollectionBuilder::~CollectionBuilder
extern void FUN_1428e7690(CollectionData *data, bool owns);
extern int FUN_1428a4c60(const ImpTome *tome);

class ImpTomeCollection : public Allocator {
  public:
    Allocator *m_allocator;          // 0x08
    TomeCollectionContext m_context; // 0x10
    bool m_ownsData;                 // 0x30
    CollectionData m_collection;     // 0x38

    void clear() {
        FUN_1428e7690(&m_collection, m_ownsData);
        m_ownsData = false;
    }
    TomeCollection::ErrorCode build(const ImpTome **tomes, int numTomes, const AABB &aabb,
                                    Allocator *allocator, const ImpTomeCollection *previous);
};

// src: Inferred from the collection data and the deserialization routine.
TomeCollection::ErrorCode ImpTomeCollection::build(const ImpTome **tomes, int numTomes, const AABB &aabb,
                                                   Allocator *allocator, const ImpTomeCollection *previous) {
    CollectionBuilder *builder = NULL;
    UserAllocator userAllocator(allocator);
    if (!allocator) {
        if (!m_allocator)
            return TomeCollection::InvalidParam;
        allocator = this;
    } else {
        allocator = &userAllocator;
    }
    try {
        clear();
        if (numTomes <= 0)
            return TomeCollection::Success;
        if (numTomes == 1) {
            if (!tomes[0])
                return TomeCollection::InvalidParam;
            int status = FUN_1428a4c60(tomes[0]);
            if (status == 2)
                return TomeCollection::CorruptTome;
            if (status != 0)
                return TomeCollection::InvalidParam;
            AABB tomeBounds = tomes[0]->aabb;
            if (!aabb.isOK() || tomeBounds.contains(aabb)) {
                m_collection.data = tomes[0];
                return TomeCollection::Success;
            }
        }
        const CollectionData *prevCollection = NULL;
        if (previous && previous->m_collection.data && previous->m_ownsData)
            prevCollection = &previous->m_collection;
        m_ownsData = true;
        void *ctx = this;
        if (m_context.buffer) {
            ctx = &m_context;
            if (previous) {
                void *priorID = previous->m_context.id;
                if (priorID == m_context.id)
                    return TomeCollection::InvalidParam;
            }
        }
        void *mem = allocator->allocate(0x270, NULL);
        builder = mem ? new (mem) CollectionBuilder(allocator, ctx, NULL, tomes, numTomes, aabb) : NULL;
        if (!builder)
            return TomeCollection::OutOfMemory;
        TomeCollection::ErrorCode err =
            FUN_1428e69c0(builder, &m_collection, prevCollection, m_context.buffer);
        FUN_1428e63d0(builder);
        allocator->deallocate(builder);
        return err;
    } catch (const OutOfMemoryException &) {
        if (builder) {
            FUN_1428e63d0(builder);
            allocator->deallocate(builder);
        }
        return TomeCollection::OutOfMemory;
    }
}

} // namespace Umbra
}   // namespace f4m_1428f6200

// @f4 0x1428f6b20
namespace f4m_1428f6b20 {
class Stream_1428f6b20 {
public:
    virtual void Unk00();
    virtual int Read(void* buffer, uint32_t size);  // slot 1
};
struct Reader_1428f6b20 {
    Stream_1428f6b20* stream;  // 00
    bool ok;                   // 08
};

// Reads one byte while the reader is ok, staying ok only when it was read.
void FUN_1428f6b20(Reader_1428f6b20* reader, uint8_t* out)
{
    if (reader->ok) {
        uint8_t value;
        reader->ok = reader->stream->Read(&value, 1) == 1;
        *out = value;
    }
}
}   // namespace f4m_1428f6b20

// @f4 0x1428f6bd0
namespace f4m_1428f6bd0 {
// src: PC_PDB_2019 0x1428f6bd0

extern const unsigned char DAT_1430a0c98[];
void* FUN_1428e39d0();

namespace Umbra
{
class OutputStream
{
public:
    OutputStream() {}
    virtual ~OutputStream();
};

class __declspec(novtable) MemOutputStream : public OutputStream
{
public:
    MemOutputStream(OutputStream* s);

    void* stream;
    unsigned __int64 field10;
    unsigned __int64 field18;
};
}

Umbra::MemOutputStream::MemOutputStream(OutputStream* s) : stream(s)
{
    if (!stream)
        stream = FUN_1428e39d0();
    *reinterpret_cast<const void**>(this) = DAT_1430a0c98; // the table is only set once the stream is known
    field10 = 0;
    field18 = 0;
}

}   // namespace f4m_1428f6bd0

// @f4 0x1428f6c30
namespace f4m_1428f6c30 {
// src: PDB 1.10.155 0x1428f6c30

namespace Umbra
{
	class Allocator
	{
	public:
		virtual ~Allocator() {}
		virtual void* allocate(unsigned __int64 auiSize) = 0;
		virtual void deallocate(void* apPointer) = 0;
	};

	class SystemAllocator : public Allocator
	{
	public:
		virtual void* allocate(unsigned __int64 auiSize);
		virtual void deallocate(void* apPointer);

		int iTlsIndex;
	};

	Allocator* getAllocator();

	class OutputStream
	{
	public:
		OutputStream(Allocator* apAllocator) : pAllocator(apAllocator ? apAllocator : getAllocator()) {}
		virtual ~OutputStream() {}

		Allocator* pAllocator;
	};

	class MemOutputStream : public OutputStream
	{
	public:
		MemOutputStream(Allocator* apAllocator);
		virtual ~MemOutputStream();

		void* pBuffer;
		unsigned __int64 uiSize;
	};

	MemOutputStream::~MemOutputStream()
	{
		if (pBuffer) {
			pAllocator->deallocate(pBuffer);
		}
	}
}
}   // namespace f4m_1428f6c30

// @f4 0x1428f6c80
namespace f4m_1428f6c80 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char DAT_1430a0c88[];
}

void FUN_1428f6c80(void* self)
{
    *(void**)self = DAT_1430a0c88;
}
}   // namespace f4m_1428f6c80

// @f4 0x1428f6c90
namespace f4m_1428f6c90 {
extern const unsigned char DAT_1430a0c88[];
extern const unsigned char DAT_1430a0c98[];

extern "C" void FUN_140003110(void*);

namespace Umbra
{
struct MemOutputStreamAllocator
{
    virtual void unused0() = 0;
    virtual void unused1() = 0;
    virtual void release(void* buffer) = 0;
};

struct MemOutputStream
{
    const unsigned char* vftable;
    MemOutputStreamAllocator* allocator;
    void* buffer;

    MemOutputStream* scalar_deleting_destructor(unsigned int flags);
};

// Umbra::MemOutputStream::`scalar_deleting_destructor'(uint)  // src: PDB 1.10.155
MemOutputStream* MemOutputStream::scalar_deleting_destructor(unsigned int flags)
{
    try {
        vftable = DAT_1430a0c98;
        if (buffer != nullptr) {
            allocator->release(buffer);
            __nop();
        }
        vftable = DAT_1430a0c88;
        if ((flags & 1) != 0)
            FUN_140003110(this);
        return this;
    } catch (...) {
        FUN_140003110(this);
        throw;
    }
}
}
}   // namespace f4m_1428f6c90

// @f4 0x1428f6d00
namespace f4m_1428f6d00 {
void FUN_140003110(void *object);

extern void *DAT_1430a0c88;

struct UnkObject {
    void *vftable;   // 00
};

// Releases the object when the delete flag is set.
UnkObject *FUN_1428f6d00(UnkObject *object, unsigned char flags)
{
    object->vftable = &DAT_1430a0c88;
    if (flags & 1)
        FUN_140003110(object);
    return object;
}
}   // namespace f4m_1428f6d00

// @f4 0x1428f6d90
namespace f4m_1428f6d90 {
// Appends one element to an Umbra array of characters, growing it (doubled, at least 16) when full;
// throws when out of memory.

namespace Umbra
{
class OutOfMemoryException
{
};

class Allocator
{
public:
    virtual ~Allocator();
    virtual void* allocate(size_t size, const char* info);
    virtual void deallocate(void* memory);
};

template <class T> class Array
{
public:
    bool pushBack(const T& element);

private:
    bool update(int newSize, bool keepContents, bool allowShrink, bool exact);

    template <class V> static const V& max2(const V& a, const V& b)
    {
        return a >= b ? a : b;
    }

    template <class V> static const V& min2(const V& a, const V& b)
    {
        return a <= b ? a : b;
    }

    Allocator* m_allocator;
    T* m_data;
    int m_capacity;
    int m_size;
};

template <class T> bool Array<T>::update(int newSize, bool keepContents, bool allowShrink, bool exact)
{
    if (newSize == 0 && allowShrink)
    {
        if (m_data)
            m_allocator->deallocate((char*)m_data - 16);
        m_data = 0;
        m_capacity = 0;
        m_size = 0;
        return true;
    }
    if (newSize > m_capacity || (allowShrink && newSize < m_capacity))
    {
        int capacity = exact ? newSize : max2(16, newSize * 2);
        void* memory = m_allocator->allocate(capacity * sizeof(T) + 16, 0);
        if (!memory)
            throw OutOfMemoryException();
        T* data = (T*)((char*)memory + 16);
        *(int*)memory = capacity;
        m_capacity = capacity;
        if (data)
        {
            if (m_data)
            {
                if (keepContents && m_size)
                {
                    int count = min2(m_size, newSize);
                    T* source = m_data;
                    for (int i = 0; i < count; i++)
                        data[i] = source[i];
                }
                if (m_data)
                    m_allocator->deallocate((char*)m_data - 16);
            }
            m_data = data;
        }
    }
    m_size = newSize;
    return true;
}

// src: PDB 1.10.155 0x1428f6d90
template <class T> bool Array<T>::pushBack(const T& element)
{
    int index = m_size;
    update(m_size + 1, true, false, false);
    m_data[index] = element;
    return true;
}

template bool Array<char>::pushBack(const char& element);
}
}   // namespace f4m_1428f6d90

// @f4 0x1428f6eb0
namespace f4m_1428f6eb0 {
class Source_1428f6eb0 {
public:
    virtual void Unk00();
    virtual int State();  // slot 1
};
struct Object_1428f6eb0 {
    Source_1428f6eb0* source;  // 00
    bool active;               // 08
};

// While active, stays active only when the source's state (slot 1) is value.
void FUN_1428f6eb0(Object_1428f6eb0* object, void* unused, int value)
{
    if (object->active) {
        object->active = object->source->State() == value;
    }
}
}   // namespace f4m_1428f6eb0

// @f4 0x1428f6ef0
namespace f4m_1428f6ef0 {
class Stream_1428f6ef0 {
public:
    virtual void Unk00();
    virtual int Write(const void* buffer, uint32_t size);  // slot 1
};
struct Writer_1428f6ef0 {
    Stream_1428f6ef0* stream;  // 00
    bool ok;                   // 08
};

// Writes the text while the writer is ok, staying ok only when all of it was written.
void FUN_1428f6ef0(Writer_1428f6ef0* writer, const char* text)
{
    uint32_t length = static_cast<uint32_t>(strlen(text));
    if (writer->ok) {
        writer->ok = writer->stream->Write(text, length) == static_cast<int>(length);
    }
}
}   // namespace f4m_1428f6ef0

// @f4 0x1428f6f30
namespace f4m_1428f6f30 {
extern "C" void* FUN_142936d44(void* dst, const void* src, size_t count);

struct Cls_1428f6f30 {
    uint8_t unk00[8];
    uint8_t* data;
    uint32_t size;
};

extern "C" uint32_t FUN_1428f6f30(Cls_1428f6f30* self, void* dst, uint32_t count)
{
    uint32_t avail = count;
    uint32_t* p = &count;
    if (count > self->size) {
        p = &self->size;
    }
    uint32_t n = *p;
    if (dst != nullptr) {
        FUN_142936d44(dst, self->data, n);
    }
    self->data += n;
    self->size -= n;
    return n;
}
}   // namespace f4m_1428f6f30

// @f4 0x1428f6f90
namespace f4m_1428f6f90 {
namespace Umbra {
// Growable array (reasoned name; size field at +0x14).
template <class T>
struct Array {
	T* data;
	int capacity;
	int pad0;
	int pad1;
	int size;
	bool pushBack(const T& value);
};
}

// Byte source with a virtual read (reasoned name).
struct UmbraInput {
	virtual void vfunc0();
	virtual int read(void* buffer, int count);
};

struct UmbraLineReader {
	UmbraInput* input;
	bool good;
};

// Reads one line (including the newline) into the array and terminates it
// with a zero byte; returns the number of bytes read, or -1 when none.
int ReadLine(UmbraLineReader* reader, Umbra::Array<char>* out)  // src: reasoned name
{
	int start = out->size;
	char item;
	char c;
	do {
		if (!reader->good)
			break;
		unsigned long long raw;
		bool got = reader->input->read(&raw, 1) == 1;
		c = (char)raw;
		item = c;
		reader->good = got;
		if (!got)
			break;
		out->pushBack(item);
	} while (c != '\n');
	int count = out->size - start;
	if (count == 0)
		return -1;
	item = 0;
	out->pushBack(item);
	return count;
}
}   // namespace f4m_1428f6f90
