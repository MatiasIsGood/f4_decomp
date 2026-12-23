// src/f4staging/f4blk_141940000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>

// @f4 0x141941160
namespace f4m_141941160 {
class hkStreamReader : public hkReferencedObject {
};

class hkFileSystem : public hkReferencedObject {
public:
    virtual hkRefNew<hkStreamReader> openReader(const char* name, int mode = 1);
};

extern hkFileSystem* DAT_145b03138;

class hkIArchive : public hkReferencedObject {
public:
    hkIArchive(const char* filename, hkBool bs);
    virtual ~hkIArchive();

    hkRefPtr<hkStreamReader> m_streamReader;
    hkBool m_byteSwap;
};

// src: PC_PDB_2019 0x141941160
hkIArchive::hkIArchive(const char* filename, hkBool bs) : m_byteSwap(bs)
{
    m_streamReader = DAT_145b03138->openReader(filename);
}
}   // namespace f4m_141941160

// @f4 0x1419412e0
namespace f4m_1419412e0 {
class hkBaseObject {
public:
    virtual ~hkBaseObject() {}
    virtual void reserved1() {}
    virtual void reserved2() {}
};

class hkReferencedObject : public hkBaseObject {
public:
    virtual void deallocate() {}

    void removeReference() {
        if (m_memSizeAndFlags != 0) {
            uint32_t oldValue;
            uint32_t newValue;
            do {
                oldValue = *reinterpret_cast<uint32_t*>(&m_referenceCount);
                newValue = (oldValue & 0xFFFF0000u) | ((oldValue - 1) & 0xFFFFu);
            } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&m_referenceCount),
                                                 static_cast<long>(newValue),
                                                 static_cast<long>(oldValue)) != static_cast<long>(oldValue));
            if (static_cast<uint16_t>(newValue) == 0) {
                deallocate();
            }
        }
    }

    uint16_t m_referenceCount;
    uint16_t m_memSizeAndFlags;
};

class hkStreamReader : public hkReferencedObject {
public:
    virtual ~hkStreamReader() {}
};

template <class T>
class hkRefPtr {
public:
    ~hkRefPtr() {
        if (m_pntr) {
            m_pntr->removeReference();
        }
        m_pntr = nullptr;
    }

    T* m_pntr;
};

class hkBool {
public:
    bool m_value;
};

class hkIArchive : public hkReferencedObject {
public:
    virtual ~hkIArchive();

    hkRefPtr<hkStreamReader> m_streamReader;
    hkBool m_byteSwap;
};

// src: PC_PDB_2019 0x1419412e0
hkIArchive::~hkIArchive() {}
}   // namespace f4m_1419412e0

// @f4 0x141941900
#pragma push_macro("HK_FORCE_INLINE")
namespace f4m_141941900 {
// src: PC_PDB_2019 0x141941900

#define HK_FORCE_INLINE __forceinline

typedef unsigned short hkUint16;
typedef unsigned int hkUint32;

enum hkResultEnum { HK_SUCCESS = 0, HK_FAILURE = 1 };

struct hkResult {
    hkResult(hkResultEnum b) : m_enum(b) {}
    hkResultEnum m_enum;
};

class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
};

// hkContainerHeapAllocator::s_alloc
extern hkMemoryAllocator DAT_14382a4d0;

struct hkContainerHeapAllocator {
    HK_FORCE_INLINE hkMemoryAllocator& get(const void*) { return DAT_14382a4d0; }
};

struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqElements, int sizeElem);
};

template <class T, class Allocator>
class hkArray {
public:
    enum {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = 0x80000000,
    };

    HK_FORCE_INLINE hkArray() : m_data(nullptr), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}

    HK_FORCE_INLINE int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    HK_FORCE_INLINE hkResult reserve(int n) {
        const int capacity = getCapacity();
        if (capacity < n) {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            return hkArrayUtil::_reserve(Allocator().get(this), this, newSize, sizeof(T));
        }
        return HK_SUCCESS;
    }

    HK_FORCE_INLINE void setSize(int n) {
        reserve(n);
        m_size = n;
    }

    HK_FORCE_INLINE void setSizeUnchecked(int n) { m_size = n; }
    HK_FORCE_INLINE T& operator[](int i) { return m_data[i]; }
    HK_FORCE_INLINE T* begin() { return m_data; }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkBaseObject {
public:
    virtual ~hkBaseObject();
};

