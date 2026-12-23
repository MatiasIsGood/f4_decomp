// src/f4staging/f4blk_1417e0000_e_f4_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1417ee780
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1417ee780 {
// src: Havok 2013.2 Common/Serialize/Tagfile/Xml/hkXmlTagfileReader.cpp + PC_PDB_2019 0x1417ee780
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif

template<class T0, class T1> class hkStringMap;
template<class T0, class T1> class hkCachedHashMap;
class hkParserBuffer;
class hkStreamReader;
struct hkStringMapOperations;
class hkXmlLexAnalyzer;
class hkXmlStreamParser;

// Havok/common/base/container/stringmap/hkstringmap.h:14  (size 0x1)
struct hkStringMapOperations
{
};

// Havok/common/base/container/stringmap/hkcachedhashmap.h:14  (size 0x18)
template<> class hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator>
{
public:
    struct Elem;
    hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator>::Elem* m_elem;   // 0x0
    int m_numElems;   // 0x8
    int m_hashMod;   // 0xc
    hkStringMapOperations m_ops;   // 0x10
};

// Havok/common/base/container/stringmap/hkstringmap.h:36  (size 0x18)
template<class T0, class T1> class hkStringMap
{
public:
    hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator> m_map;   // 0x0
};

// Havok/common/serialize/util/xml/hkparserbuffer.h:18  (size 0x40)
class hkParserBuffer : public hkReferencedObject
{
public:
    virtual ~hkParserBuffer();   // slot 0 (+0x0)
    int m_bufferStart;   // 0x10
    int m_lexemeStart;   // 0x14
    char* m_pos;   // 0x18
    hkArray<char, hkContainerHeapAllocator> m_buffer;   // 0x20
    hkStreamReader* m_reader;   // 0x30
    int m_row;   // 0x38
    int m_col;   // 0x3c
};

// Havok/common/serialize/util/xml/hkxmllexanalyzer.h:13  (size 0x58)
class hkXmlLexAnalyzer : public hkReferencedObject
{
public:
    virtual ~hkXmlLexAnalyzer();   // slot 0 (+0x0)
    hkParserBuffer m_buffer;   // 0x10
    int m_state;   // 0x50
};

// Havok/common/serialize/util/xml/hkxmlstreamparser.h:18  (size 0xb8)
class hkXmlStreamParser : public hkReferencedObject
{
public:
    struct SubString;
    // src: Havok 2013.2 Common/Serialize/Util/Xml/hkXmlStreamParser.h:23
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
    // Havok/common/serialize/util/xml/hkxmlstreamparser.h:86  (size 0x8)
    struct SubString
    {
        int m_start;   // 0x0
        int m_end;   // 0x4
    };
    virtual ~hkXmlStreamParser();   // slot 0 (+0x0)
    hkXmlStreamParser::Token advance();   // callee 0x141941f10
    hkStringMap<int, hkContainerHeapAllocator> m_attribMap;   // 0x10
    hkArray<char const *, hkContainerHeapAllocator> m_keys;   // 0x28
    hkArray<char, hkContainerHeapAllocator> m_keyStorage;   // 0x38
    hkXmlLexAnalyzer m_lex;   // 0x48
    hkArray<hkXmlStreamParser::SubString, hkContainerHeapAllocator> m_lexemes;   // 0xa0
    hkXmlStreamParser::Token m_token;   // 0xb0
};

// Havok/common/base/system/io/reader/hkstreamreader.h:20  (size 0x10)
class hkStreamReader : public hkReferencedObject
{
public:
};

// src: Havok 2013.2 Common/Serialize/TypeManager/hkTypeManager.h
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
        __forceinline hkBool isTuple() const { return m_subType == SUB_TYPE_TUPLE; }
        __forceinline hkBool isVec() const
        {
            return (isTuple() &&
                    m_parent->isReal() &&
                    (m_size == 4 ||
                     m_size == 8 ||
                     m_size == 12 ||
                     m_size == 16));
        }
        __forceinline hkBool isByte() const { return m_subType == SUB_TYPE_BYTE; }
        __forceinline hkBool isReal() const { return m_subType == SUB_TYPE_REAL; }
        __forceinline int getTupleSize() const;
        __forceinline SubType getSubType() const { return m_subType; }

        SubType m_subType;   // 0x0
        Type* m_parent;      // 0x8
        int m_size;          // 0x10 (tuple size in hkTypeManager::Type::m_extra)
    };
};

