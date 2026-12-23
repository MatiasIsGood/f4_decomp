// src/f4staging/f4blk_141ac0000_6_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141ac64b0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141ac64b0 {
// src: Havok 2013.2.0 Common/Base/Reflection/TypeTree/hkTrackerTypeTreeParser.cpp:14-172 + PC_PDB_2019 0x141ac64b0
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS
#endif

// src: Havok 2013.2.0 Common/Base/Container/SubString/hkSubString.h:18 + hkSubString.inl:16-54
struct hkSubString
{
	__forceinline explicit hkSubString(const char* start, const char* end) : m_start(start), m_end(end) {}
	__forceinline hkSubString(const hkSubString& rhs) : m_start(rhs.m_start), m_end(rhs.m_end) {}
	__forceinline hkSubString() : m_start(0), m_end(0) {}
	__forceinline void operator=(const hkSubString& rhs) { m_start = rhs.m_start; m_end = rhs.m_end; }

	hkBool operator==(const char* rhs) const;

	const char* m_start;   // 0x0
	const char* m_end;     // 0x8
};

// src: Havok 2013.2.0 Common/Base/Reflection/TypeTree/hkTrackerTypeTreeNode.h:14
class hkTrackerTypeTreeNode
{
public:
	enum Type
	{
		TYPE_UNKNOWN,
		TYPE_POINTER,
		TYPE_REFERENCE,
		TYPE_CLASS_TEMPLATE,
		TYPE_INT8,
		TYPE_INT16,
		TYPE_INT32,
		TYPE_INT64,
		TYPE_UINT8,
		TYPE_UINT16,
		TYPE_UINT32,
		TYPE_UINT64,
		TYPE_FLOAT32,
		TYPE_FLOAT64,
		TYPE_BOOL,
		TYPE_VOID,
		TYPE_NAMED,
		TYPE_ENUM,
		TYPE_CLASS,
		TYPE_ARRAY,
		TYPE_INT_VALUE,
		TYPE_END
	};
};

// src: Havok 2013.2.0 Common/Base/Reflection/TypeTree/hkTrackerTypeTreeParser.h:28
class hkTrackerTypeTreeParser
{
public:
	typedef hkTrackerTypeTreeNode::Type Type;

protected:
	enum TokenType
	{
		TOKEN_REFERENCE,
		TOKEN_POINTER,
		TOKEN_IDENTIFIER,
		TOKEN_CLASS,
		TOKEN_ENUM,
		TOKEN_BUILT_IN,
		TOKEN_UNSIGNED,
		TOKEN_SIGNED,
		TOKEN_LT,
		TOKEN_GT,
		TOKEN_COMMA,
		TOKEN_TERMINATOR,
		TOKEN_OPEN_SQUARE,
		TOKEN_CLOSE_SQUARE,
		TOKEN_INT_VALUE
	};

	struct Token
	{
		TokenType m_token;                         // 0x0
		hkTrackerTypeTreeNode::Type m_builtInType; // 0x4
		hkSubString m_string;                      // 0x8
	};

	struct TokenContainer
	{
		void addToken(TokenType tokenType, const hkSubString& string = hkSubString(), hkTrackerTypeTreeNode::Type builtInType = hkTrackerTypeTreeNode::TYPE_UNKNOWN)
		{
			Token& token = m_tokens[m_numTokens++];
			token.m_token = tokenType;
			token.m_string = string;
			token.m_builtInType = builtInType;
		}

		enum { MAX_TOKENS = 64 };

		int m_numTokens;                 // 0x0
		Token m_tokens[MAX_TOKENS];      // 0x8
	};

	static hkBool __cdecl _parseTokens(const hkSubString& str, TokenContainer& container);
	__forceinline static hkBool __cdecl _isLetter(char c)
	{
		return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z');
	}
	__forceinline static hkBool __cdecl _isDigit(char c)
	{
		return (c >= '0' && c <= '9');
	}
	static hkTrackerTypeTreeNode::Type __cdecl _calcBuiltInType(const hkSubString& subString);
};

// src: Havok 2013.2.0 Common/Base/Reflection/TypeTree/hkTrackerTypeTreeParser.cpp:14-172
hkBool __cdecl hkTrackerTypeTreeParser::_parseTokens(const hkSubString& str, TokenContainer& container)
{
	const char* cur = str.m_start;
	const char* end = str.m_end;

	while (cur < end)
	{
		const char c = *cur++;
		switch (c)
		{
			case '[':
			{
				container.addToken(TOKEN_OPEN_SQUARE);
				break;
			}
			case ']':
			{
				container.addToken(TOKEN_CLOSE_SQUARE);
				break;
			}
			case ',':
			{
				container.addToken(TOKEN_COMMA);
				break;
			}
			case '<':
			{
				container.addToken(TOKEN_LT);
				break;
			}
			case '>':
			{
				container.addToken(TOKEN_GT);
				break;
			}
			case '*':
			{
				container.addToken(TOKEN_POINTER);
				break;
			}
			case '&':
			{
				container.addToken(TOKEN_REFERENCE);
				break;
			}
			case ' ':
			{
				break;
			}
			case '(':
			{
				// a function or method pointer: skip to the matching ')'
				hkUint8 counter = 1;
				while (cur < end && counter != 0)
				{
					if (*cur == '(')
					{
						++counter;
					}
					else if (*cur == ')')
					{
						--counter;
					}
					++cur;
				}
				break;
			}
			default:
			{
				if (c == '-' || _isDigit(c))
				{
					const char* start = cur - 1;
					while (cur < end && _isDigit(*cur)) cur++;

					container.addToken(TOKEN_INT_VALUE, hkSubString(start, cur));
					break;
				}

				if (c == '`')
				{
					// `anonymous namespace' opens with a backtick and closes with a single quote
					while (cur < end && (*cur) != '\'') { cur++; }
					if (cur[0] == '\'')
						cur++;
					break;
				}

				if (_isLetter(c) || c == '_' || c == ':')
				{
					const char* start = cur - 1;
					while (cur < end &&
						(_isLetter(*cur) || _isDigit(*cur) || *cur == ':' || *cur == '_'))
					{
						cur++;
					}

					// strip a leading ::
					if ((cur - start) > 2 && start[0] == ':' && start[1] == ':')
					{
						start += 2;
					}

					hkSubString ident(start, cur);

					if (ident == "const")
					{
						break;
					}
					if (ident == "restrict")
					{
						break;
					}
					if (ident == "enum")
					{
						container.addToken(TOKEN_ENUM, ident);
						break;
					}
					if (ident == "struct" || ident == "class")
					{
						container.addToken(TOKEN_CLASS, ident);
						break;
					}
					if (ident == "unsigned")
					{
						container.addToken(TOKEN_UNSIGNED);
						break;
					}
					if (ident == "signed")
					{
						container.addToken(TOKEN_SIGNED);
						break;
					}

					Type builtInType = _calcBuiltInType(ident);
					if (builtInType != hkTrackerTypeTreeNode::TYPE_UNKNOWN)
					{
						container.addToken(TOKEN_BUILT_IN, ident, builtInType);
						break;
					}
					container.addToken(TOKEN_IDENTIFIER, ident);
					break;
				}

				// unknown character
				return false;
			}
		}
	}

	container.addToken(TOKEN_TERMINATOR);
	return true;
}
}   // namespace f4m_141ac64b0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
