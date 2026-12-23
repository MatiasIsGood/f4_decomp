// src/f4staging/f4blk_1417e0000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1417ee0b0
namespace f4m_1417ee0b0 {
// src: Havok 2014.1.0 SDK, hkDataObjectImpl.h (hkDataRefCounted; refcount fields at +8 and +0xC,
// released through the virtual destructor)
class hkDataRefCounted
{
public:
    virtual ~hkDataRefCounted();

    void addExternalReference()
    {
        ++m_externalCount;
        ++m_count;
    }

    void removeExternalReference()
    {
        --m_externalCount;
        if (--m_count == 0)
            delete this;
    }

    hkUint16 m_externalCount;
    int m_count;
};

class hkDataObjectImpl;
class hkDataArrayImpl;
class hkDataClassImpl;
class hkDataObject;
class hkDataArray;
class hkDataObject_Value;
struct hkSubString;
struct _hkDataObject_MemberHandle;

// src: Havok 2014.1.0 SDK, hkDataObjectImpl.h (virtual order; the assign overloads sit at the
// slots the game calls: +0x80, +0x90, +0xa0, +0xa8 and +0xb8)
class hkDataObjectImpl : public hkDataRefCounted
{
public:
    virtual void unknown008();
    virtual void unknown010();
    virtual hkDataObject_Value accessByName(const char* name);
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual hkDataArrayImpl* asArray(const _hkDataObject_MemberHandle* handle);
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void assign(const _hkDataObject_MemberHandle* handle, const hkDataObject_Value& value);
    virtual void assign(const _hkDataObject_MemberHandle* handle, hkDataObjectImpl* value);
    virtual void assign(const _hkDataObject_MemberHandle* handle, hkDataArrayImpl* value);
    virtual void assign(const _hkDataObject_MemberHandle* handle, const char* value);
    virtual void assign(const _hkDataObject_MemberHandle* handle, float value);
    virtual void assign(const _hkDataObject_MemberHandle* handle, hkHalf value);
    virtual void assign(const _hkDataObject_MemberHandle* handle, const float* values, int count);
    virtual void assign(const _hkDataObject_MemberHandle* handle, int value);
    virtual void assign(const _hkDataObject_MemberHandle* handle, __int64 value);
};

// src: Havok 2014.1.0 SDK, hkDataObjectImpl.h (hkDataArrayImpl; setSize at +0x20)
class hkDataArrayImpl : public hkDataRefCounted
{
public:
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void setSize(int size);
};

// src: Havok 2014.1.0 SDK, hkDataObject.h (hkDataWorld; newArray at +0x30, findClass at +0x50)
struct hkDataClass_MemberInfo;
class hkDataWorld
{
public:
    virtual ~hkDataWorld();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual hkDataArrayImpl* newArray(hkDataObject& obj, const _hkDataObject_MemberHandle* handle, const hkDataClass_MemberInfo& minfo) const;
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual hkDataClassImpl* findClass(const char* name) const;
};

// src: Havok 2014.1.0 SDK, hkTypeManager.h
class hkTypeManager
{
public:
    enum SubType
    {
        SUB_TYPE_INVALID,
        SUB_TYPE_VOID,
        SUB_TYPE_BYTE,
        SUB_TYPE_REAL,
        SUB_TYPE_INT,
        SUB_TYPE_CSTRING,
        SUB_TYPE_CLASS,
        SUB_TYPE_POINTER,
        SUB_TYPE_ARRAY,
        SUB_TYPE_TUPLE,
        SUB_TYPE_COUNT_OF
    };

    struct Type
    {
        hkBool isTuple() const { return m_subType == SUB_TYPE_TUPLE; }
        hkBool isVec() const
        {
            return isTuple() && m_parent->isReal() &&
                (m_extra.m_size == 4 || m_extra.m_size == 8 || m_extra.m_size == 12 || m_extra.m_size == 16);
        }
        hkBool isArray() const { return m_subType == SUB_TYPE_ARRAY; }
        hkBool isReal() const { return m_subType == SUB_TYPE_REAL; }
        SubType getSubType() const { return m_subType; }

