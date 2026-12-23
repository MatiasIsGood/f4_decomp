// src/f4staging/f4blk_1417e0000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1417ed050
namespace f4m_1417ed050 {
class Dummy;
struct hkStringMapOperations {};

template <typename Ops, typename Alloc>
struct hkCachedHashMap {
    void* m_elem;
    int m_numElems;
    int m_hashMod;
    hkUint8 m_pad[8];
    ~hkCachedHashMap();
    Dummy* getIterator() const;
    hkBool isValid(Dummy* it) const;
    Dummy* getNext(Dummy* it) const;
    hkUlong getKey(Dummy* it) const;
    hkUlong getValue(Dummy* it) const;
    void clear();
};

namespace hkString {
    void strFree(char* s, hkMemoryAllocator& a);
}

struct hkDataObjectImpl {
    virtual ~hkDataObjectImpl();
    hkUint16 m_externalCount;
    hkUint16 m_pad;
    hkUint32 m_count;
};

class hkDataObject {
public:
    hkDataObjectImpl* m_impl;
    ~hkDataObject() {
        hkDataObjectImpl* p = m_impl;
        if (p) {
            p->m_externalCount--;
            if (--p->m_count == 0) {
                delete p;
            }
        }
    }
};

struct StringPool {
    hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator> m_map;
    __forceinline ~StringPool() {
        for (Dummy* it = m_map.getIterator(); ; it = m_map.getNext(it)) {
            hkBool valid = m_map.isValid(it);
            if (!valid) break;
            hkString::strFree((char*)m_map.getKey(it), hkContainerHeapAllocator::s_alloc);
        }
        m_map.clear();
    }
};

struct hkXmlStreamParser {
    hkUint8 m_pad[0xb8];
    virtual ~hkXmlStreamParser();
};

struct PendingEntry {
    hkUint8 m_pad[0x28];
};

extern "C" void FUN_1417eff40(PendingEntry* p);

struct XmlTagfileReader {
    hkXmlStreamParser m_parser;
    hkArray<void*> m_a1;
    hkArray<void*> m_a2;
    hkUint64 m_padE0;
    StringPool m_stringCache;
    hkArray<void*> m_a3;
    hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator> m_pendingMap;
    hkArray<hkDataObject> m_objects;

    ~XmlTagfileReader();
};

XmlTagfileReader::~XmlTagfileReader() {
    for (Dummy* it = m_pendingMap.getIterator(); ; it = m_pendingMap.getNext(it)) {
        hkBool valid = m_pendingMap.isValid(it);
        if (!valid) break;
        PendingEntry* p = (PendingEntry*)m_pendingMap.getValue(it);
        if (p) {
            FUN_1417eff40(p);
            hkMemoryRouter::getInstance().heap().blockFree(p, sizeof(PendingEntry));
        }
    }
}
}   // namespace f4m_1417ed050

// @f4 0x1417ed640
namespace f4m_1417ed640 {
struct hkSubString
{
    hkSubString() : begin(0), end(0) {}

    const char* begin;
    const char* end;
    hkBool operator==(const char* text) const;
};

class hkXmlStreamParser
{
public:
    enum Token { ProcessingInstruction, StartElement };   // src: reasoned names (0: the <?xml ?> block, 1: an opening tag)
    Token advance();
    Token _skipWhiteSpace();   // 0x1417edaf0 (the map files Reader::_skipWhiteSpace at the same address)
    hkSubString getBlockName() const;
    hkResult getValue(const char* name, hkSubString& value) const;
    hkResult getIntAttribute(const char* name, int& value) const;
    template <class T>
    hkResult getIntListAttribute(const char* name, hkArray<T>& values) const;
};

// hkError::messageAssert (PC_PDB_2019 0x1416ddfb0; the symbol map has no name for it, so it is called by its address name)
int FUN_1416ddfb0(int id, const char* description, const char* file, int line);

namespace hkXmlTagfile
{
    struct Header
    {
        int m_version;
        hkStringPtr m_sdkVersion;
        int m_maxpredicate;
        hkArray<unsigned short> m_truePredicates;
    };
}

namespace
{
class Reader
{
public:
    hkResult readHeader(hkXmlTagfile::Header& out);

private:
    hkXmlStreamParser parser;
};

// src: PC_PDB_2019 0x1417ed640
hkResult Reader::readHeader(hkXmlTagfile::Header& out)
{
    parser.advance();
    if (parser._skipWhiteSpace() == hkXmlStreamParser::ProcessingInstruction)
        parser.advance();

    if (parser._skipWhiteSpace() != hkXmlStreamParser::StartElement ||
        !(parser.getBlockName() == "hktagfile") ||
        parser.getIntAttribute("version", out.m_version) == HK_FAILURE)
        return HK_FAILURE;

    switch (out.m_version)
    {
    case 1:
    case 2:
        {
            hkSubString sdkVersionStr;
            if (parser.getValue("sdkversion", sdkVersionStr) == HK_SUCCESS)
            {
                const char* begin = sdkVersionStr.begin;
                out.m_sdkVersion.set(begin + 1, static_cast<int>(sdkVersionStr.end - begin) - 2);
            }

            if (out.m_version >= 2 &&
                (parser.getIntAttribute("maxpredicate", out.m_maxpredicate) != HK_SUCCESS ||
                 parser.getIntListAttribute("predicates", out.m_truePredicates) == HK_FAILURE))
                return HK_FAILURE;
            return HK_SUCCESS;
        }
    default:
        {
            char assertBuf[512]; // Diagnostic text buffer.
            hkErrStream ostr(assertBuf, sizeof(assertBuf));
            ostr << "Unrecognised tagfile version " << out.m_version;
            FUN_1416ddfb0(0x23c6037f, assertBuf, "Tagfile\\Xml\\hkXmlTagfileReader.cpp", 1178);
        }
        return HK_FAILURE;
    }
}
}
}   // namespace f4m_1417ed640