extern "C" int __cdecl FUN_141935b60(const hkTypeManager::Type*);
__forceinline int hkTypeManager::Type::getTupleSize() const { return FUN_141935b60(this); }

// src: Havok 2013.2 Common/Serialize/Data/hkDataObjectDeclarations.h
class hkDataObject;
class hkDataArray;
class hkDataClass;
class hkDataWorld;
class hkDataObjectImpl;
class hkDataArrayImpl;
class hkDataClassImpl;
struct hkStridedBasicArray;

struct _hkDataObject_MemberHandle;
typedef const _hkDataObject_MemberHandle* hkDataObject_MemberHandle;
typedef int hkDataObject_Iterator;
typedef hkTypeManager::Type* hkDataObject_Type;

class hkDataObject_Value;
class hkDataArray_Value;

struct hkDataClass_MemberInfo
{
    hkDataClass_MemberInfo() : m_name(0), m_owner(0), m_type(0), m_valuePtr(0) {}
    const char* m_name;
    const hkDataClassImpl* m_owner;
    hkTypeManager::Type* m_type;
    const void* m_valuePtr;
};

struct hkDataObject_Handle
{
    void* p0;
    void* p1;
};

// src: Havok 2014.1.0 Common/Serialize/Data/hkDataObjectImpl.h
class hkDataRefCounted
{
public:
    virtual ~hkDataRefCounted();
    void addReference() const
    {
        ++m_count;
    }
    void removeReference() const
    {
        if (--m_count == 0)
        {
            delete this;
        }
    }
    void addExternalReference() const
    {
        m_memSizeAndExternalCount = (m_memSizeAndExternalCount & 0xFFFF0000) | (((m_memSizeAndExternalCount & 0xFFFF) + 1) & 0xFFFF);
        addReference();
    }
    void removeExternalReference() const
    {
        m_memSizeAndExternalCount = (m_memSizeAndExternalCount & 0xFFFF0000) | (((m_memSizeAndExternalCount & 0xFFFF) - 1) & 0xFFFF);
        removeReference();
    }
    mutable hkUint32 m_memSizeAndExternalCount;
    mutable hkInt32 m_count;
};

// src: Havok 2013.2 Common/Serialize/Data/hkDataObjectImpl.h
class hkDataArrayImpl : public hkDataRefCounted
{
public:
    typedef hkDataObject_Type Type;

    virtual Type getType() const = 0;
    virtual void clear() = 0;
    virtual void reserve(int n) = 0;
    virtual void setSize(int size) = 0;
    virtual int getSize() const = 0;
    virtual const hkDataClassImpl* getClass() const = 0;
    virtual hkDataWorld* getWorld() const = 0;
    virtual hkResult asStridedBasicArray(hkStridedBasicArray& arrOut) = 0;
    virtual int getUnderlyingIntegerSize() const = 0;
    virtual hkDataArrayImpl* swizzleObjectMember(const char* name) const = 0;
    virtual const hkReal* asVec(int index) const = 0;
    virtual void setVec(int index, const hkReal* val) = 0;
    virtual const char* asString(int index) const = 0;
    virtual void setString(int index, const char* val) = 0;
    virtual hkReal asReal(int index) const = 0;
    virtual void setReal(int index, hkReal val) = 0;
    virtual int asInt(int index) const = 0;
    virtual void setInt(int index, int val) = 0;
    virtual hkInt64 asInt64(int index) const = 0;
    virtual void setInt64(int index, hkInt64 val) = 0;
    virtual hkDataObjectImpl* asObject(int index) const = 0;
    virtual void setObject(int index, hkDataObjectImpl* val) = 0;
};

class hkDataClassImpl : public hkDataRefCounted
{
public:
    typedef hkDataClass_MemberInfo MemberInfo;