        SubType m_subType;
        Type* m_parent;
        union
        {
            const char* m_name;
            int m_size;
        } m_extra;
    };
};

// hkTypeManager::Type::getTupleSize (src: PDB 1.10.155 0x141935b60)
int FUN_141935b60(const hkTypeManager::Type* type);
// hkTypeManager::Type::getTypeName (src: PDB 1.10.155 0x141935b80)
const char* FUN_141935b80(const hkTypeManager::Type* type);

// src: PDB 1.10.155, hkDataClass_MemberInfo layout
struct hkDataClass_MemberInfo
{
    const char* m_name;
    const hkDataClassImpl* m_owner;
    hkTypeManager::Type* m_type;
    const void* m_valuePtr;
};

// src: Havok 2014.1.0 SDK, hkDataObject.h / hkDataObject.inl
class hkDataObject_Value
{
public:
    void operator=(__int64 value)
    {
        m_impl->assign(m_handle, value);
    }

    void operator=(float value)
    {
        m_impl->assign(m_handle, value);
    }

    void operator=(const char* value)
    {
        m_impl->assign(m_handle, value);
    }

    void operator=(const hkDataObject& value);

    void setVec(const float* values, int count)
    {
        m_impl->assign(m_handle, values, count);
    }

    hkDataArray asArray() const;

    hkDataObjectImpl* m_impl;
    const _hkDataObject_MemberHandle* m_handle;
};

class hkDataObject
{
public:
    hkDataObject() : m_impl(0) {}

    hkDataObject(hkDataObjectImpl* impl) : m_impl(impl)
    {
        if (m_impl)
            m_impl->addExternalReference();
    }

    ~hkDataObject()
    {
        if (m_impl)
            m_impl->removeExternalReference();
    }

    void operator=(const hkDataObject& other)
    {
        hkDataObjectImpl* impl = other.m_impl;
        if (impl)
            impl->addExternalReference();
        if (m_impl)
            m_impl->removeExternalReference();
        m_impl = impl;
    }

    hkDataObject_Value operator[](const char* name)
    {
        return m_impl->accessByName(name);
    }

    hkDataObjectImpl* getImplementation() { return m_impl; }

    hkDataObjectImpl* m_impl;
};

template <typename T>
class hkDataRefOwner
{
public:
    hkDataRefOwner(T* impl) : m_impl(impl)
    {
        if (m_impl)
            m_impl->addExternalReference();
    }

    ~hkDataRefOwner()
    {
        if (m_impl)
            m_impl->removeExternalReference();
    }

    T* m_impl;
};

// src: Havok 2014.1.0 SDK, hkDataObject.h / hkDataObject.inl
class hkDataArray
{
public:
    hkDataArray() {}
    hkDataArray(hkDataArrayImpl* impl) : m_impl(impl) {}

    void setSize(int size)
    {
        m_impl->setSize(size);
    }

    hkDataArrayImpl* getImplementation() { return m_impl; }

    hkDataArrayImpl* m_impl;
};


class hkDataArrayRetainer
{
public:
    hkDataArrayRetainer(hkDataArrayImpl* impl, hkDataArray& arr) : m_impl(impl)
    {
        arr.m_impl = m_impl;
        if (m_impl)
            m_impl->addExternalReference();
    }
    ~hkDataArrayRetainer()
    {
        if (m_impl)
            m_impl->removeExternalReference();
    }
    hkDataArrayImpl* m_impl;
};

inline void hkDataObject_Value::operator=(const hkDataObject& value)
{
    m_impl->assign(m_handle, const_cast<hkDataObject&>(value).getImplementation());
}

inline hkDataArray hkDataObject_Value::asArray() const
{
    return hkDataArray(m_impl->asArray(m_handle));
}

// the "int" name string (src: the integer case of this function)
extern const char DAT_142c4c124[];

// src: Havok 2014.1.0 SDK, hkXmlStreamParser.h (token at +0xb0)
class hkXmlStreamParser
{
public:
    enum Token
    {
        TOKEN_QBLOCK,
        TOKEN_BLOCK_START,
        TOKEN_BLOCK_START_END,
        TOKEN_BLOCK_END,
        TOKEN_TEXT,
        TOKEN_WHITESPACE,
        TOKEN_ERROR,
        TOKEN_EOF
    };