class hkReferencedObject : public hkBaseObject {
public:
    HK_FORCE_INLINE hkReferencedObject() : m_memSizeAndRefCount(0xFFFF0001) {}

    HK_FORCE_INLINE hkUint16 getMemorySizeAndFlags() const {
        return reinterpret_cast<const hkUint16*>(&m_memSizeAndRefCount)[1];
    }

    HK_FORCE_INLINE void addReference() const {
        if (getMemorySizeAndFlags() != 0) {
            hkUint32 oldVal;
            hkUint32 newVal;
            do {
                oldVal = m_memSizeAndRefCount;
                newVal = oldVal ^ (((oldVal + 1) ^ oldVal) & 0xFFFF);
            } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&m_memSizeAndRefCount), newVal, oldVal) !=
                     static_cast<long>(oldVal));
        }
    }

    mutable hkUint32 m_memSizeAndRefCount;
};

class hkStreamReader : public hkReferencedObject {};

class hkParserBuffer : public hkReferencedObject {
public:
    hkParserBuffer(hkStreamReader* reader);
    virtual ~hkParserBuffer();

    int m_bufferStart;
    int m_lexemeStart;
    char* m_pos;
    hkArray<char, hkContainerHeapAllocator> m_buffer;
    hkStreamReader* m_reader;
    int m_row;
    int m_col;
};

hkParserBuffer::hkParserBuffer(hkStreamReader* reader) : m_reader(reader)
{
    m_reader->addReference();
    m_buffer.setSize(1);
    m_buffer[0] = 0;
    m_buffer.setSizeUnchecked(0);
    m_pos = m_buffer.begin();
    m_bufferStart = 0;
    m_lexemeStart = 0;
    m_row = 0;
    m_col = 0;
}
}   // namespace f4m_141941900
#pragma pop_macro("HK_FORCE_INLINE")

// @f4 0x141941f30
namespace f4m_141941f30 {
class hkStreamReader : public hkReferencedObject {};

class hkParserBuffer : public hkReferencedObject {
    const char* m_bufferStart;
    const char* m_current;
    hkArray<char> m_buffer;
    hkRefPtr<hkStreamReader> m_reader;
    int m_startOffset;
    int m_endOffset;
};

class hkXmlLexAnalyzer : public hkReferencedObject {
public:
    explicit hkXmlLexAnalyzer(hkStreamReader* reader);
    virtual ~hkXmlLexAnalyzer();

private:
    hkParserBuffer m_buffer;
    int m_token;
};

struct hkStringMapOperations {};

template <class Operations, class Allocator>
class hkCachedHashMap {
public:
    explicit hkCachedHashMap(Operations operations);
    ~hkCachedHashMap();

private:
    struct Element;
    Element* m_elem;
    int m_numElems;
    int m_hashMod;
    Operations m_ops;
};

template <class V, class Allocator>
class hkStringMap {
    hkCachedHashMap<hkStringMapOperations, Allocator> m_map;

public:
    hkStringMap() : m_map(hkStringMapOperations()) {}
};

class hkXmlStreamParser : public hkReferencedObject {
public:
    explicit hkXmlStreamParser(hkStreamReader* reader);
    virtual ~hkXmlStreamParser();

private:
    struct SubString {
        int m_start;
        int m_end;
    };
    enum Token { TOKEN_ERROR = 6 };

    hkStringMap<int, hkContainerHeapAllocator> m_attribMap;
    hkArray<const char*> m_keys;
    hkArray<char> m_keyStorage;
    hkXmlLexAnalyzer m_lex;
    hkArray<SubString> m_lexemes;
    Token m_token;
};

// src: PC_PDB_2019 0x141941f30
hkXmlStreamParser::hkXmlStreamParser(hkStreamReader* reader) : m_lex(reader), m_token(TOKEN_ERROR)
{
}
}   // namespace f4m_141941f30
