// src/f4staging/f4blk_1417f0000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x1417f3020
namespace f4m_1417f3020 {
class Allocator_1417f3020;

struct Handle_1417f3020
{
    void* p0;
    void* p1;
};

struct Result_1417f3020
{
    int m_enum;
    Result_1417f3020() {}
    Result_1417f3020(int e) : m_enum(e) {}
};

template <typename T> struct MapOperations_1417f3020 {};

template <typename K, typename V, typename Ops>
class MapBase_1417f3020
{
public:
    struct Pair_1417f3020
    {
        K key;
        V value;
    };
    unsigned int insert(Allocator_1417f3020& alloc, K key, V val);

protected:
    Result_1417f3020 resizeTable(Allocator_1417f3020& alloc, int numElems);


public:
    Pair_1417f3020* m_elem;
    int m_numElems;
    int m_hashMod;
};

void* FUN_1417f3570(void* self, void* out, Allocator_1417f3020& alloc, int numElems);

static inline bool IsEmpty(const Handle_1417f3020& k) { return k.p0 == (void*)-1; }
static inline bool Equal(const Handle_1417f3020& a, const Handle_1417f3020& b) { return a.p0 == b.p0 && a.p1 == b.p1; }

// src: PC_PDB_2019 0x1417de4e0
template <>
unsigned int MapBase_1417f3020<Handle_1417f3020, int, MapOperations_1417f3020<Handle_1417f3020> >::insert(Allocator_1417f3020& alloc, Handle_1417f3020 key, int val)
{
    if (((m_numElems & 0x7fffffff) * 2) > m_hashMod)
    {
        char result[4];
        FUN_1417f3570(this, result, alloc, m_hashMod * 2 + 2);
    }
    uint32_t i = (((uint32_t)((uint64_t)key.p0 >> 4)) * 0x9e3779b1u) & m_hashMod;
    unsigned int isNew = 1;
    while (!IsEmpty(m_elem[i].key))
    {
        if (Equal(m_elem[i].key, key))
        {
            isNew = 0;
            break;
        }
        i = (i + 1) & m_hashMod;
    }
    m_numElems += isNew;
    m_elem[i].key = key;
    m_elem[i].value = val;
    return isNew;
}
}   // namespace f4m_1417f3020

// @f4 0x1417f31d0
namespace f4m_1417f31d0 {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

struct hkResult
{
    int m_value;
};

extern hkMemoryAllocator DAT_14382a4d0;

extern hkResult FUN_1414d7140(hkResult* result, hkMemoryAllocator& alloc, void* array, int minCapacity, int elementSize);

namespace
{
    class Indenter
    {
    public:
        void pop();

    private:
        char* m_data;
        int m_size;
        int m_capacityAndFlags;
        int m_indent;
    };

    // src: PC_PDB_2019 0x1417f31d0
    void Indenter::pop()
    {
        __int64 offset = (__int64)m_size - (__int64)m_indent;
        m_data[offset] = 0;
        int newSize = m_size - m_indent;
        int capacity = m_capacityAndFlags & 0x3fffffff;
        if (capacity < newSize)
        {
            int doubled = capacity + capacity;
            hkResult result;
            FUN_1414d7140(&result, DAT_14382a4d0, this, newSize < doubled ? doubled : newSize, 1);
            m_size = newSize;
        }
        else
        {
            m_size = newSize;
        }
    }
}
}   // namespace f4m_1417f31d0

// @f4 0x1417f3250
namespace f4m_1417f3250 {
class hkMemoryAllocator { public: virtual void Slot0(); };
extern hkMemoryAllocator DAT_14382a4d0;   // hkContainerHeapAllocator singleton

struct hkResult { hkResult(int e = 0) : m_enum(e) {} int m_enum; };

struct hkArrayUtil
{
    static hkResult _reserve(hkMemoryAllocator& alloc, void* arr, int n, int elemSize);
    static void _reserveMore(hkMemoryAllocator& alloc, void* arr, int elemSize);
    template <class T>
    static void constructWithCopy(T* p, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            p[i] = tcopy;
    }
};

template <class T>
struct hkArray
{
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    int getSize() const { return m_size; }
    int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }
    void reserve(int n)
    {
        if (getCapacity() < n)
        {
            int c = getCapacity() * 2;
            hkArrayUtil::_reserve(DAT_14382a4d0, this, n < c ? c : n, sizeof(T));
        }
    }
    void setSize(int n, const T& fill)
    {
        reserve(n);
        T* p = m_data + m_size;
        int count = n - m_size;
        for (int i = 0; i < count; ++i)
            p[i] = fill;
        m_size = n;
    }
    void reserveMore() { hkArrayUtil::_reserveMore(DAT_14382a4d0, this, sizeof(T)); }
    void pushBackUnchecked(const T& e) { hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, e); m_size++; }
    void pushBack(const T& e) { if (m_size == getCapacity()) reserveMore(); pushBackUnchecked(e); }
    void popBack() { m_size--; }
};

