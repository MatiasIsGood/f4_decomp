// src/f4staging/f4blk_141740000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x1417486a0
namespace f4m_1417486a0 {
// src: PC_PDB_2019 0x1417486a0

class hkMemoryAllocator {
public:
    virtual void f00();
    virtual void f08();
    virtual void f10();
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern "C" char DAT_14382a4d0[];

struct hkContainerHeapAllocator {
    static __forceinline hkMemoryAllocator& get() {
        return *reinterpret_cast<hkMemoryAllocator*>(DAT_14382a4d0);
    }
};

struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};

class hkArrayUtil {
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};

class hkBaseObject {
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject {
public:
    virtual void vfn08();
    virtual void vfn10();
    virtual void deleteThis() const;
    virtual void vfn20();
    virtual void vfn28();

    union {
        long m_refCountAndSize;
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
    };

    __forceinline void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long oldVal;
            long nextVal;
            do {
                oldVal = m_refCountAndSize;
                nextVal = oldVal ^ (((oldVal - 1) ^ oldVal) & 0xFFFF);
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_refCountAndSize), nextVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(nextVal) == 0) {
                deleteThis();
            }
        }
    }
};

template <class T>
struct hkPodArray {
    T* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;

    __forceinline void setSize(int32_t n) {
        int32_t cap = m_capacityAndFlags & 0x3fffffff;
        if (cap < n) {
            int32_t cap2 = cap * 2;
            hkArrayUtil::_reserve(hkContainerHeapAllocator::get(), this, n < cap2 ? cap2 : n, static_cast<int>(sizeof(T)));
        }
        m_size = n;
    }

    __forceinline ~hkPodArray() {
        int32_t cap = m_capacityAndFlags;
        if ((cap & static_cast<int32_t>(0x80000000u)) == 0) {
            hkContainerHeapAllocator::get().bufFree(m_data, (cap & 0x3fffffff) * static_cast<int32_t>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = static_cast<int32_t>(0x80000000u);
    }
};

class hkLoader : public hkReferencedObject {
public:
    virtual ~hkLoader();
    hkPodArray<hkReferencedObject*> m_loadedData; // +0x10
};

hkLoader::~hkLoader() {
    for (int32_t i = 0; i < m_loadedData.m_size; ++i) {
        hkReferencedObject* obj = m_loadedData.m_data[i];
        if (obj->m_referenceCount == 1) {
            obj->vfn28();
        }
    }
    for (int32_t i = 0; i < m_loadedData.m_size; ++i) {
        m_loadedData.m_data[i]->removeReference();
    }
    m_loadedData.setSize(0);
}
}   // namespace f4m_1417486a0

// @f4 0x1417489c0
namespace f4m_1417489c0 {
class hkStreamReader;
class hkTypeInfoRegistry;
class hkClass {
public:
    const char* getName() const;
};
class hkResource {
public:
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void v4() = 0;
    virtual void v5() = 0;
    virtual void v6() = 0;
    virtual void* getContentsWithRegistry(const char* className, const hkTypeInfoRegistry* reg) const = 0;
};

namespace hkSerializeUtil {
    struct ErrorDetails {
        int id;
        hkStringPtr defaultMessage;
        ErrorDetails() : id(0) {}
    };
    struct LoadOptions {
        int m_0;
        void* m_8;
        const hkTypeInfoRegistry* m_typeInfoRegistry;
        LoadOptions() : m_0(0), m_8(0), m_typeInfoRegistry(0) {}
    };
    hkResource* load(hkStreamReader* stream, ErrorDetails* details, LoadOptions options);
}

struct Obj_1417489c0 {
    char pad[0x10];
    hkArray<hkResource*> m_resources;

    void* FUN_1417489c0(hkStreamReader* stream, const hkClass* expectedClass, const hkTypeInfoRegistry* reg);
};

void* Obj_1417489c0::FUN_1417489c0(hkStreamReader* stream, const hkClass* expectedClass, const hkTypeInfoRegistry* reg) {
    hkSerializeUtil::ErrorDetails err;
    hkSerializeUtil::LoadOptions opts;
    opts.m_typeInfoRegistry = reg;
    hkResource* res = hkSerializeUtil::load(stream, &err, opts);
    if (!res) {
        return 0;
    }
    void* obj = res->getContentsWithRegistry(expectedClass->getName(), reg);
    if (obj) {
        m_resources.pushBack(res);
    }
    return obj;
}
}   // namespace f4m_1417489c0

// @f4 0x141748d10
namespace f4m_141748d10 {
struct hkVariant;

extern "C" void FUN_1414b0100(void* string);
extern "C" void FUN_1414b01e0(void* string, const char* value);
extern "C" void FUN_1418e1ea0(void* variant, const hkVariant* value);
extern "C" const hkClass* FUN_1418e1fd0(const void* variant);
extern "C" const char* FUN_1414ff3b0(const hkClass* klass);

struct StringPtrStorage
{
    const char* m_stringAndFlag;

    StringPtrStorage()
    {
        FUN_1414b0100(this);
    }

    StringPtrStorage& operator=(const char* value)
    {
        FUN_1414b01e0(this, value);
        return *this;
    }
};

struct RefVariantStorage
{
    void* m_object;

    RefVariantStorage() : m_object(0) {}
    RefVariantStorage(const hkVariant& value)
    {
        FUN_1418e1ea0(this, &value);
    }
    RefVariantStorage& operator=(const RefVariantStorage& other)
    {
        if (this != &other)
        {
            hkReferencedObject* object = static_cast<hkReferencedObject*>(other.m_object);
            if (object)
                object->addReference();
            hkReferencedObject* oldObject = static_cast<hkReferencedObject*>(m_object);
            if (oldObject)
                oldObject->removeReference();
            m_object = object;
        }
        return *this;
    }
    ~RefVariantStorage()
    {
        hkReferencedObject* object = static_cast<hkReferencedObject*>(m_object);
        if (object)
            object->removeReference();
    }
    const hkClass* getClass() const
    {
        return FUN_1418e1fd0(this);
    }
};

// src: PC_PDB_2019 0x141748d10
namespace hkRootLevelContainer
{
    class NamedVariant
    {
    public:
        StringPtrStorage m_name;
        StringPtrStorage m_className;
        RefVariantStorage m_variant;

        NamedVariant(const char* name, const hkVariant& value);
    };
}

// src: PC_PDB_2019 0x141748d10
hkRootLevelContainer::NamedVariant::NamedVariant(const char* name, const hkVariant& value)
{
    m_name = name;
    m_variant = value;
    m_className = m_variant.getClass() ? FUN_1414ff3b0(m_variant.getClass()) : 0;
}
}   // namespace f4m_141748d10

// @f4 0x141748e80
namespace f4m_141748e80 {
// src: PC_PDB_2019 0x141748e80 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

class hkFinishLoadedObjectFlag { public: int unk00; };

class hkStringPtr
{
public:
    hkStringPtr(hkFinishLoadedObjectFlag);
    ~hkStringPtr();

    uint8_t data[0x8];
};

namespace hkRootLevelContainer {
class NamedVariant
{
public:
    NamedVariant(hkFinishLoadedObjectFlag);

    hkStringPtr m_name;   // 00
    hkStringPtr m_className;   // 08
    uint8_t m_variant[0x8];   // 10 hkRefVariant
};
}


hkRootLevelContainer::NamedVariant::NamedVariant(hkFinishLoadedObjectFlag f)
    : m_name(f), m_className(f)
{
}
}   // namespace f4m_141748e80
