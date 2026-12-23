// src/f4staging/f4blk_1417e0000_f_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1417ef040
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1417ef040 {
// src: Havok 2013.2 Common/Serialize/Tagfile/Xml/hkXmlTagfileReader.cpp + PC_PDB_2019 0x1417ef040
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
template<> class hkStringMap<int, hkContainerHeapAllocator>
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
    struct Type;
};

// src: Havok 2013.2 Common/Serialize/Data/hkDataObjectDeclarations.h
class hkDataObject;
class hkDataClass;
class hkDataWorld;
class hkDataObjectImpl;
class hkDataArrayImpl;
class hkDataClassImpl;

struct _hkDataObject_MemberHandle;
typedef const _hkDataObject_MemberHandle* hkDataObject_MemberHandle;
typedef int hkDataObject_Iterator;
typedef hkTypeManager::Type* hkDataObject_Type;

class hkDataObject_Value;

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

// src: Havok 2013.2 Common/Serialize/Data/hkDataObjectImpl.h
class hkDataRefCounted
{
public:
    virtual ~hkDataRefCounted();
    mutable hkUint16 m_memSize;
    mutable hkInt16 m_externalCount;
    mutable hkInt32 m_count;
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

    inline Value operator[](const char* name) { return m_impl->accessByName(name); }
    inline hkDataObjectImpl* getImplementation() { return m_impl; }

private:
    hkDataObjectImpl* m_impl;
};

namespace
{

struct Reader
{
    typedef hkXmlStreamParser::Token Token;

protected:
    void _pushBlock();
    hkResult _popBlock();
    const char* _getAttribute(const char* key);
    Token _skipWhiteSpace();
    hkResult _parseMemberValue(const hkDataClass::MemberInfo& minfo, hkDataObject::Value& valueOut);
    hkResult _parseObject(hkDataObject& obj);

    hkXmlStreamParser m_parser;
};

// src: Havok 2013.2 Common/Serialize/Tagfile/Xml/hkXmlTagfileReader.cpp:1042 + PC_PDB_2019 0x1417ef040
hkResult Reader::_parseObject(hkDataObject& obj)
{
    _pushBlock();

    hkDataClass klass(const_cast<hkDataClassImpl*>(obj.getImplementation()->getClass()));

    Token tok = m_parser.advance();
    while (true)
    {
        tok = _skipWhiteSpace();

        if (tok != hkXmlStreamParser::TOKEN_BLOCK_START)
        {
            break;
        }

        const char* memberName = _getAttribute("name");
        if (!memberName)
        {
            return HK_FAILURE;
        }

        int memberIndex = klass.getMemberIndexByName(memberName);
        if (memberIndex < 0)
        {
            return HK_FAILURE;
        }

        hkDataClass::MemberInfo memberInfo;
        klass.getMemberInfo(memberIndex, memberInfo);

        hkDataObject::Value value = obj[memberInfo.m_name];
        hkResult res = _parseMemberValue(memberInfo, value);
        if (res != HK_SUCCESS)
        {
            return res;
        }
    }

    if (_popBlock() != HK_SUCCESS)
    {
        return HK_FAILURE;
    }
    return HK_SUCCESS;
}

}
}   // namespace f4m_1417ef040
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
