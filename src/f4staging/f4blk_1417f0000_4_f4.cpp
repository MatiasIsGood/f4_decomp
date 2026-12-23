// src/f4staging/f4blk_1417f0000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include <intrin.h>
#include <new>

// @f4 0x1417f41e0
namespace f4m_1417f41e0 {
class hkDataWorld;

struct hkDataObject_Handle
{
    void* uiUnknown00; // meaning unknown
    void* uiUnknown08; // meaning unknown
};

class hkDataRefCounted
{
public:
    virtual ~hkDataRefCounted();
    // @f4-second-body 0x141504b20
    void removeReference() const
    {
        if (--uiUnknown0C == 0)
        {
            delete this;
        }
    }

    // @f4-second-body 0x141504b00
    void removeExternalReference() const
    {
        --uiUnknown08;
        removeReference();
    }

    mutable hkUint16 uiUnknown08; // meaning unknown
    mutable int uiUnknown0C; // meaning unknown
};

class hkDataClassImpl : public hkDataRefCounted
{
public:
    virtual hkDataWorld* UnknownVirtual08() const;
    virtual const char* getName() const;
};

class hkDataObjectImpl : public hkDataRefCounted
{
public:
    virtual hkDataObject_Handle getHandle() const;
    virtual const hkDataClassImpl* getClass() const;
};

class hkDataClass
{
public:
    hkDataClassImpl* m_impl;
};

class hkDataObject
{
public:
    ~hkDataObject()
    {
        if (m_impl)
        {
            m_impl->removeExternalReference();
        }
    }

    // @f4-second-body 0x1415046e0
    const hkDataObject_Handle getHandle() const
    {
        const hkDataObject_Handle empty = { 0, 0 };
        return m_impl ? m_impl->getHandle() : empty;
    }

    hkDataObjectImpl* m_impl;
};

class hkDataWorld : public hkBaseObject
{
public:
    virtual void UnknownVirtual10();
    virtual void UnknownVirtual18();
    virtual void UnknownVirtual20();
    virtual void UnknownVirtual28();
    virtual void UnknownVirtual30();
    virtual void UnknownVirtual38();
    virtual void UnknownVirtual40();
    virtual void UnknownVirtual48();
    virtual void UnknownVirtual50();
    virtual hkDataObject findObject(const hkDataObject_Handle& handle) const;
};

class hkContentPredicate
{
public:
    enum PredicateIdEnum {};

    static hkContentPredicate* findPredicate(hkEnum<PredicateIdEnum, hkUint16> id);

    hkEnum<PredicateIdEnum, hkUint16> uiUnknown00; // meaning unknown

    const char* uiUnknown08; // meaning unknown
};

class hkTagfileWriter
{
public:
    class AddDataObjectListener;
    struct Options
    {
        hkBool uiUnknown00; // meaning unknown
        hkBool uiUnknown01; // meaning unknown
        hkArray<hkEnum<hkContentPredicate::PredicateIdEnum, hkUint16>> uiUnknown08; // meaning unknown
    };
};

struct hkStringMapOperations {};

template <typename Operations, typename Allocator>
class hkCachedHashMap
{
    void* uiUnknown00; // meaning unknown
    int uiUnknown08; // meaning unknown
    int uiUnknown0C; // meaning unknown
    Operations uiUnknown10; // meaning unknown
};

namespace
{
    struct HandleOps;

    struct Indenter
    {
        void push();
        // @f4-second-body 0x1417f31d0
        void pop()
        {
            m_buf[m_buf.getSize() - uiUnknown10] = 0;
            m_buf.setSize(m_buf.getSize() - uiUnknown10);
        }

        hkArray<char> m_buf; // meaning unknown
        int uiUnknown10; // meaning unknown
        char uiUnknown14; // meaning unknown
    };

    struct SeenObjects
    {
        hkMap<hkDataObject_Handle, int, HandleOps> uiUnknown00; // meaning unknown
        hkArray<hkDataObject_Handle> uiUnknown10; // meaning unknown
        hkTagfileWriter::AddDataObjectListener* uiUnknown20; // meaning unknown
        hkArray<hkDataObject> uiUnknown28; // meaning unknown
        hkArray<hkDataClass> uiUnknown38; // meaning unknown
        hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator> uiUnknown48; // meaning unknown
    };

    class Context : public Indenter
    {
    public:
        void writeClass(const hkDataClass& klass, hkOstream& os);
        void writeObjectMembers(const hkDataObject& obj, hkOstream& os);
        void writeFile(const hkDataObject& topObj, hkStreamWriter* stream);