// @f4 0x1417ed900
namespace f4m_1417ed900 {
// src: PC_PDB_2019 0x1417ed900
// `anonymous namespace'::Reader::_getString(hkSubString const& text)
// Returns the interned copy of the text, adding it to the reader's string cache the first time.

// src: PDB 1.10.155
struct hkSubString
{
    const char* m_start;
    const char* m_end;
};

// src: PDB 1.10.155
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

// src: PDB 1.10.155 - hkContainerHeapAllocator::s_alloc
extern hkMemoryAllocator DAT_14382a4d0;

// src: PDB 1.10.155
struct hkResult
{
    int m_error;
};

// src: PDB 1.10.155 - hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator>
struct hkStringCache
{
    void* m_elem;
    int m_numElems;
    int m_hashMod;
    void* m_ops;
};

extern hkResult& FUN_1414d7140(hkResult& result, hkMemoryAllocator& alloc, void* array, int reqElem, int sizeElem);
extern char* FUN_1416549c0(char* dest, const char* src, int count);
extern char* FUN_141654ea0(const char* str, hkMemoryAllocator& alloc);
extern void* FUN_1417c8ad0(void* map, const char* key);
extern void* FUN_1417c8d60(void* map, void* key);
extern void FUN_1417c8ee0(void* map, void* key, int value);
extern char* FUN_1417c90b0(void* map, char* isValidOut, void* key);
extern void FUN_1417c93d0(void* map, void* key, int value);

// src: PDB 1.10.155
struct Reader
{
    char m_pad0[0xE8];
    hkStringCache m_stringCache;
};

// src: PDB 1.10.155 - hkInplaceArray<char, 128, hkContainerHeapAllocator>
struct hkCharBuffer
{
    char* m_data;
    int m_size;
    int m_capacityAndFlags;
    char m_storage[128];

    hkCharBuffer()
    {
        m_data = m_storage;
        m_size = 0;
        m_capacityAndFlags = (int)0x80000000 | 128;
    }

    ~hkCharBuffer()
    {
        m_size = 0;
        if ((m_capacityAndFlags & (int)0x80000000) == 0)
        {
            hkMemoryAllocator* alloc = &DAT_14382a4d0;
            alloc->bufFree(m_data, m_capacityAndFlags & 0x3FFFFFFF);
        }
    }

    void reserve(int n, hkResult& result)
    {
        if (n > (m_capacityAndFlags & 0x3FFFFFFF))
        {
            int doubled = 2 * (m_capacityAndFlags & 0x3FFFFFFF);
            int newSize = (n < doubled) ? doubled : n;
            FUN_1414d7140(result, DAT_14382a4d0, this, newSize, 1);
        }
    }
};

const char* FUN_1417ed900(Reader* self, const hkSubString& text)
{
    hkCharBuffer buffer;
    union
    {
        hkResult reserveResult;
        char isValidResult;
    } scratch;
    int len = (int)(text.m_end - text.m_start);
    int n = len + 1;

    if (n > 128)
    {
        buffer.reserve(n, scratch.reserveResult);
    }

    buffer.m_size = n;
    FUN_1416549c0(buffer.m_data, text.m_start, len);
    buffer.m_data[len] = 0;

    char* str = buffer.m_data;
    void* key = FUN_1417c8ad0(&self->m_stringCache, str);
    FUN_1417c90b0(&self->m_stringCache, &scratch.isValidResult, key);

    char* result;
    if (!scratch.isValidResult)
    {
        result = FUN_141654ea0(str, DAT_14382a4d0);
        FUN_1417c8ee0(&self->m_stringCache, result, 1);
    }
    else
    {
        result = (char*)FUN_1417c8d60(&self->m_stringCache, key);
        FUN_1417c93d0(&self->m_stringCache, key, 1);
    }

    return result;
}
}   // namespace f4m_1417ed900

