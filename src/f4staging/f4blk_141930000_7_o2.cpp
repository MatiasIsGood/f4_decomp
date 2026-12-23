// src/f4staging/f4blk_141930000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstdint>

// @f4 0x141937110
namespace f4m_141937110 {
// src: PC_PDB_2019 0x141937110

extern "C" const char* FUN_141935b80(void* type);
extern "C" int FUN_141935b60(void* type);

struct Type {
    int m_subType;
    unsigned char pad04[4];
    Type* m_parent;
    unsigned char extra[8];
};

int FUN_141937110(Type* type, const char** classNameOut)
{
    *classNameOut = 0;
    switch (type->m_subType) {
    case 1:
    case 8:
        return 0;
    case 2:
        return 1;
    case 4:
        return 2;
    case 3:
        return 3;
    case 5:
        return 10;
    case 6:
        *classNameOut = FUN_141935b80(type);
        return 9;
    case 7:
        if (type->m_parent->m_subType != 6) {
            break;
        }
        *classNameOut = FUN_141935b80(type->m_parent);
        return 8;
    case 9:
        if (type->m_parent->m_subType != 3) {
            break;
        }
        switch (FUN_141935b60(type)) {
        case 4: return 4;
        case 8: return 5;
        case 12: return 6;
        case 16: return 7;
        }
        break;
    }
    return 0;
}
}   // namespace f4m_141937110

// @f4 0x141937230
namespace f4m_141937230 {
struct Node_141937230
{
    uint32_t kind;        
    uint32_t unk04;
    void* child;          
    uint32_t subKind;     
};

int FUN_141937110(void* node, void** out);
int FUN_141935b60(Node_141937230* node);

int FUN_141937230(Node_141937230* node, void** out, uint32_t* outKind)
{
    *out = 0;
    *outKind = 0;

    switch (node->kind)
    {
    case 9:
    {
        Node_141937230* child = (Node_141937230*)node->child;
        if (child->kind == 3)
        {
            uint32_t mask = node->subKind - 4;
            if ((mask & 0xfffffff3) == 0)
                return FUN_141937110(node, out);
        }
        break;
    }
    case 8:
    {
        int inner = FUN_141937110(node->child, out);
        return inner | 0x10;
    }
    default:
        return FUN_141937110(node, out);
    }

    int result = FUN_141935b60(node);
    *outKind = result;
    int inner = FUN_141937110(node->child, out);
    return inner | 0x20;
}
}   // namespace f4m_141937230

// @f4 0x141937430
namespace f4m_141937430 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x60];
    unsigned char m68; // +0x68
    uint8_t pad69[0x17];
    unsigned char m80; // +0x80
    uint8_t pad81[0xf];
    unsigned char m90; // +0x90
};

extern unsigned char DAT_142c4a7c0[];
extern unsigned char DAT_142dd7f98[];
void FUN_1417c8910(void*);
void FUN_141937b90(void*);
void FUN_1419e8dd0(void*);
void FUN_1419ea400(void*);

void* FUN_141937430(Object* apArg1)
{
    apArg1->m0 = DAT_142dd7f98;
    FUN_1419e8dd0(&apArg1->m90);
    FUN_1419ea400(&apArg1->m80);
    FUN_141937b90(&apArg1->m68);
    FUN_1417c8910(&apArg1->m68);
    apArg1->m0 = DAT_142c4a7c0;
    return DAT_142c4a7c0;
}
}   // namespace f4m_141937430

// @f4 0x141937490
namespace f4m_141937490 {
struct Key_141937490
{
    int index;                 
    uint64_t unk08;            
    uint64_t unk10;            
};

struct Container_141937490
{
    uint64_t unk00;            
    uint64_t unk08;            
    uint64_t unk10;            
    void* items[1];            
};

void* FUN_1419374d0(void* self, Key_141937490* key);

void* FUN_141937490(Container_141937490* self, int index)
{
    Key_141937490 key;
    key.index = index;
    key.unk08 = 0;
    key.unk10 = 0;

    void* result = FUN_1419374d0(self, &key);
    self->items[index] = result;
    return result;
}
}   // namespace f4m_141937490

// @f4 0x1419376b0
namespace f4m_1419376b0 {
struct EntryArray_14193c860;

struct PtrArray_1419376b0 {
    void** data;        
    uint32_t size;      
    uint32_t capacityBits; 
};

extern char DAT_14382a4d0;
void FUN_1414d7200(void*,EntryArray_14193c860*,uint32_t);

void FUN_1419376b0(int* flag, void* unused, uint8_t enabled, void* unused2, PtrArray_1419376b0* array)
{
    if (!enabled)
        return;

    if (*flag != 0)
        return;

    if (array->size == (array->capacityBits & 0x3fffffff))
        FUN_1414d7200(&DAT_14382a4d0, (EntryArray_14193c860*)array, 8);

    array->data[(int64_t)(int32_t)array->size] = flag;
    array->size++;
}
}   // namespace f4m_1419376b0