        SeenObjects uiUnknown18; // meaning unknown
        const hkTagfileWriter::Options* uiUnknown78; // meaning unknown
    };
}

// src: PC_PDB_2019 0x1417f41e0
void Context::writeFile(const hkDataObject& topObj, hkStreamWriter* stream)
{
    hkOstream os(stream);
    os.printf("<?xml version=\"1.0\" encoding=\"ascii\"?>");
    os.printf("\n<hktagfile version=\"%d\" sdkversion=\"%s\" maxpredicate=\"%d\" predicates=\"", 2, "hk_2014.1.0-r1", 21);
    for (const hkEnum<hkContentPredicate::PredicateIdEnum, hkUint16>* it = uiUnknown78->uiUnknown08.begin();
         it != uiUnknown78->uiUnknown08.end(); ++it)
    {
        os.printf("%d%s", int(*it), (it + 1 != uiUnknown78->uiUnknown08.end()) ? "," : "");
    }
    os.printf("\">\n");
    os.printf("<!-- ");
    for (const hkEnum<hkContentPredicate::PredicateIdEnum, hkUint16>* it = uiUnknown78->uiUnknown08.begin();
         it != uiUnknown78->uiUnknown08.end(); ++it)
    {
        os.printf("%s, ", hkContentPredicate::findPredicate(*it)->uiUnknown08);
    }
    os.printf("-->\n");

    push();
    for (int i = 0; i < uiUnknown18.uiUnknown38.getSize(); ++i)
    {
        writeClass(uiUnknown18.uiUnknown38[i], os);
    }

    hkDataWorld* world = topObj.m_impl->getClass()->UnknownVirtual08();
    for (int i = 1; i < uiUnknown18.uiUnknown10.getSize(); ++i)
    {
        hkDataObject obj = world->findObject(uiUnknown18.uiUnknown10[i]);
        const hkDataObject_Handle handle = obj.getHandle();
        struct ImplWrap { hkDataObjectImpl* p; } impl = { obj.m_impl };
        const int id = uiUnknown18.uiUnknown00.getWithDefault(handle, -1);
        const char* const className = impl.p->getClass()->getName();
        os.printf("\n%s<object id=\"#%04i\" type=\"%s\">", m_buf.begin(), id, className);
        writeObjectMembers(obj, os);
        os.printf("\n%s</object>", m_buf.begin());
    }
    pop();
    os.printf("\n</hktagfile>\n");
}
}   // namespace f4m_1417f41e0

// @f4 0x1417f4540
namespace f4m_1417f4540 {
class hkFloatParseUtil { public: static void calcFloatTextWithPoint(float,hkStringBuf&); };
struct XmlWriterOptions { bool verbose,writeFloatsAsHex; };
class Context { public: void writeFloat(hkOstream&,float); };
// src: PC_PDB_2019 0x1417f4540
void Context::writeFloat(hkOstream& os,float r) {
    hkStringBuf s;
    const XmlWriterOptions*const* options=reinterpret_cast<const XmlWriterOptions*const*>(reinterpret_cast<const char*>(this)+0x78);
    if ((*options)->writeFloatsAsHex) {
        unsigned bits;
        memcpy(&bits,&r,sizeof(bits));
        s.printf("x%08x",bits);
        if ((*options)->verbose) {
            hkStringBuf b;
            hkFloatParseUtil::calcFloatTextWithPoint(r,b);
            s.append(" <!-- ");
            s.append(b.cString());
            s.append(" -->");
        }
    } else hkFloatParseUtil::calcFloatTextWithPoint(r,s);
    os.write(s.cString(),s.getLength());
}
}   // namespace f4m_1417f4540

// @f4 0x1417f4790
namespace f4m_1417f4790 {
class hkTypeManager {
public:
    struct Type {
        int m_subType;      // +0x00
        int m_pad4;
        Type* m_parent;     // +0x08
        int m_extra;        // +0x10
    };
};

class hkDataArrayImpl {
public:
    virtual ~hkDataArrayImpl();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual int getSize() const; // +0x28

    hkUint16 m_externalCount; // +0x08
    hkUint16 m_padA;
    int m_count;              // +0x0c

