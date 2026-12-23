// src/f4staging/f4blk_1419e0000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <windows.h>

// @f4 0x1419ec040
namespace f4m_1419ec040 {
// _handleError reports a lexical error token to the caller.
int FUN_1419ec040(char const* desc) {
    return 12;
}
}   // namespace f4m_1419ec040

// @f4 0x1419ec050
namespace f4m_1419ec050 {
// Havok 2014.1 hkParserBuffer.h
class hkParserBuffer : public hkReferencedObject
{
	public:

		__forceinline char nextChar()
		{
			if (m_pos >= m_buffer.end())
			{
				// Try reading
				read(MIN_READ_SIZE);
				if (m_pos >= m_buffer.end())
				{
					return 0;
				}
			}
			return *m_pos++;
		}

		inline char getChar();

		int read(int size);

	protected:

		enum { MIN_READ_SIZE = 256 };

		int m_bufferStart;
		int m_lexemeStart;
		char* m_pos;
		hkArray<char> m_buffer;
};

// Havok 2014.1 hkParserBuffer.inl
inline char hkParserBuffer::getChar()
{
	char c = *m_pos;
	if (c == 0)
	{
		read(MIN_READ_SIZE);
		c = *m_pos;
	}
	return c;
}

// Havok 2014.1 hkXmlLexAnalyzer.h
class hkXmlLexAnalyzer : public hkReferencedObject
{
	public:

		enum Token
		{
			TOKEN_START_BLOCK = 0,
			TOKEN_START_QBLOCK,
			TOKEN_TEXT,
			TOKEN_WHITESPACE,
			TOKEN_COMMENT,
			TOKEN_EOF,
			TOKEN_END_BLOCK,
			TOKEN_END_QBLOCK,
			TOKEN_IDENTIFIER,
			TOKEN_EQUALS,
			TOKEN_QUOTED_STRING,
			TOKEN_SLASH,
			TOKEN_ERROR,
			TOKEN_COUNT_OF,
		};

		__forceinline static hkBool __cdecl isLetter(char c) { return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z'); }
		__forceinline static hkBool __cdecl isDigit(char c) { return c >= '0' && c <= '9'; }
		__forceinline static hkBool __cdecl isAlphaNumeric(char c) { return isLetter(c) || isDigit(c); }

	protected:

		Token _lexIdentifier();

		hkParserBuffer m_buffer;
		int m_state;
};

// src: PC_PDB_2019 0x1419ec050
hkXmlLexAnalyzer::Token hkXmlLexAnalyzer::_lexIdentifier()
{
	for (;;)
	{
		const char c = m_buffer.getChar();
		if (isAlphaNumeric(c) || c == '_' || c == ':')
		{
			m_buffer.nextChar();
		}
		else
		{
			return TOKEN_IDENTIFIER;
		}
	}
}
}   // namespace f4m_1419ec050

// @f4 0x1419ec0e0
namespace f4m_1419ec0e0 {
// Havok 2014.1 hkParserBuffer.h
class hkParserBuffer : public hkReferencedObject
{
	public:

		__forceinline char nextChar()
		{
			if (m_pos >= m_buffer.end())
			{
				// Try reading
				read(MIN_READ_SIZE);
				if (m_pos >= m_buffer.end())
				{
					return 0;
				}
			}
			return *m_pos++;
		}

		inline char getChar();

		int read(int size);

	protected:

		enum { MIN_READ_SIZE = 256 };

		int m_bufferStart;
		int m_lexemeStart;
		char* m_pos;
		hkArray<char> m_buffer;
};

// Havok 2014.1 hkParserBuffer.inl
inline char hkParserBuffer::getChar()
{
	char c = *m_pos;
	if (c == 0)
	{
		read(MIN_READ_SIZE);
		c = *m_pos;
	}
	return c;
}

// Havok 2014.1 hkXmlLexAnalyzer.h
class hkXmlLexAnalyzer : public hkReferencedObject
{
	public:

		enum Token
		{
			TOKEN_START_BLOCK = 0,
			TOKEN_START_QBLOCK,
			TOKEN_TEXT,
			TOKEN_WHITESPACE,
			TOKEN_COMMENT,
			TOKEN_EOF,
			TOKEN_END_BLOCK,
			TOKEN_END_QBLOCK,
			TOKEN_IDENTIFIER,
			TOKEN_EQUALS,
			TOKEN_QUOTED_STRING,
			TOKEN_SLASH,
			TOKEN_ERROR,
			TOKEN_COUNT_OF,
		};