namespace {
struct Indenter
{
    hkArray<char> m_string;
    int m_level;
    char m_char;
    void push();
};

// src: PC_PDB_2019 0x1417f3250
void Indenter::push()
{
    int n = m_string.m_size + m_level;
    m_string.reserve(n);
    int count = n - m_string.m_size;
    char* p = m_string.m_data + m_string.m_size;
    for (int i = 0; i < count; ++i)
        p[i] = m_char;
    m_string.m_size = n;
    m_string.pushBack(0);
    m_string.popBack();
}
}
}   // namespace f4m_1417f3250

// @f4 0x1417f3300
namespace f4m_1417f3300 {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);

    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
        }
    }
};

struct hkContainerHeapAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*);
};

// hkContainerHeapAllocator::s_alloc
extern hkContainerHeapAllocator::Allocator DAT_14382a4d0;

inline hkMemoryAllocator& hkContainerHeapAllocator::get(const void*)
{
    return DAT_14382a4d0;
}


template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void _pushBack(hkMemoryAllocator& alloc, const T& t)
    {
        if (m_size == getCapacity())
        {
            hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
        }
        hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
        m_size++;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    // src: PC_PDB_2019 0x1417f3300
    void pushBack(const T& e)
    {
        this->_pushBack(Allocator::get(this), e);
    }
};

template void hkArray<char, hkContainerHeapAllocator>::pushBack(char const& e);
}   // namespace f4m_1417f3300

// @f4 0x1417f3350
namespace f4m_1417f3350 {
// addr: 0x1417f3350
// src: reasoned from the exported symbol name and instruction flow

class hkMemoryAllocator;
extern hkMemoryAllocator DAT_14382a4d0;

struct hkArrayUtilBase_1417f3350 {};
struct hkArrayUtil : hkArrayUtilBase_1417f3350 {
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int elemSize);
};

struct PtrArray_1417f3350 {
    uint64_t* items;
    int32_t size;
    uint32_t sizeAndFlags;
};

void FUN_1417f3350(PtrArray_1417f3350* array, const uint64_t* value)
{
    if (array->size == (int32_t)(array->sizeAndFlags & 0x3fffffff))
        hkArrayUtil::_reserveMore(DAT_14382a4d0, array, 8);

    uint64_t* slot = &array->items[array->size];
    if (slot != 0)
        *slot = *value;
    ++array->size;
}
}   // namespace f4m_1417f3350

// @f4 0x1417f33b0
namespace f4m_1417f33b0 {
struct hkResult
{
    hkResult(int e) throw() : m_enum(e) {}
    int m_enum;
};

struct hkDataObject_Handle
{
    void* p0;
    void* p1;
};

struct HandleMap_1417f33b0
{
    unsigned long long FUN_1417f2b00(hkDataObject_Handle key);
    void FUN_1417f3410(unsigned long long it);
    hkResult FUN_1417f33b0(hkDataObject_Handle key);

    void* m_elem;
    int m_numElems;
    int m_hashMod;
};

hkResult HandleMap_1417f33b0::FUN_1417f33b0(hkDataObject_Handle key)
{
    unsigned long long it = FUN_1417f2b00(key);
    if ((int)it <= m_hashMod)
    {
        FUN_1417f3410(it);
        return hkResult(0);
    }
    return hkResult(1);
}
}   // namespace f4m_1417f33b0

// @f4 0x1417f3540
namespace f4m_1417f3540 {
class hkMemoryAllocator;
struct hkResult { hkResult() {} int m_enum; };
struct hkDataObject_Handle { void* p0; void* p1; };
namespace { struct HandleOps {}; }
template <class K, class V, class Ops>
class hkMapBase {
public:
    enum { s_minimumCapacity = 8 };
    void FUN_1417f3540(hkMemoryAllocator& alloc, int numElements);   // reserve (unnamed instantiation)
protected:
    hkResult FUN_1417f3570(hkMemoryAllocator& alloc, int capacity);  // resizeTable
};
typedef hkMapBase<hkDataObject_Handle, int, HandleOps> HandleMap;

// unnamed: hkMapBase<hkDataObject_Handle, int, (anonymous namespace)::HandleOps>::reserve
template <>
void HandleMap::FUN_1417f3540(hkMemoryAllocator& alloc, int numElements) {
    int minCap = numElements * 2;
    int cap = s_minimumCapacity;
    while (cap < minCap)
        cap *= 2;
    FUN_1417f3570(alloc, cap);
}
}   // namespace f4m_1417f3540

// @f4 0x1417f3bb0
namespace f4m_1417f3bb0 {
struct hkDataClass_MemberInfo {
 void* field00; void* field08; void* field10; void* field18;
 hkDataClass_MemberInfo():field00(0),field08(0),field10(0),field18(0){}
};
// src: PC_PDB_2019 0x1417f3bb0
void FUN_1417f3bb0(hkArray<hkDataClass_MemberInfo,hkContainerTempAllocator>* self,int size){self->setSize(size);}
}   // namespace f4m_1417f3bb0