    void addReference() { ++m_externalCount; ++m_count; }
    void removeReference() {
        --m_externalCount;
        if (--m_count == 0) {
            delete this;
        }
    }
};

class hkDataArray {
public:
    hkDataArrayImpl* m_impl;
    hkDataArray(hkDataArrayImpl* impl) : m_impl(impl) {
        if (m_impl) {
            m_impl->addReference();
        }
    }
    ~hkDataArray() {
        if (m_impl) {
            m_impl->removeReference();
        }
    }
    int getSize() const { return m_impl->getSize(); }
};

class hkDataObject_Value;

class hkDataObjectImpl {
public:
    virtual ~hkDataObjectImpl();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual int getIterator() const;                  // +0x28
    virtual int isValid(int it) const;                // +0x30
    virtual int getNext(int it) const;                // +0x38
    virtual const char* getName(int it) const;        // +0x40
    virtual void getValue(hkDataObject_Value& out, int it) const; // +0x48
    virtual hkDataArrayImpl* asArray(void* handle) const; // +0x50
    virtual void* asObject(void* handle) const;       // +0x58
};

class hkDataObject {
public:
    hkDataObjectImpl* m_impl;
};

class hkDataObject_Value {
public:
    hkDataObjectImpl* m_impl;
    void* m_handle;

    hkTypeManager::Type* getType() const;
    hkDataArray asArray() const { return hkDataArray(m_impl->asArray(m_handle)); }
    void* asObject() const { return m_impl->asObject(m_handle); }
};

extern "C" void FUN_1417f3250(void* writer);
extern "C" int FUN_1417f0e40(const hkDataObject_Value* val);
extern "C" const char* FUN_1417f0ce0(const hkTypeManager::Type* t);
extern "C" int FUN_141935b60(const hkTypeManager::Type* t);
extern "C" void FUN_1417f1780(void* writer, const hkDataObject_Value* val, hkOstream* os);

class XmlWriter {
public:
    hkArray<char> m_indent; // +0x00
    int m_indentStep;       // +0x10

    void writeObjectFields(const hkDataObject& obj, hkOstream& os);
};

void XmlWriter::writeObjectFields(const hkDataObject& obj, hkOstream& os) {
    FUN_1417f3250(this);

    int it = obj.m_impl->getIterator();
    while (obj.m_impl->isValid(it)) {
        hkDataObject_Value val;
        obj.m_impl->getValue(val, it);
        hkTypeManager::Type* type = val.getType();
        if (FUN_1417f0e40(&val)) {
            int subType = type->m_subType;
            bool isArrayOrTuple = (subType == 8) || (subType == 9 && (type->m_parent->m_subType != 3 || ((type->m_extra - 4) & 0xfffffff3) != 0));
            if (isArrayOrTuple) {
                const char* tagName = (subType == 9) ? "tuple" : "array";
                int size = (subType == 9) ? FUN_141935b60(type) : val.asArray().getSize();
                const char* fieldName = obj.m_impl->getName(it);
                os.printf("\n%s<%s name=\"%s\" size=\"%i\">", m_indent.begin(), tagName, fieldName, size);
                FUN_1417f1780(this, &val, &os);
                os.printf("</%s>", tagName);
            } else {
                const char* tagName = FUN_1417f0ce0(type);
                if (type->m_subType == 5 && val.asObject() == 0) {
                    const char* fieldName = obj.m_impl->getName(it);
                    os.printf("\n%s<null name=\"%s\"/>", m_indent.begin(), fieldName);
                } else {
                    const char* fieldName = obj.m_impl->getName(it);
                    os.printf("\n%s<%s name=\"%s\">", m_indent.begin(), tagName, fieldName);
                    FUN_1417f1780(this, &val, &os);
                    os.printf("</%s>", tagName);
                }
            }
        }
        it = obj.m_impl->getNext(it);
    }

    m_indent[m_indent.getSize() - m_indentStep] = 0;
    m_indent.setSize(m_indent.getSize() - m_indentStep);
}
}   // namespace f4m_1417f4790

// @f4 0x1417f4a30
namespace f4m_1417f4a30 {
class hkFloatParseUtil
{
public:
    static void calcFloatTextWithPoint(float value, hkStringBuf& text);
};

class hkTagfileWriter
{
public:
    class AddDataObjectListener;
    struct Options
    {
        hkBool m_useVerboseMode;
        hkBool m_writeFloatBits;
    };
};

struct hkDataObject_Handle;
class hkDataObject;
class hkDataClass;
struct hkStringMapOperations {};

template <typename Operations, typename Allocator>
class hkCachedHashMap
{
    struct Elem;
    Elem* m_elem;
    int m_numElems;
    int m_hashMod;
    Operations m_operations;
};

namespace
{
    struct HandleOps;
    struct Context
    {
        void writeReals(hkOstream& os, const float* ra, int nreal);