    Token advance();
    hkSubString getBlockName() const;
    hkResult getIntAttribute(const char* name, int& value) const;
    hkBool hasAttribute(const char* name) const;
    Token getToken() const { return m_token; }

    virtual ~hkXmlStreamParser();

    uint8_t unknown008[0xA8];
    Token m_token;
};

// src: Havok 2014.1.0 SDK, hkDataObject.h (hkSubString)
struct hkSubString
{
    const char* m_start;
    const char* m_end;
    hkBool operator==(const char* text) const;
};

class hkDataClassImpl;

namespace
{
class Reader
{
public:
    hkResult _parseMemberValue(const hkDataClass_MemberInfo& minfo, hkDataObject_Value& valueOut);

protected:
    hkResult _parseRealVector(float* values, int count);
    void _pushBlock();
    hkResult _popBlock();
    hkResult _parseArrayItems(int count, hkDataArray& arr);
    hkResult _parseInt(const char* name, __int64& value);
    hkResult _parseReal(const char* name, float& value);
    hkResult _parseAndCreateObject(const hkDataClassImpl* klass, hkDataObject& objOut);
    hkResult _parseString(const char*& strOut);

    template <typename TValue>
    hkResult _parseObjectReferenceImpl(TValue& valueOut);

    hkResult _parseObjectReference(hkDataObject_Value& valueOut) { return _parseObjectReferenceImpl(valueOut); }

    hkXmlStreamParser m_parser;
    hkDataWorld* m_world;
};

// src: PC_PDB_2019 0x1417ee0b0
hkResult Reader::_parseMemberValue(const hkDataClass_MemberInfo& minfo, hkDataObject_Value& valueOut)
{
    const hkTypeManager::Type* type = minfo.m_type;
    if (type->isTuple())
    {
        hkResult res;
        int size = FUN_141935b60(type);
        if (type->isVec())
        {
            float r[16];
            if (_parseRealVector(r, size) != HK_SUCCESS)
                return HK_FAILURE;
            valueOut.setVec(r, size);
            return HK_SUCCESS;
        }

        if (m_parser.hasAttribute("size"))
        {
            res = m_parser.getIntAttribute("size", size);
            if (res != HK_SUCCESS)
                return res;
            if (size != FUN_141935b60(type))
                return HK_FAILURE;
        }

        hkDataObject obj(valueOut.m_impl);
        hkDataArray arr;
        hkDataArrayRetainer arrOwner(obj[minfo.m_name].asArray().getImplementation(), arr);

        if (m_parser.getToken() != hkXmlStreamParser::TOKEN_BLOCK_START || !(m_parser.getBlockName() == "tuple"))
            return HK_FAILURE;

        _pushBlock();
        m_parser.advance();

        res = _parseArrayItems(FUN_141935b60(type), arr);
        if (res != HK_SUCCESS)
            return res;

        return _popBlock();
    }
    else if (type->isArray())
    {
        int size;
        hkResult res = m_parser.getIntAttribute("size", size);
        if (res != HK_SUCCESS)
            return res;

        hkDataObject obj(valueOut.m_impl);
        hkDataObject_Value value = obj[minfo.m_name];
        hkDataArray arr(m_world->newArray(obj, value.m_handle, minfo));
        hkDataRefOwner<hkDataArrayImpl> arrOwner(arr.getImplementation());

        arrOwner.m_impl->setSize(size);

        _pushBlock();
        m_parser.advance();

        if (_parseArrayItems(size, arr) != HK_SUCCESS)
            return HK_FAILURE;

        return _popBlock();
    }

    switch (type->getSubType())
    {
    case hkTypeManager::SUB_TYPE_BYTE:
    {
        __int64 i;
        hkResult res = _parseInt("byte", i);
        if (res != HK_SUCCESS)
            return res;
        valueOut = i;
        break;
    }
    case hkTypeManager::SUB_TYPE_INT:
    {
        __int64 i;
        hkResult res = _parseInt(DAT_142c4c124, i);
        if (res != HK_SUCCESS)
            return res;
        valueOut = i;
        break;
    }
    case hkTypeManager::SUB_TYPE_REAL:
    {
        float v;
        hkResult res = _parseReal("real", v);
        if (res != HK_SUCCESS)
            return res;
        valueOut = v;
        break;
    }
    case hkTypeManager::SUB_TYPE_CLASS:
    {
        hkDataClassImpl* cls = m_world->findClass(FUN_141935b80(type));
        if (!cls)
            return HK_FAILURE;

        hkDataObject obj;
        hkResult res = _parseAndCreateObject(cls, obj);
        if (res != HK_SUCCESS)
            return res;
        valueOut = obj;
        break;
    }
    case hkTypeManager::SUB_TYPE_POINTER:
        return _parseObjectReference(valueOut);
    case hkTypeManager::SUB_TYPE_CSTRING:
    {
        const char* s;
        hkResult res = _parseString(s);
        if (res != HK_SUCCESS)
            return HK_FAILURE;
        valueOut = s;
        break;
    }
    default:
        return HK_FAILURE;
    }

    return HK_SUCCESS;
}
}
}   // namespace f4m_1417ee0b0