		__forceinline static hkBool __cdecl isLetter(char c) { return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z'); }
		__forceinline static hkBool __cdecl isDigit(char c) { return c >= '0' && c <= '9'; }
		__forceinline static hkBool __cdecl isAlphaNumeric(char c) { return isLetter(c) || isDigit(c); }

	protected:

		Token _lexWhiteSpace();

		hkParserBuffer m_buffer;
		int m_state;
};

// src: PC_PDB_2019 0x1419ec0e0
hkXmlLexAnalyzer::Token hkXmlLexAnalyzer::_lexWhiteSpace()
{
	for (;;)
	{
		const char c = m_buffer.getChar();
		if (c == ' ' || c == '\t' || c == '\n' || c == '\r')
		{
			m_buffer.nextChar();
		}
		else
		{
			return TOKEN_WHITESPACE;
		}
	}
}
}   // namespace f4m_1419ec0e0

// @f4 0x1419ec170
namespace f4m_1419ec170 {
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

void FUN_1419ec170(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_1419ec170

// @f4 0x1419ec1c0
namespace f4m_1419ec1c0 {
void FUN_1419419e0(void* self);

extern char DAT_142c4a7c0;
extern DWORD DAT_145b02960;

struct Allocator_1419ec1c0 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10(void* ptr, uint32_t size);
};

struct TlsBlock_1419ec1c0 {
    char pad00[0x58];
    Allocator_1419ec1c0* allocator;
};

struct Object_1419ec1c0 {
    void* vtable;
    char pad08[0x2];
    uint16_t size0a;
};

Object_1419ec1c0* FUN_1419ec1c0(Object_1419ec1c0* self, int flags)
{
    FUN_1419419e0((char*)self + 0x10);
    self->vtable = &DAT_142c4a7c0;

    if (flags & 1)
    {
        uint32_t size = 0x58;
        if (self->size0a != 0xffff)
            size = self->size0a;

        TlsBlock_1419ec1c0* tls = (TlsBlock_1419ec1c0*)TlsGetValue(DAT_145b02960);
        Allocator_1419ec1c0* allocator = tls->allocator;
        allocator->unk10(self, size);
    }

    return self;
}
}   // namespace f4m_1419ec1c0

// @f4 0x1419ec240
namespace f4m_1419ec240 {
extern void FUN_141941c00(uint64_t, uint64_t);

char FUN_1419ec240(int64_t argument1)
{
  char value1;

  value1 = **(char **)(argument1 + 0x18);
  if (value1 == '\0') {
    FUN_141941c00((uint64_t)(argument1), (uint64_t)(0x100));
    value1 = **(char **)(argument1 + 0x18);
  }
  return value1;
}
}   // namespace f4m_1419ec240

// @f4 0x1419ec2c0
namespace f4m_1419ec2c0 {
struct Reader_1419ec2c0 {
    uint8_t unk00[0x18];
    const uint8_t* cursor;   
    uint8_t* base;           
    int32_t length;          
};

void FUN_141941c00(Reader_1419ec2c0* reader, int32_t count);

uint8_t FUN_1419ec2c0(Reader_1419ec2c0* reader)
{
    if (reader->cursor >= reader->base + reader->length)
    {
        FUN_141941c00(reader, 0x100);
        if (reader->cursor >= reader->base + reader->length)
            return 0;
    }

    uint8_t value = *reader->cursor;
    reader->cursor++;
    return value;
}
}   // namespace f4m_1419ec2c0

// @f4 0x1419ec330
namespace f4m_1419ec330 {
static __forceinline void projectTriangle(const hkVector4f (&triangle)[3],
    const hkVector4f& d0, const hkVector4f& d1, const hkVector4f& d2, const hkVector4f& d3,
    hkVector4f& minimum, hkVector4f& maximum) {
    hkVector4f p0,p1,p2;
    hkVector4fUtil::dot3_1vs4(triangle[0],d0,d1,d2,d3,p0);
    hkVector4fUtil::dot3_1vs4(triangle[1],d0,d1,d2,d3,p1);
    hkVector4fUtil::dot3_1vs4(triangle[2],d0,d1,d2,d3,p2);
    minimum.setMin(p0,p1);
    maximum.setMax(p0,p1);
    minimum.setMin(minimum,p2);
    maximum.setMax(maximum,p2);
}

static __forceinline void updateIntersection(const hkVector4f (&triangleA)[3],const hkVector4f (&triangleB)[3],
    const hkVector4f& d0,const hkVector4f& d1,const hkVector4f& d2,const hkVector4f& d3,hkVector4fComparison& cmp) {
    hkAabb a,b;
    projectTriangle(triangleA,d0,d1,d2,d3,a.m_min,a.m_max);
    projectTriangle(triangleB,d0,d1,d2,d3,b.m_min,b.m_max);
    hkVector4fComparison both;
    both.setAnd(a.m_min.lessEqual(b.m_max),b.m_min.lessEqual(a.m_max));
    cmp.setAnd(cmp,both);
}

unsigned int FUN_1419ec330(const hkVector4f (&triangleA)[3],const hkVector4f (&triangleB)[3]) {
    hkVector4f vAB,vBC,vCA,vDE,vEF,vFD;
    vAB.setSub(triangleA[1],triangleA[0]);
    vBC.setSub(triangleA[2],triangleA[1]);
    vCA.setSub(triangleA[0],triangleA[2]);
    vDE.setSub(triangleB[1],triangleB[0]);
    vEF.setSub(triangleB[2],triangleB[1]);
    vFD.setSub(triangleB[0],triangleB[2]);
    hkVector4fComparison cmp;
    cmp.set<hkVector4ComparisonMask::MASK_XYZW>();
    hkVector4f d0,d1,d2,d3;
    hkVector4fUtil::cross_4vs1(vAB,vBC,vCA,vFD,vDE,d0,d1,d2,d3);
    updateIntersection(triangleA,triangleB,d0,d1,d2,d3,cmp);
    hkVector4fUtil::cross_3vs1(vAB,vBC,vCA,vEF,d0,d1,d2);
    d3.setSub(triangleA[0],triangleB[0]);
    updateIntersection(triangleA,triangleB,d0,d1,d2,d3,cmp);
    hkVector4fUtil::cross_3vs1(vAB,vBC,vCA,vFD,d0,d1,d2);
    d3.setSub(triangleA[0],triangleB[1]);
    updateIntersection(triangleA,triangleB,d0,d1,d2,d3,cmp);
    d0.setCross(vCA,vAB);
    d1.setSub(triangleA[0],triangleB[2]);
    d2.setSub(triangleA[1],triangleB[0]);
    d3.setSub(triangleA[1],triangleB[1]);
    updateIntersection(triangleA,triangleB,d0,d1,d2,d3,cmp);
    d0.setSub(triangleA[1],triangleB[2]);
    d1.setSub(triangleA[2],triangleB[0]);
    d2.setSub(triangleA[2],triangleB[1]);
    d3.setSub(triangleA[2],triangleB[2]);
    updateIntersection(triangleA,triangleB,d0,d1,d2,d3,cmp);
    return cmp.allAreSet();
}
}   // namespace f4m_1419ec330

// @f4 0x1419ecff0
namespace f4m_1419ecff0 {
struct TriangleSpan {
  hkVector4f min, max;
  __forceinline TriangleSpan(const hkVector4f &d0, const hkVector4f &d1,
                             const hkVector4f &d2, const hkVector4f &d3,
                             const hkVector4f *tri) {
    hkVector4f a, b, c;
    hkVector4fUtil::dot3_1vs4(tri[0], d0, d1, d2, d3, a);
    hkVector4fUtil::dot3_1vs4(tri[1], d0, d1, d2, d3, b);
    hkVector4fUtil::dot3_1vs4(tri[2], d0, d1, d2, d3, c);
    min.setMin(a, b);
    max.setMax(a, b);
    min.setMin(min, c);
    max.setMax(max, c);
  }
  hkVector4fComparison intersect(const TriangleSpan &b) const {
    hkVector4fComparison cmp;
    cmp.setAnd(min.lessEqual(b.max), b.min.lessEqual(max));
    return cmp;
  }
};
// src: PC_PDB_2019 0x1419ecff0
void updateIntersection(const hkVector4f &d0, const hkVector4f &d1,
                        const hkVector4f &d2, const hkVector4f &d3,
                        const hkVector4f *triA, const hkVector4f *triB,
                        hkVector4fComparison &cmpInOut) {
  TriangleSpan spanA(d0, d1, d2, d3, triA), spanB(d0, d1, d2, d3, triB);
  cmpInOut.setAnd(cmpInOut, spanA.intersect(spanB));
}
}   // namespace f4m_1419ecff0