        // Member names inferred from indentation, object collection, and class lookup.
        hkArray<char> m_indent;
        int m_indentStep;
        char m_indentChar;
        hkMap<hkDataObject_Handle, int, HandleOps> m_objectIndex;
        hkArray<hkDataObject_Handle> m_handles;
        hkTagfileWriter::AddDataObjectListener* m_listener;
        hkArray<hkDataObject> m_objects;
        hkArray<hkDataClass> m_classes;
        hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator> m_classIndex;
        const hkTagfileWriter::Options* m_options;
    };
}

// src: PC_PDB_2019 0x1417f4a30
void Context::writeReals(hkOstream& os, const float* ra, int nreal)
{
    for (int i = 0; i < nreal; ++i)
    {
        if (i)
            os.printf(" ");

        float value = ra[i];
        hkStringBuf text;
        if (m_options->m_writeFloatBits)
        {
            text.printf("x%08x", reinterpret_cast<const hkUint32&>(value));
            if (m_options->m_useVerboseMode)
            {
                hkStringBuf comment;
                hkFloatParseUtil::calcFloatTextWithPoint(value, comment);
                text.append(" <!-- ");
                text.append(comment);
                text.append(" -->");
            }
        }
        else
        {
            hkFloatParseUtil::calcFloatTextWithPoint(value, text);
        }
        os.write(text.cString(), text.getLength());
    }
}
}   // namespace f4m_1417f4a30

// @f4 0x1417f4ea0
#pragma push_macro("HK_FORCE_INLINE")
namespace f4m_1417f4ea0 {
// Havok's forced inlining.  src: modding community (Havok headers)
#define HK_FORCE_INLINE __forceinline

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's allocator interface.  src: modding community (Buffout 4 PDB)
class hkMemoryAllocator {
public:
    // Slot order: src: reasoned (blockAlloc is slot 1)
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* block, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* buffer, int numBytes);

    // Takes a buffer for at least reqNumInOut elements and gives back how many fit.  src: modding community
    // (Havok headers)
    template <class T>
    HK_FORCE_INLINE T* _bufAlloc(int& reqNumInOut)
    {
        int n = reqNumInOut * (int)sizeof(T);
        T* p = static_cast<T*>(bufAlloc(n));
        reqNumInOut = n / (int)sizeof(T);
        return p;
    }
};
// hkContainerHeapAllocator::s_alloc  // src: reasoned (the allocator hkArray grows through)
extern hkMemoryAllocator DAT_14382a4d0;
// The allocator Havok containers use.  src: modding community (Buffout 4 PDB)
struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() { return DAT_14382a4d0; }
};
// The result of a Havok operation.  src: modding community (Buffout 4 PDB)
enum hkResultEnum { HK_SUCCESS = 0, HK_FAILURE = 1 };
struct hkResult {
    hkResult(hkResultEnum b) : m_enum(b) {}
    hkResultEnum m_enum;
};
// Havok's untyped array helpers.  src: modding community (Buffout 4 PDB)
struct hkArrayUtil {
    // src: PC_PDB_2019 (bound name)
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
    // src: PC_PDB_2019 (bound name)
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};
// Havok's stack-like allocator for short-lived blocks.  src: modding community (Buffout 4 PDB)
class hkLifoAllocator : public hkMemoryAllocator {
protected:
    // src: PC_PDB_2019 (bound name)
    void* allocateFromNewSlab(int nbytes);
    // src: PC_PDB_2019 (bound name)
    void slowBlockFree(void* p, int nbytes);
public:

    // Takes the next block of the current slab when it fits.  src: modding community (Havok headers)
    HK_FORCE_INLINE void* fastBlockAlloc(int numBytesIn)
    {
        const int numBytes = (numBytesIn + 15) & ~15;
        void* ret = m_cur;
        void* nextPtr = static_cast<char*>(ret) + numBytes;
        if (numBytes <= m_slabSize && nextPtr <= m_end) {
            m_cur = nextPtr;
            return ret;
        }
        return allocateFromNewSlab(numBytes);
    }
    // Gives back the top block of the current slab by moving the top back.  src: modding community (Havok headers)
    HK_FORCE_INLINE void fastBlockFree(void* p, int numBytesIn)
    {
        const int numBytes = (numBytesIn + 15) & ~15;
        if (numBytesIn <= m_slabSize && static_cast<char*>(p) + numBytes == m_cur && m_firstNonLifoEnd != p) {
            m_cur = p;
        } else {
            slowBlockFree(p, numBytes);
        }
    }