    virtual const hkDataWorld* getWorld() const = 0;
    virtual const char* getName() const = 0;
    virtual int getVersion() const = 0;
    virtual hkDataClassImpl* getParent() const = 0;
    virtual hkBool isSuperClass(const hkDataClassImpl* k) const = 0;
    virtual int getNumDeclaredMembers() const = 0;
    virtual void getDeclaredMemberInfo(int i, MemberInfo& info) const = 0;
    virtual int getDeclaredMemberIndexByName(const char* name) const = 0;
    virtual int getNumMembers() const = 0;
    virtual void getMemberInfo(int i, MemberInfo& info) const = 0;
    virtual int getMemberIndexByName(const char* name) const = 0;
    virtual void getAllMemberInfo(hkArrayBase<MemberInfo>& infos) const = 0;
};

// src: Havok 2013.2 Common/Serialize/Data/hkDataObject.h
class hkDataObject_Value
{
public:
    typedef hkDataObject_MemberHandle MemberHandle;
    typedef hkDataObject_Type Type;

    hkDataObject_Value(hkDataObjectImpl* impl, MemberHandle handle) : m_impl(impl), m_handle(handle) {}
    hkDataObjectImpl* m_impl;
    MemberHandle m_handle;
};

class hkDataObjectImpl : public hkDataRefCounted
{
public:
    typedef hkDataObject_Iterator Iterator;
    typedef hkDataObject_MemberHandle MemberHandle;
    typedef hkDataObject_Handle Handle;
    typedef hkDataObject_Value Value;

    virtual Handle getHandle() const = 0;
    virtual const hkDataClassImpl* getClass() const = 0;
    virtual Value accessByName(const char* name) = 0;
};

class hkDataClass
{
public:
    typedef hkDataClass_MemberInfo MemberInfo;

    inline hkDataClass(hkDataClassImpl* impl) : m_impl(impl) {}
    inline ~hkDataClass() {}

    inline void getMemberInfo(int i, MemberInfo& info) const { m_impl->getMemberInfo(i, info); }
    inline int getMemberIndexByName(const char* name) const { return m_impl->getMemberIndexByName(name); }

private:
    hkDataClassImpl* m_impl;
};

class hkDataObject
{
public:
    typedef hkDataObject_Type Type;
    typedef hkDataObject_MemberHandle MemberHandle;
    typedef hkDataObject_Iterator Iterator;
    typedef hkDataObject_Value Value;
    typedef hkDataObject_Handle Handle;

    __forceinline hkDataObject() : m_impl(0) {}
    __forceinline hkDataObject(hkDataObjectImpl* i) : m_impl(i)
    {
        if (m_impl)
        {
            m_impl->addExternalReference();
        }
    }
    __forceinline hkDataObject(const hkDataObject& o) : m_impl(o.m_impl)
    {
        if (m_impl)
        {
            m_impl->addExternalReference();
        }
    }
    __forceinline ~hkDataObject()
    {
        if (m_impl)
        {
            m_impl->removeExternalReference();
        }
    }

    inline Value operator[](const char* name) { return m_impl->accessByName(name); }
    inline hkDataObjectImpl* getImplementation() { return m_impl; }

private:
    hkDataObjectImpl* m_impl;
};

class hkDataArray_Value
{
public:
    typedef hkDataObject_Type Type;

    __forceinline hkDataObject asObject() const
    {
        return hkDataObject(const_cast<hkDataObjectImpl*>(m_impl->asObject(m_index)));
    }
    __forceinline void setVec(const hkReal* ra, int nreal)
    {
        m_impl->setVec(m_index, ra);
    }
    __forceinline void operator=(const char* s)
    {
        m_impl->setString(m_index, s);
    }

private:
    friend class hkDataArray;
    hkDataArray_Value(hkDataArrayImpl* impl, int idx) : m_impl(impl), m_index(idx) {}
    hkDataArrayImpl* m_impl;
    int m_index;
};

class hkDataArray
{
public:
    typedef hkDataObject::Type Type;
    typedef hkDataArray_Value Value;