// @f4 0x141937820
namespace f4m_141937820 {
void FUN_1419ea2b0(void*);

void* FUN_141937820(void* apArg1)
{
    FUN_1419ea2b0(apArg1);
    return apArg1;
}
}   // namespace f4m_141937820

// @f4 0x141937840
namespace f4m_141937840 {
// src: PC_PDB_2019 0x141937840

struct hkStringMapOperations
{
};

struct hkContainerHeapAllocator
{
};

class hkTypeManager
{
public:
    struct Type
    {
    };
};

template<class Ops, class Alloc>
class hkCachedHashMap
{
public:
    hkCachedHashMap(Ops ops);
};

template<class T, class Alloc>
class hkStringMap : public hkCachedHashMap<hkStringMapOperations, Alloc>
{
public:
    hkStringMap();
};

template<class T, class Alloc>
hkStringMap<T, Alloc>::hkStringMap()
    : hkCachedHashMap<hkStringMapOperations, Alloc>(hkStringMapOperations())
{
}

template class hkStringMap<hkTypeManager::Type *, hkContainerHeapAllocator>;
}   // namespace f4m_141937840

// @f4 0x141937860
namespace f4m_141937860 {
struct hkContainerHeapAllocator;
struct hkStringMapOperations {
};

template <typename Operations, typename Allocator>
class hkCachedHashMap {
public:
    hkCachedHashMap(Operations ops = Operations());
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

class hkTypeManager {
public:
    class Type;
};

template <typename V, typename Allocator>
class hkStringMap {
public:
    hkStringMap();
    hkCachedHashMap<hkStringMapOperations, Allocator> m_map;
};

// src: PC_PDB_2019 0x141937860
template <>
hkStringMap<hkTypeManager::Type*, hkContainerHeapAllocator>::hkStringMap() {
}
}   // namespace f4m_141937860

// @f4 0x141937880
namespace f4m_141937880 {
// src: PC_PDB_2019 0x140060630 (twin 0x141937880)

struct hkMemoryAllocator_141937880 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141937880 {
    uint64_t f;
};

template <typename T>
struct hkArray_141937880 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141937880*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141937880<Elem_141937880>;
}   // namespace f4m_141937880

// @f4 0x1419378f0
namespace f4m_1419378f0 {
// src: PC_PDB_2019 0x140060630 (twin 0x1419378f0)

struct hkMemoryAllocator_1419378f0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_1419378f0 {
    uint64_t f;
};

template <typename T>
struct hkArray_1419378f0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1419378f0*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1419378f0<Elem_1419378f0>;
}   // namespace f4m_1419378f0

// @f4 0x141937960
namespace f4m_141937960 {
void FUN_1417c8910(void*);
void FUN_141937b90(void*);

void FUN_141937960(void* apArg1)
{
    FUN_141937b90(apArg1);
    FUN_1417c8910(apArg1);
}
}   // namespace f4m_141937960

// @f4 0x1419379a0
namespace f4m_1419379a0 {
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

void FUN_1419379a0(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_1419379a0

// @f4 0x141937a00
namespace f4m_141937a00 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_141937430(void* self);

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

hkObj* target_141937a00(hkObj* self, uint32_t flags) {
    FUN_141937430(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x100 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141937a00

// @f4 0x141937a80
namespace f4m_141937a80 {
// addr: 0x141505ed0
// src: reasoned name

class Allocator_141505ed0 {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

struct ValueBuffer_141505ed0 {
    void* data;
    uint32_t unk08;
    int32_t count;
};

void FUN_141937a80(ValueBuffer_141505ed0* buffer, Allocator_141505ed0* allocator)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 8;
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_141937a80

// @f4 0x141937ae0
namespace f4m_141937ae0 {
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

namespace hkTypeManager { struct Type; }

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // src: PC_PDB_2019 0x141937ae0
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

template void hkArrayBase<hkTypeManager::Type*>::_pushBack(hkMemoryAllocator& alloc, hkTypeManager::Type* const& t);
}   // namespace f4m_141937ae0

// @f4 0x141937b90
namespace f4m_141937b90 {
class hkMemoryAllocator;

// Heap allocator instance used by hkContainerHeapAllocator.
extern hkMemoryAllocator DAT_14382a4d0;

namespace hkString {
void strFree(char* s, hkMemoryAllocator& alloc);
}

class hkBool {
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    operator bool() const { return m_bool != 0; }

    char m_bool;
};

class Dummy;

struct hkStringMapOperations {};
struct hkContainerHeapAllocator {};

template <class Operations, class Allocator> class hkCachedHashMap {
public:
    Dummy* getIterator() const;
    hkBool isValid(Dummy* it) const;
    unsigned __int64 getKey(Dummy* it) const;
    Dummy* getNext(Dummy* it) const;
    void clear();

    void* m_elem;      // +0x00
    int m_numElems;    // +0x08
    int m_hashMod;     // +0x0C
};

template <class V, class Allocator> class hkStringMap {
public:
    Dummy* getIterator() const { return m_map.getIterator(); }
    Dummy* getNext(Dummy* it) const { return m_map.getNext(it); }
    hkBool isValid(Dummy* it) const { return m_map.isValid(it); }
    void clear() { m_map.clear(); }

    hkCachedHashMap<hkStringMapOperations, Allocator> m_map; // +0x00
};

template <class V, class Allocator> class hkStorageStringMap : public hkStringMap<V, Allocator> {
public:
    void clear();
};

struct hkTypeManager {
    struct Type;
};

// Frees every stored key string, then empties the underlying map.
template <>
void hkStorageStringMap<hkTypeManager::Type*, hkContainerHeapAllocator>::clear()
// src: PC_PDB_2019 0x141937b90
{
    typedef hkStringMap<hkTypeManager::Type*, hkContainerHeapAllocator> StringMap;
    for (Dummy* it = StringMap::getIterator(); StringMap::isValid(it); it = StringMap::getNext(it)) {
        hkString::strFree(reinterpret_cast<char*>(m_map.getKey(it)), DAT_14382a4d0);
    }
    StringMap::clear();
}
}   // namespace f4m_141937b90

// @f4 0x141937c30
namespace f4m_141937c30 {
// src: PC_PDB_2019 0x140060630 (twin 0x141937c30)

struct hkMemoryAllocator_141937c30 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141937c30 {
    uint64_t f;
};

template <typename T>
struct hkArray_141937c30 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141937c30*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141937c30<Elem_141937c30>;
}   // namespace f4m_141937c30

// @f4 0x141937cd0
namespace f4m_141937cd0 {
void FUN_1419e8f00(void*);
void FUN_1419e9100(void*);

void FUN_141937cd0(void* apArg1)
{
    FUN_1419e8f00(apArg1);
    FUN_1419e9100(apArg1);
}
}   // namespace f4m_141937cd0

// @f4 0x141937f30
namespace f4m_141937f30 {
extern char DAT_14382a4d0;

// src: PC_PDB_2019 0x1417c8ad0
class Dummy;

// src: PC_PDB_2019 0x141654ea0
class hkMemoryAllocator;

// src: PC_PDB_2019 hkBool
class hkBool {
public:
    operator bool() const { return m_bool != 0; }

private:
    char m_bool;
};

// src: PC_PDB_2019 hkCachedHashMap<hkStringMapOperations,hkContainerHeapAllocator>
struct hkStringMapOperations {
};

// src: PC_PDB_2019 hkCachedHashMap<hkStringMapOperations,hkContainerHeapAllocator>
struct hkContainerHeapAllocator;

// src: PC_PDB_2019 hkCachedHashMap<hkStringMapOperations,hkContainerHeapAllocator>
template <class Operations, class Allocator>
class hkCachedHashMap {
public:
    struct Elem;

    // src: PC_PDB_2019 0x1417c8ee0
    void insert(unsigned __int64 key, unsigned __int64 val);
    // src: PC_PDB_2019 0x1417c8ad0
    Dummy* findKey(unsigned __int64 key) const;
    // src: PC_PDB_2019 0x1417c8d60
    unsigned __int64 getKey(Dummy* it) const;
    // src: PC_PDB_2019 0x1417c90b0
    hkBool isValid(Dummy* it) const;

    Elem* m_elem;
    int m_numElems;
    int m_hashMod;
    Operations m_ops;
};

typedef hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator> StringHashMap_141937f30;

// src: PC_PDB_2019 0x141654ea0
namespace hkString {
char* strDup(const char* src, hkMemoryAllocator& alloc);
}

void FUN_1417c93d0(StringHashMap_141937f30* map, Dummy* it, unsigned __int64 val);

struct Type_141937f30;

// A string-keyed map: thin typed wrappers over the shared hash map.
struct StringMap_141937f30 {
    Dummy* findKey(const char* key) const { return map.findKey((unsigned __int64)key); }
    hkBool isValid(Dummy* it) const { return map.isValid(it); }
    const char* getKey(Dummy* it) const { return (const char*)map.getKey(it); }
    void setValue(Dummy* it, Type_141937f30* val) { FUN_1417c93d0(&map, it, (unsigned __int64)val); }
    void insert(const char* key, Type_141937f30* val) { map.insert((unsigned __int64)key, (unsigned __int64)val); }

    StringHashMap_141937f30 map;
};

// A string map that owns copies of its keys.
struct StorageStringMap_141937f30 : StringMap_141937f30 {
};

// Sets the value stored under key, copying the key when it is new, and returns the stored key.
const char* FUN_141937f30(StorageStringMap_141937f30* self, const char* key, Type_141937f30* val)
{
    Dummy* it = self->findKey(key);
    if (!self->isValid(it))
    {
        key = hkString::strDup(key, *(hkMemoryAllocator*)&DAT_14382a4d0);
        self->insert(key, val);
    }
    else
    {
        key = self->getKey(it);
        self->setValue(it, val);
    }
    return key;
}
}   // namespace f4m_141937f30