    void* m_impl;               // +08
    int m_slabSize;             // +10
    void* m_cur;                // +18
    void* m_end;                // +20
    void* m_firstNonLifoEnd;    // +28
};
// The thread-local slot of the thread's memory router.  src: reasoned
extern unsigned long DAT_145b02960;
// The allocators of one thread.  src: modding community (Buffout 4 PDB)
class hkMemoryRouter {
public:
    static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(TlsGetValue(DAT_145b02960)); }
    hkLifoAllocator& stack() { return m_stack; }
    hkMemoryAllocator& heap() { return *m_heap; }
    hkLifoAllocator m_stack;    // +00
    // The temp and solver allocators before the heap.  src: reasoned
    unsigned char pad30[0x28];
    hkMemoryAllocator* m_heap;  // +58
};
// Stack blocks for n elements, in 128-byte steps.  src: modding community (Havok headers)
template <class T>
HK_FORCE_INLINE T* hkAllocateStack(int n)
{
    return static_cast<T*>(hkMemoryRouter::getInstance().stack().fastBlockAlloc((n * (int)sizeof(T) + 127) & ~127));
}
template <class T>
HK_FORCE_INLINE void hkDeallocateStack(T* p, int n)
{
    hkMemoryRouter::getInstance().stack().fastBlockFree(p, (n * (int)sizeof(T) + 127) & ~127);
}

// The root of Havok's classes with virtual functions.  src: modding community (Buffout 4 PDB)
class hkBaseObject {
public:
    virtual ~hkBaseObject() {}
};

// The base of Havok's reference-counted objects.  src: modding community (Buffout 4 PDB)
class hkReferencedObject : public hkBaseObject {
public:
    // Slot order: src: reasoned (deleteThisReferencedObject is slot 3)
    virtual ~hkReferencedObject() {}
    virtual void* getClassType();
    virtual void* __first_virtual_table_function__();
    virtual void deleteThisReferencedObject() const;

    // A new object holds one reference and has no size of its own until the heap gives one.  src: reasoned
    HK_FORCE_INLINE hkReferencedObject() : m_memSizeAndRefCount(0xffff0001) {}

    // Adds one reference (the count is the low 16 bits; objects with no size are static and never counted).
    // src: reasoned
    HK_FORCE_INLINE void addReference() const
    {
        if (m_memSize != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue + 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_memSizeAndRefCount), newValue, oldValue) != oldValue);
        }
    }

    // Drops one reference (the count is the low 16 bits; objects with no size are static and never counted).
    // src: reasoned
    HK_FORCE_INLINE void removeReference() const
    {
        if (m_memSize != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_memSizeAndRefCount), newValue, oldValue) != oldValue);
            if ((newValue & 0xFFFF) == 0) {
                deleteThisReferencedObject();
            }
        }
    }

    union {
        long m_memSizeAndRefCount;
        struct {
            unsigned short m_referenceCount;
            unsigned short m_memSize;
        };
    };
};

// A counted reference to a Havok object.  src: modding community (Buffout 4 PDB)
template <class T>
class hkRefPtr {
public:
    hkRefPtr() : m_pntr(0) {}
    HK_FORCE_INLINE hkRefPtr(T* e)
    {
        if (e)
            e->addReference();
        m_pntr = e;
    }
    HK_FORCE_INLINE hkRefPtr(const hkRefPtr& rp)
    {
        if (rp.m_pntr)
            rp.m_pntr->addReference();
        m_pntr = rp.m_pntr;
    }
    HK_FORCE_INLINE hkRefPtr& operator=(T* e)
    {
        if (e)
            e->addReference();
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = e;
        return *this;
    }
    HK_FORCE_INLINE hkRefPtr& operator=(const hkRefPtr& rp)
    {
        if (rp.m_pntr)
            rp.m_pntr->addReference();
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = rp.m_pntr;
        return *this;
    }
    HK_FORCE_INLINE void setAndDontIncrementRefCount(T* e)
    {
        if (m_pntr && m_pntr != e)
            m_pntr->removeReference();
        m_pntr = e;
    }
    HK_FORCE_INLINE ~hkRefPtr()
    {
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = 0;
    }
    T* val() const { return m_pntr; }
    T* operator->() const { return m_pntr; }
    operator T*() const { return m_pntr; }
    T* m_pntr;
};