// @f4 0x1417eebf0
namespace f4m_1417eebf0 {
struct hkSubString
{
    const char* m_start;
    const char* m_end;

    __forceinline hkSubString() {}
    __forceinline hkSubString(const char* start, const char* end) : m_start(start), m_end(end) {}
    __forceinline hkSubString(const hkStringBuf& buf) : m_start(buf.cString()), m_end(buf.cString() + buf.getLength()) {}
    hkSubString(const char* s);
    hkBool operator==(const char* s) const;
    hkBool operator!=(const char* s) const;
    __forceinline int length() const { return static_cast<int>(m_end - m_start); }
};

struct hkStringMapOperations
{
    int m_dummy;
};

template <typename OPS, typename ALLOC = hkContainerHeapAllocator>
class hkCachedHashMap
{
public:
    typedef class Dummy* Iterator;

    hkCachedHashMap(OPS ops = OPS());
    ~hkCachedHashMap();

    Iterator findKey(hkUlong key) const;
    hkBool isValid(Iterator it) const;
    void insert(hkUlong key, hkUlong val);
    hkUlong getKey(Iterator it) const;

    struct Elem
    {
        hkUlong hash;
        hkUlong key;
        hkUlong val;
    };

    Elem* m_elem;
    int m_numElems;
    int m_hashMod;
    OPS m_ops;
};

extern "C" void FUN_1417c93d0(
    hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator>* map,
    hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator>::Iterator it,
    hkUlong val);

class hkXmlStreamParser : public hkReferencedObject
{
public:
    enum Token
    {
        TOKEN_EOF = 0,
        TOKEN_BLOCK_START = 1,
        TOKEN_BLOCK_START_END = 2,
        TOKEN_BLOCK_END = 3,
        TOKEN_TEXT = 4,
        TOKEN_WHITESPACE = 5,
        TOKEN_ERROR = 6
    };

    virtual ~hkXmlStreamParser();

    Token advance();
    hkSubString getBlockName() const;
    hkSubString getLexeme() const;
    __forceinline Token getToken() const { return m_token; }