// @f4 0x1417edbc0
namespace f4m_1417edbc0 {
struct hkSubString {
    const char* m_start;
    const char* m_end;
    hkBool operator==(const char* s) const;
};

class hkTypeManager {
public:
    struct Type {};
    Type* makeArray(Type* t);
    Type* makeTuple(Type* t, int count);
};

struct CinfoMember {
    const char* m_name;
    hkTypeManager::Type* m_type;
    const void* m_valuePtr;
};

struct ClassCinfo {
    const char* m_name;
    int m_version;
    int m_padC;
    const char* m_parent;
    hkArray<CinfoMember> m_members;
};

class hkDataWorld {
public:
    virtual ~hkDataWorld();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void newClass(const ClassCinfo& cinfo);
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void* findClass(const char* name) const;
    virtual void v11();
    virtual hkTypeManager* getTypeManager();
};

class hkXmlStreamParser {
public:
    enum Token {
        TOKEN_EOF = 0,
        TOKEN_TEXT = 1,
        TOKEN_START_ELEMENT = 2,
        TOKEN_END_ELEMENT = 3
    };
    Token advance();
    Token _skipWhiteSpace();
    hkSubString getBlockName() const;
    hkResult getIntAttribute(const char* name, int& out) const;
};

class XmlTagfileReader : public hkXmlStreamParser {
public:
    hkUint8 m_pad0[0xb8];
    hkDataWorld* m_world;

    hkResult readClass();
};

extern "C" void FUN_1417ed800(XmlTagfileReader* self);
extern "C" const char* FUN_1417eda70(XmlTagfileReader* self, const char* attr);
extern "C" hkTypeManager::Type* FUN_1417ede90(XmlTagfileReader* self, const char* typeName, const char* className);
extern "C" hkBool* FUN_1417edb20(XmlTagfileReader* self, hkBool* out, const char* attr, int def);
extern "C" hkResult* FUN_1417ed870(XmlTagfileReader* self, hkResult* out);

static __forceinline hkResult callEnd(XmlTagfileReader* self) {
    hkResult r;
    return *FUN_1417ed870(self, &r);
}

hkResult XmlTagfileReader::readClass() {
    FUN_1417ed800(this);
    const char* name = FUN_1417eda70(this, "name");
    if (!name) {
        return HK_FAILURE;
    }

    int version = 0;
    getIntAttribute("version", version);
    const char* parent = FUN_1417eda70(this, "parent");

    ClassCinfo cinfo;
    cinfo.m_name = name;
    cinfo.m_version = version;
    cinfo.m_parent = parent;

    hkTypeManager* tm = m_world->getTypeManager();
    advance();
    while (_skipWhiteSpace() == TOKEN_START_ELEMENT) {
        if (!(getBlockName() == "member")) {
            break;
        }
        const char* mname = FUN_1417eda70(this, "name");
        const char* mtype = FUN_1417eda70(this, "type");
        const char* mclass = FUN_1417eda70(this, "class");
        if (!mname || !mtype) {
            return HK_FAILURE;
        }
        hkTypeManager::Type* t = FUN_1417ede90(this, mtype, mclass);
        if (!t) {
            return HK_FAILURE;
        }
        hkBool isArr;
        if (*FUN_1417edb20(this, &isArr, "array", 0)) {
            t = tm->makeArray(t);
        }
        int count = 0;
        getIntAttribute("count", count);
        if (count > 0) {
            t = tm->makeTuple(t, count);
        }
        CinfoMember& m = cinfo.m_members.expandOne();
        m.m_name = mname;
        m.m_type = t;
        m.m_valuePtr = 0;
        if (mclass) {
            m_world->findClass(mclass);
        }
        advance();
    }

    if (callEnd(this) == HK_FAILURE) {
        return HK_FAILURE;
    }
    advance();
    m_world->newClass(cinfo);
    return HK_SUCCESS;
}
}   // namespace f4m_1417edbc0