// The storage of Havok's dynamic array.  src: modding community (Buffout 4 PDB)
// Type tags that choose plain copies or constructor calls.  src: modding community (Havok headers)
struct hkTypeIsPod {};
struct hkTypeIsClass {};
template <class T> struct hkIsPodType { typedef hkTypeIsClass type; };
template <> struct hkIsPodType<char> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<unsigned char> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<short> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<unsigned short> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<int> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<unsigned int> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<float> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<double> { typedef hkTypeIsPod type; };
template <class T> struct hkIsPodType<T*> { typedef hkTypeIsPod type; };

// A typed integer id with a reserved invalid value.  src: modding community (Havok headers)
template <typename TYPE, TYPE INVALID_VALUE, typename DISCRIMINANT>
struct hkHandle {
    HK_FORCE_INLINE bool isValid() const { return m_value != INVALID_VALUE; }
    TYPE m_value;
};
template <typename TYPE, TYPE INVALID_VALUE, typename DISCRIMINANT>
struct hkIsPodType<hkHandle<TYPE, INVALID_VALUE, DISCRIMINANT> > { typedef hkTypeIsPod type; };

struct hknpConstraintIdDiscriminant;
struct hknpBodyIdDiscriminant;
// src: modding community (Havok headers)
typedef hkHandle<unsigned int, 0x7fffffff, hknpConstraintIdDiscriminant> hknpConstraintId;
// src: modding community (Havok headers)
struct hknpBodyId : public hkHandle<unsigned int, 0x7fffffff, hknpBodyIdDiscriminant> {
};

