// src/f4staging/f4blk_141940000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1419445b0
namespace f4m_1419445b0 {
struct PointerArray_1419445b0 {
    void** data;         
    uint32_t unk08;      
    uint32_t unk0c;      
};

struct Object_1419445b0 {
    uint32_t unk00;      
    uint32_t unk04;      
    uint32_t unk08;      
    uint32_t unk0c;      
    uint32_t unk10;      
    uint32_t unk14;      
    uint32_t unk18;      
    uint32_t capacityBits; 
};

extern uint32_t DAT_14382a4d0;

void FUN_1414d7200(void* lockBase, PointerArray_1419445b0* array, uint32_t allocatorTag);

void FUN_1419445b0(Object_1419445b0* owner, void* value)
{
    PointerArray_1419445b0* array = (PointerArray_1419445b0*)&owner->unk10;

    if (array->unk08 == (owner->capacityBits & 0x3fffffff))
        FUN_1414d7200(&DAT_14382a4d0, array, 8);

    array->data[(int64_t)(int32_t)array->unk08] = value;
    array->unk08++;
}
}   // namespace f4m_1419445b0

// @f4 0x1419449f0
namespace f4m_1419449f0 {
struct hkResult
{
    hkResult(int e = 0) throw() : m_enum(e) {}
    int m_enum;
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void Slot1();
    virtual void Slot2();
    int memSizeAndRefs;
    int pad;
};

class hkStreamReader : public hkReferencedObject
{
public:
};

class hkStringPtr
{
public:
    void printf(const char* fmt, ...) throw();
    const char* m_stringAndFlag;
};

template <class T> struct hkRefPtr { T* m_pntr; };
template <class T> struct hkTree { void* m_root; };

class hkXmlParser : public hkReferencedObject
{
public:
    struct Node
    {
        char pad00[0x10];
        int m_type;     // 0x10
    };

    hkResult parse(hkTree<hkRefPtr<Node> >& tree, hkStreamReader* reader);

    virtual void Slot3();
    virtual hkResult nextNode(Node*& node);
    virtual void Slot5();
    virtual hkResult parseNode(Node* node, hkTree<hkRefPtr<Node> >& tree, hkStreamReader* reader);

    char pad10[0x20 - 0x10];
    hkStringPtr m_lastError;    // 0x20
};

// src: PC_PDB_2019 0x1419449f0
hkResult hkXmlParser::parse(hkTree<hkRefPtr<Node> >& tree, hkStreamReader* reader)
{
    Node* n;
    if (nextNode(n).m_enum != 0)
        return hkResult(1);
    if (!n)
        return hkResult(0);
    if (n->m_type != 1)
    {
        m_lastError.printf("Document does not start with an element.");
        return hkResult(1);
    }
    return parseNode(n, tree, reader);
}
}   // namespace f4m_1419449f0

// @f4 0x141944a90
namespace f4m_141944a90 {
// hkXmlParser.h
class hkXmlParser
{
	public:
			/// Replace xml entities with their ascii equivalents.
		static int translateEntities(char* dst, const char* src);
};

// src: PC_PDB_2019 0x141944a90
int hkXmlParser::translateEntities(char* dst, const char* src)
{
	char* d = dst;
	// Q14: a separate read cursor; the game re-reads the source char each pass.
	const char* s = src;
	while( *s )
	{
		char c = *s++;
		if( c == '&' )
		{
			const char* start = s;
			while( *s != ';' )
			{
				if( *s == 0 )
				{
					return -1;
				}
				s++;
			}
			s++;
			if( *start == '#' )
			{
				int len = int(s - start) - 2;
				if( len >= 10 )
				{
					return -1;
				}
				char buf[16];
				hkString::strNcpy(buf, start + 1, len);
				buf[len] = 0;
				*d++ = char(hkString::atoi(buf));
			}
			else
			{
				const char* entities[] = { "<lt", ">gt", "&amp", "\"quot", "'apos", 0 };
				int i;
				for( i = 0; entities[i]; ++i )
				{
					char ch = entities[i][0];
					const char* name = entities[i] + 1;
					if( hkString::strNcmp(start, name, hkString::strLen(name)) == 0 )
					{
						*d++ = ch;
						break;
					}
				}
				if( entities[i] == 0 )
				{
					return -1;
				}
			}
		}
		else
		{
			*d++ = c;
		}
	}
	*d = 0;
	return int(d - dst);
}
}   // namespace f4m_141944a90

// @f4 0x141944c40
namespace f4m_141944c40 {
class hkXmlParser
{
	public:
			/// Replace "spaceChars" with a single space then remove duplicate whitespace.
		static int canonicalize(char* dst, const char* src, const char* spaceChars);
};

static inline bool isSpaceChar(char c, const char* spaceChars)
{
	switch( c )
	{
		case ' ':
		case '\t':
		case '\n':
		case '\r':
			return true;
	}
	const char* s = spaceChars;
	if( s )
	{
		while( *s )
		{
			if( c == *s++ )
			{
				return true;
			}
		}
	}
	return false;
}

// src: PC_PDB_2019 0x141944c40
int hkXmlParser::canonicalize(char* dst, const char* src, const char* spaceChars)
{
	char* d = dst;
	hkBool lastWasSpace = true;
	for( int i = 0; src[i]; )
	{
		char c = src[i++];
		if( isSpaceChar(c, spaceChars) )
		{
			if( lastWasSpace )
			{
				continue;
			}
			*d = ' ';
			lastWasSpace = true;
		}
		else
		{
			lastWasSpace = false;
			*d = c;
		}
		d++;
	}
	if( d != dst && lastWasSpace )
	{
		d[-1] = 0;
		return int(d - dst);
	}
	*d = 0;
	return int(d - dst);
}
}   // namespace f4m_141944c40

// @f4 0x141944d50
namespace f4m_141944d50 {
// src: PC_PDB_2019 0x141944d50
const char* eatWhite(const char* p)
{
    while (*p == ' ' || *p == '\t' || *p == '\n' || *p == '\r')
        ++p;
    return p;
}
}   // namespace f4m_141944d50