    static hkBool __cdecl needsDecode(const hkSubString& s);
    static hkResult __cdecl decodeString(const hkSubString& s, hkStringBuf& out);

public:
    hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator> m_entities;
    hkArray<void*> m_unknown1;
    hkArray<char> m_unknown2;
    char m_lex[0x58];
    hkArray<hkSubString> m_attrs;
    Token m_token;
};

template <typename V, typename Allocator = hkContainerHeapAllocator>
class hkStringMap
{
public:
    typedef typename hkCachedHashMap<hkStringMapOperations, Allocator>::Iterator Iterator;

    __forceinline Iterator findKey(const char* key) const
    {
        return m_map.findKey(reinterpret_cast<hkUlong>(key));
    }
    __forceinline hkBool isValid(Iterator it) const
    {
        return m_map.isValid(it);
    }
    __forceinline const char* getKey(Iterator it) const
    {
        return reinterpret_cast<const char*>(m_map.getKey(it));
    }
    __forceinline void setValue(Iterator it, V val)
    {
        FUN_1417c93d0(&m_map, it, static_cast<hkUlong>(val));
    }
    __forceinline void insert(const char* key, V val)
    {
        m_map.insert(reinterpret_cast<hkUlong>(key), static_cast<hkUlong>(val));
    }

protected:
    hkCachedHashMap<hkStringMapOperations, Allocator> m_map;
};

template <typename V, typename Allocator = hkContainerHeapAllocator>
class hkStorageStringMap : public hkStringMap<V, Allocator>
{
public:
    __forceinline const char* insert(const char* key, V val)
    {
        typename hkStringMap<V, Allocator>::Iterator it = this->findKey(key);
        if (this->isValid(it) == false)
        {
            key = hkString::strDup(key, Allocator::s_alloc);
            hkStringMap<V, Allocator>::insert(key, val);
        }
        else
        {
            key = this->getKey(it);
            this->setValue(it, val);
        }
        return key;
    }
};

namespace
{
    class Reader
    {
    protected:
        void _pushBlock();
        hkResult _popBlock();
        hkResult _parseString(const char*& stringOut);

        hkXmlStreamParser m_parser;
        char m_readerPad[0x30];
        hkStorageStringMap<int> m_stringMap;
        hkArray<const char*> m_blockStack;
    };

    // src: PC_PDB_2019 0x1417eebf0
    hkResult Reader::_parseString(const char*& stringOut)
    {
        stringOut = 0;

        hkSubString blockName = m_parser.getBlockName();
        if (blockName == "null")
        {
            m_parser.advance();
            return HK_SUCCESS;
        }
        if (!(blockName == "string"))
        {
            return HK_FAILURE;
        }

        if (m_parser.getToken() == hkXmlStreamParser::TOKEN_BLOCK_START_END)
        {
            m_parser.advance();
            stringOut = "";
            return HK_SUCCESS;
        }
        if (m_parser.getToken() != hkXmlStreamParser::TOKEN_BLOCK_START)
        {
            return HK_FAILURE;
        }

        _pushBlock();
        hkXmlStreamParser::Token tok = m_parser.advance();
        if (tok == hkXmlStreamParser::TOKEN_BLOCK_END)
        {
            stringOut = "";
            return _popBlock();
        }

        hkStringBuf buf;
        while (tok == hkXmlStreamParser::TOKEN_TEXT || tok == hkXmlStreamParser::TOKEN_WHITESPACE)
        {
            hkSubString lexeme = m_parser.getLexeme();
            buf.append(lexeme.m_start, lexeme.length());
            tok = m_parser.advance();
        }

        if (hkXmlStreamParser::needsDecode(buf))
        {
            hkStringBuf decodeBuf;
            hkXmlStreamParser::decodeString(buf, decodeBuf);
            buf = decodeBuf;
        }

        stringOut = m_stringMap.insert(buf.cString(), 1);
        return _popBlock();
    }
}
}   // namespace f4m_1417eebf0