// Havok's dynamic array.  src: modding community (Buffout 4 PDB)
// The storage of Havok's dynamic array.  src: modding community (Havok headers)
template <class T>
class hkArrayBase {
public:
    HK_FORCE_INLINE hkArrayBase() : m_data(0), m_size(0), m_capacityAndFlags(0x80000000) {}
    HK_FORCE_INLINE hkArrayBase(T* buffer, int size, int capacityAndFlags) : m_data(buffer), m_size(size), m_capacityAndFlags(capacityAndFlags) {}
    // Adds n copies of the given elements, growing through the allocator.  src: PC_PDB_2019 (bound name)
    void _append(hkMemoryAllocator& alloc, const T* a, int numElems);
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <class T, class Allocator = hkContainerHeapAllocator>
class hkArray : public hkArrayBase<T> {
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };
    HK_FORCE_INLINE hkArray() {}
    // An array over a buffer it does not own.  src: modding community (Havok headers)
    HK_FORCE_INLINE hkArray(T* buffer, int size, int capacity)
        : hkArrayBase<T>(buffer, size, capacity | DONT_DEALLOCATE_FLAG) {}
    // An array of n elements.  src: modding community (Havok headers)
    HK_FORCE_INLINE explicit hkArray(int n)
    {
        int cap = n;
        this->m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
        this->m_data = n ? Allocator::get().template _bufAlloc<T>(cap) : 0;
        this->m_size = n;
        this->m_capacityAndFlags = cap ? cap : DONT_DEALLOCATE_FLAG;
        construct(this->m_data, n, typename hkIsPodType<T>::type());
    }
    // An array of n copies of fill.  src: modding community (Havok headers)
    HK_FORCE_INLINE hkArray(int n, const T& fill)
    {
        int cap = n;
        this->m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
        this->m_data = n ? Allocator::get().template _bufAlloc<T>(cap) : 0;
        this->m_size = n;
        this->m_capacityAndFlags = cap ? cap : DONT_DEALLOCATE_FLAG;
        constructWithCopy(this->m_data, n, fill, typename hkIsPodType<T>::type());
    }
    // Default-constructs n elements.  src: modding community (Havok headers)
    static HK_FORCE_INLINE void construct(T* p, int n, hkTypeIsPod) {}
    static HK_FORCE_INLINE void construct(T* p, int n, hkTypeIsClass)
    {
        for (int i = 0; i < n; ++i)
            new (p + i) T;
    }
    // Grows the storage when needed, at least doubling it.  src: modding community (Havok headers)
    HK_FORCE_INLINE void setSize(int n)
    {
        const int cap = getCapacity();
        if (cap < n) {
            const int cap2 = 2 * cap;
            const int newSize = n < cap2 ? cap2 : n;
            hkArrayUtil::_reserve(Allocator::get(), this, newSize, sizeof(T));
        }
        this->m_size = n;
    }
    // Grows to n elements, filling the new ones with fill.  src: modding community (Havok headers)
    HK_FORCE_INLINE void setSize(int n, const T& fill)
    {
        const int oldSize = this->m_size;
        const int cap = getCapacity();
        if (cap < n) {
            const int cap2 = 2 * cap;
            const int newSize = n < cap2 ? cap2 : n;
            hkArrayUtil::_reserve(Allocator::get(), this, newSize, sizeof(T));
        }
        this->m_size = n;
        for (int i = oldSize; i < n; i++)
            this->m_data[i] = fill;
    }
    // Adds n elements at the end.  src: modding community (Havok headers)
    HK_FORCE_INLINE void append(const T* a, int numElems) { this->_append(Allocator::get(), a, numElems); }
    // A copy of another array.  src: modding community (Havok headers)
    HK_FORCE_INLINE hkArray(const hkArray& a) { this->_append(Allocator::get(), a.m_data, a.m_size); }
    // Makes room for n elements, at least doubling the storage.  src: modding community (Havok headers)
    HK_FORCE_INLINE void reserve(int n)
    {
        const int cap = getCapacity();
        if (cap < n) {
            const int cap2 = 2 * cap;
            const int newSize = n < cap2 ? cap2 : n;
            hkArrayUtil::_reserve(Allocator::get(), this, newSize, sizeof(T));
        }
    }
    // Adds one element at the end and returns it, without constructing it.  src: modding community (Havok headers)
    HK_FORCE_INLINE T& expandOne()
    {
        if (this->m_size == getCapacity())
            hkArrayUtil::_reserveMore(Allocator::get(), this, sizeof(T));
        return this->m_data[this->m_size++];
    }
    // Adds an element at the end.  src: modding community (Havok headers)
    HK_FORCE_INLINE void pushBack(const T& t)
    {
        if (this->m_size == getCapacity())
            hkArrayUtil::_reserveMore(Allocator::get(), this, sizeof(T));
        this->m_data[this->m_size] = t;
        this->m_size++;
    }
    HK_FORCE_INLINE ~hkArray() { clearAndDeallocate(); }
    HK_FORCE_INLINE int getCapacity() const { return this->m_capacityAndFlags & CAPACITY_MASK; }
    // Destroys the elements, last first.  src: modding community (Havok headers)
    HK_FORCE_INLINE void clear()
    {
        destruct(this->m_data, this->m_size);
        this->m_size = 0;
    }
    // Destroys n elements, last first.  src: modding community (Havok headers)
    static HK_FORCE_INLINE void destruct(T* p, int n)
    {
        for (int i = n - 1; i >= 0; --i)
            p[i].~T();
    }
    HK_FORCE_INLINE void clearAndDeallocate()
    {
        clear();
        if ((this->m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(this->m_data, getCapacity() * (int)sizeof(T));
        this->m_data = 0;
        this->m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }
    HK_FORCE_INLINE int getSize() const { return this->m_size; }
    HK_FORCE_INLINE T* begin() { return this->m_data; }
    HK_FORCE_INLINE const T& operator[](int i) const { return this->m_data[i]; }
    HK_FORCE_INLINE T& operator[](int i) { return this->m_data[i]; }
    // Adds an element without growing.  src: modding community (Havok headers)
    HK_FORCE_INLINE void pushBackUnchecked(const T& t)
    {
        constructWithCopy(this->m_data + this->m_size, 1, t, typename hkIsPodType<T>::type());
        this->m_size++;
    }
    // Copies t into n places.  src: modding community (Havok headers)
    static HK_FORCE_INLINE void constructWithCopy(T* p, int n, const T& t, hkTypeIsPod)
    {
        for (int i = 0; i < n; ++i)
            p[i] = t;
    }
    static HK_FORCE_INLINE void constructWithCopy(T* p, int n, const T& t, hkTypeIsClass)
    {
        for (int i = 0; i < n; ++i)
            new (p + i) T(t);
    }

};


// Havok's string pointer (the low bit marks an owned copy).  src: modding community (Buffout 4 PDB)
class hkStringPtr {
public:
    // src: PC_PDB_2019 (bound name)
    ~hkStringPtr();
    // src: PC_PDB_2019 (bound name)
    hkStringPtr();
    // src: PC_PDB_2019 (bound name)
    hkStringPtr& operator=(const char* s);
    const char* m_stringAndFlag;
};

// Havok's four-float vector.  src: modding community (Buffout 4 PDB)
class hkVector4f {
public:
    __m128 m_quad;
};

// A counted reference to any Havok object.  src: modding community (Buffout 4 PDB)
class hkRefVariant : public hkRefPtr<hkReferencedObject> {
};

// An enum kept in a smaller integer.  src: modding community (Havok headers)
template <typename ENUM, typename STORAGE>
class hkEnum {
public:
    HK_FORCE_INLINE hkEnum() {}
    HK_FORCE_INLINE hkEnum(ENUM e) : m_storage(static_cast<STORAGE>(e)) {}
    STORAGE m_storage;
};

// Havok's one-byte bool.  src: modding community (Buffout 4 PDB)
class hkBool {
public:
    HK_FORCE_INLINE hkBool() {}
    HK_FORCE_INLINE hkBool(bool b) { m_bool = static_cast<char>(b); }
    HK_FORCE_INLINE hkBool& operator=(bool e) { m_bool = static_cast<char>(e); return *this; }
    HK_FORCE_INLINE operator bool() const { return m_bool != 0; }
    char m_bool;
};
// A hash map from pointer-sized keys.  src: modding community (Buffout 4 PDB); fields src: modding community (Havok
// headers)
template <class K, class V, class Allocator>
class hkPointerMap {
public:
    HK_FORCE_INLINE hkPointerMap() : m_elem(0), m_numElems(0), m_hashMod(-1) {}
    void* m_elem;      // +00
    int m_numElems;    // +08
    int m_hashMod;     // +0C
};
// How a string map hashes and compares its keys.  src: PC_PDB_2019 (type name)
struct hkStringMapOperations {
};
// A hash map that keeps each key's hash.  src: PC_PDB_2019 (type name); fields not needed here
template <class OPS, class Allocator>
class hkCachedHashMap {
public:
    // src: PC_PDB_2019 (bound name)
    hkCachedHashMap(OPS ops = OPS());
    unsigned char pad00[0x18];
};
// A map from strings to values.  src: PC_PDB_2019 (type name)
template <class V, class Allocator>
class hkStringMap {
public:
    HK_FORCE_INLINE hkStringMap() {}
    hkCachedHashMap<hkStringMapOperations, Allocator> m_map;
};
// A lock for code that only one thread may run at a time.  src: modding community (Buffout 4 PDB); fields not needed
// here
class hkCriticalSection {
public:
    // src: PC_PDB_2019 (bound name)
    hkCriticalSection(int spinCount = 0);
    unsigned char pad00[0x28];
};
// One object of the class, made when Havok starts.  src: modding community (Havok headers)
template <class T>
class hkSingleton {
};
// Finds the patches that turn old saved classes into new ones.  src: PC_PDB_2019 0x1417f4ea0 (class, fields)
class hkVersionPatchManager : public hkReferencedObject, public hkSingleton<hkVersionPatchManager> {
public:
    // A patch for one class version.  src: PC_PDB_2019 (type name); fields not needed here
    struct PatchInfo;
    // Gives each class name and version pair a number.  src: PC_PDB_2019 (type name); fields src: reasoned
    struct UidFromClassVersion {
        // Objects of this class come from the thread's heap.  src: modding community (Havok headers)
        HK_FORCE_INLINE void* operator new(size_t numBytes) { return hkMemoryRouter::getInstance().heap().blockAlloc((int)numBytes); }
        HK_FORCE_INLINE UidFromClassVersion() {}
        hkStringMap<int, hkContainerHeapAllocator> m_indexFromName;          // +00
        hkArray<const char*, hkContainerHeapAllocator> m_names;              // +18
        hkStringMap<const char*, hkContainerHeapAllocator> m_cachedNames;    // +28
    };
    // src: PC_PDB_2019 (bound name)
    hkVersionPatchManager();

    UidFromClassVersion* m_uidFromClassVersion;                                    // +10
    hkArray<const PatchInfo*, hkContainerHeapAllocator> m_patchInfos;              // +18
    hkPointerMap<unsigned __int64, int, hkContainerHeapAllocator> m_patchIndexFromUid;    // +28
    hkCriticalSection m_section;                                                   // +38
};

// Starts with no patches and an empty class number table.  src: PC_PDB_2019 0x1417f4ea0
hkVersionPatchManager::hkVersionPatchManager() : m_section(0)
{
    m_uidFromClassVersion = new UidFromClassVersion();
}
}   // namespace f4m_1417f4ea0
#pragma pop_macro("HK_FORCE_INLINE")