// @f4 0x1417f3c80
namespace f4m_1417f3c80 {
// The key a map stores: 16 bytes, always taken by value.
class MapKey
{
public:
    unsigned char Data[16];
};

// The shared object the map operations go through (the shared symbols do not name it).
class MapGlobal
{
public:
    unsigned char Data[8];
};

// What a failed insert reports.
class HkResult
{
public:
    int Value;          // 0x00
};

extern MapGlobal DAT_14382a4d0;

// The storage every map type shares; the insert does the actual work.
class MapBase
{
public:
    unsigned int FUN_1417f3cb0(MapGlobal& global, MapKey key, int value, HkResult& result);
};

// A map of one key type.
class Map : public MapBase
{
public:
    unsigned int FUN_1417f3c80(MapKey key, int value, HkResult& result);
};

// src: PC_PDB_2019 0x1417f3c80
unsigned int Map::FUN_1417f3c80(MapKey key, int value, HkResult& result)
{
    return FUN_1417f3cb0(DAT_14382a4d0, key, value, result);
}
}   // namespace f4m_1417f3c80

// @f4 0x1417f3cb0
namespace f4m_1417f3cb0 {
struct Table_1417f3cb0
{
    uint64_t unk00;
    int32_t count;
    int32_t capacity;
};

struct Key_1417f3cb0
{
    uint64_t unk00;
    uint64_t unk08;
};

struct GrowContext_1417f3cb0
{
    uint64_t unk00;
};

struct GrowResult_1417f3cb0
{
    uint32_t status;
};

extern GrowResult_1417f3cb0* FUN_1417f3570(Table_1417f3cb0* table, GrowContext_1417f3cb0* context, void* allocator, int32_t newCapacity);
extern int32_t FUN_1417f3020(Table_1417f3cb0* table, void* allocator, Key_1417f3cb0 key, int32_t arg);

int32_t FUN_1417f3cb0(Table_1417f3cb0* table, void* allocator, const Key_1417f3cb0* key, int32_t arg, uint32_t* out)
{
    if ((table->count & 0x7fffffff) * 2 > table->capacity)
    {
        GrowContext_1417f3cb0 context;
        GrowResult_1417f3cb0* result = FUN_1417f3570(table, &context, allocator, table->capacity * 2 + 2);
        uint32_t status = result->status;
        *out = status;
        if (status != 0)
            return 0;
    }
    else
    {
        *out = 0;
    }
    return FUN_1417f3020(table, allocator, *key, arg);
}
}   // namespace f4m_1417f3cb0

// @f4 0x1417f3d60
namespace f4m_1417f3d60 {
struct Node_1417f3d60
{
    uint32_t tag;                     
};

struct Container_1417f3d60;

struct Wrapper_1417f3d60
{
    Container_1417f3d60* container;   
};

struct Context_1417f3d60
{
    void* unk00;                      
};

struct ItemRef_1417f3d60
{
    Container_1417f3d60* container;   
    uint32_t index;                   
};

struct Container_1417f3d60
{
    virtual void unk00() = 0;
    virtual Node_1417f3d60* unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual int unk28() = 0;
    virtual void unk30() = 0;
    virtual void unk38() = 0;
    virtual void unk40() = 0;
    virtual void unk48() = 0;
    virtual void unk50() = 0;
    virtual void unk58() = 0;
    virtual void unk60() = 0;
    virtual void* unk68(uint32_t index) = 0;
};

int FUN_1417f0de0(Node_1417f3d60* node);
const char* FUN_1417f0ce0(Node_1417f3d60* node);
void FUN_14174d710(void* buffer, const char* format, ...);
void FUN_1417f1320(Context_1417f3d60* context, ItemRef_1417f3d60* item, void* buffer);

extern const char DAT_142dc9edc[];
extern const char DAT_142c50118[];

void FUN_1417f3d60(Context_1417f3d60* context, Wrapper_1417f3d60* wrapper, void* buffer)
{
    Node_1417f3d60* node = wrapper->container->unk08();
    int interval = FUN_1417f0de0(node);
    int countdown = 1;
    int count = wrapper->container->unk28();
    const char* name = FUN_1417f0ce0(node);
    if (node->tag - 2 <= 2)
        name = 0;

    for (int index = 0; index < count; ++index)
    {
        if (--countdown == 0)
        {
            FUN_14174d710(buffer, DAT_142dc9edc, context->unk00);
            countdown = interval;
        }
        if (name)
        {
            if (node->tag == 5 && !wrapper->container->unk68(index))
            {
                FUN_14174d710(buffer, "<null/>");
            }
            else
            {
                FUN_14174d710(buffer, "<%s>", name);
                ItemRef_1417f3d60 item = { wrapper->container, static_cast<uint32_t>(index) };
                FUN_1417f1320(context, &item, buffer);
                FUN_14174d710(buffer, "</%s>", name);
            }
        }
        else
        {
            ItemRef_1417f3d60 item = { wrapper->container, static_cast<uint32_t>(index) };
            FUN_1417f1320(context, &item, buffer);
            FUN_14174d710(buffer, DAT_142c50118);
        }
    }
}
}   // namespace f4m_1417f3d60