    __forceinline Value operator[](int i)
    {
        return Value(m_impl, i);
    }
    __forceinline Type getType() const
    {
        return m_impl->getType();
    }

private:
    hkDataArrayImpl* m_impl;
};

namespace
{

struct ReferenceInfo;

struct Reader
{
    typedef hkXmlStreamParser::Token Token;

protected:
    template <typename T>
    hkResult _parseObjectReferenceImpl(T& valueOut);

    Token _skipWhiteSpace();
    hkResult _parseArrayItems(int numElems, hkDataArray& arr);
    hkResult _parseRealVector(hkReal* out, int numReal);
    hkResult _parseString(const char*& stringOut);
    hkResult _parseObjectReference(hkDataArray::Value& valueOut) { return _parseObjectReferenceImpl(valueOut); }
    hkResult _parseObject(hkDataObject& obj);
    hkResult _parseIntArray(const char* blockName, hkDataArray& arr);
    hkResult _parseRealArray(const char* blockName, hkDataArray& arr);

    hkXmlStreamParser m_parser;                                     // 0x000
    hkDataWorld* m_world;                                           // 0x0b8
    hkArray<hkDataClassImpl*> m_classes;                            // 0x0c0
    hkArray<char*> m_prevStrings;                                   // 0x0d0
    int m_numPrevStringsStatic;                                     // 0x0e0
    hkStringMap<int, hkContainerHeapAllocator> m_stringMap;         // 0x0e8
    hkArray<const char*> m_blockStack;                              // 0x100
    hkStringMap<ReferenceInfo*, hkContainerHeapAllocator> m_referenceMap; // 0x110
    hkArray<hkDataObject> m_tmpObjects;                             // 0x128
};

// src: Havok 2013.2 Common/Serialize/Tagfile/Xml/hkXmlTagfileReader.cpp:655 + PC_PDB_2019 0x1417ee780
hkResult Reader::_parseArrayItems(int numElems, hkDataArray& arr)
{
    hkDataObject::Type type = arr.getType();
    switch (type->getSubType())
    {
        case hkTypeManager::SUB_TYPE_BYTE:
        case hkTypeManager::SUB_TYPE_INT:
        {
            const char* blockName = type->isByte() ? "byte" : "int";
            return _parseIntArray(blockName, arr);
        }
        case hkTypeManager::SUB_TYPE_REAL:
        {
            return _parseRealArray("real", arr);
        }
        case hkTypeManager::SUB_TYPE_TUPLE:
        {
            if (type->isVec())
            {
                const int numReals = type->getTupleSize();
                hkInplaceArray<hkReal, 16> r;
                r.setSize(numReals);

                for (int i = 0; i < numElems; i++)
                {
                    _skipWhiteSpace();
                    if (_parseRealVector(r.begin(), numReals) != HK_SUCCESS)
                    {
                        return HK_FAILURE;
                    }
                    arr[i].setVec(r.begin(), numReals);
                }
                break;
            }

            break;
        }
        case hkTypeManager::SUB_TYPE_CSTRING:
        {
            for (int i = 0; i < numElems; ++i)
            {
                _skipWhiteSpace();
                const char* s;
                if (_parseString(s) != HK_SUCCESS)
                {
                    return HK_FAILURE;
                }
                arr[i] = s;
            }
            break;
        }
        case hkTypeManager::SUB_TYPE_CLASS:
        {
            for (int i = 0; i < numElems; ++i)
            {
                _skipWhiteSpace();

                {
                    hkDataObject obj = arr[i].asObject();

                    m_tmpObjects.pushBack(obj);

                    hkResult res = _parseObject(obj);
                    if (res != HK_SUCCESS)
                    {
                        return res;
                    }
                }
            }
            break;
        }
        case hkTypeManager::SUB_TYPE_POINTER:
        {
            for (int i = 0; i < numElems; ++i)
            {
                hkDataArray::Value value = arr[i];
                hkResult res = _parseObjectReference(value);   // Q14: named local colors return slot into [rbp+0x7f]
            }
            break;
        }
        default:
        {
            return HK_FAILURE;
        }
    }

    _skipWhiteSpace();
    return HK_SUCCESS;
}

}
}   // namespace f4m_1417ee780
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
