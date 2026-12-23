// src/f4staging/f4blk_141490000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <sstream>
#include <assert.h>
#include <stdlib.h>
#include <string>
#include <map>

// @f4 0x141490160
namespace f4m_141490160 {
// src: PC_PDB_2019 0x141490160

namespace Json
{
	enum ValueType
	{
		nullValue = 0,
		intValue,
		uintValue,
		realValue,
		stringValue,
		booleanValue,
		arrayValue,
		objectValue
	};

	class Value
	{
	public:
		union ValueHolder
		{
			__int64 int_;
			unsigned __int64 uint_;
			double real_;
			bool bool_;
			char* string_;
			void* map_;
		};

		bool asBool() const;

	private:
		struct CommentInfo;

		ValueHolder value_;
		ValueType type_ : 8;
		unsigned int allocated_ : 1;
		CommentInfo* comments_;
		unsigned __int64 start_;
		unsigned __int64 limit_;
	};

	bool Value::asBool() const
	{
		switch (type_) {
		case booleanValue:
			return value_.bool_;
		case nullValue:
			return false;
		case intValue:
			return value_.int_ ? true : false;
		case uintValue:
			return value_.uint_ ? true : false;
		case realValue:
			return value_.real_ ? true : false;
		default:
			break;
		}
		std::ostringstream oss;
		oss << "Value is not convertible to bool.";
		_wassert(L"false && oss.str().c_str()", L"src\\lib_json\\jsoncpp.cpp", 3203);
		abort();
	}
}
}   // namespace f4m_141490160

// @f4 0x141490280
namespace f4m_141490280 {
// src: PC_PDB_2019 0x141490280

namespace Json
{
	enum ValueType
	{
		nullValue = 0,
		intValue,
		uintValue,
		realValue,
		stringValue,
		booleanValue,
		arrayValue,
		objectValue
	};

	class Value
	{
	public:
		union ValueHolder
		{
			__int64 int_;
			unsigned __int64 uint_;
			double real_;
			bool bool_;
			char* string_;
			void* map_;
		};

		const char* asCString() const;

	private:
		struct CommentInfo;

		ValueHolder value_;
		ValueType type_ : 8;
		unsigned int allocated_ : 1;
		CommentInfo* comments_;
		unsigned __int64 start_;
		unsigned __int64 limit_;
	};

	static inline void decodePrefixedString(bool abIsPrefixed, const char* apPrefixed, unsigned int* apLength, const char** apValue)
	{
		if (!abIsPrefixed) {
			*apLength = static_cast<unsigned int>(strlen(apPrefixed));
			*apValue = apPrefixed;
		} else {
			*apLength = *reinterpret_cast<const unsigned int*>(apPrefixed);
			*apValue = apPrefixed + sizeof(unsigned int);
		}
	}

	const char* Value::asCString() const
	{
		if (!(type_ == stringValue)) {
			std::ostringstream oss;
			oss << "in Json::Value::asCString(): requires stringValue";
			_wassert(L"false && oss.str().c_str()", L"src\\lib_json\\jsoncpp.cpp", 2987);
			abort();
		}
		if (value_.string_ == 0) {
			return 0;
		}
		unsigned int uiLength;
		const char* pValue;
		decodePrefixedString(allocated_ != 0, value_.string_, &uiLength, &pValue);
		return pValue;
	}
}
}   // namespace f4m_141490280

// @f4 0x141490370
namespace f4m_141490370 {
// src: PC_PDB_2019 0x141490370

namespace Json
{
	enum ValueType
	{
		nullValue = 0,
		intValue,
		uintValue,
		realValue,
		stringValue,
		booleanValue,
		arrayValue,
		objectValue
	};

	class Value
	{
	public:
		union ValueHolder
		{
			__int64 int_;
			unsigned __int64 uint_;
			double real_;
			bool bool_;
			char* string_;
			void* map_;
		};

		double asDouble() const;

	private:
		struct CommentInfo;

		ValueHolder value_;
		ValueType type_ : 8;
		unsigned int allocated_ : 1;
		CommentInfo* comments_;
		unsigned __int64 start_;
		unsigned __int64 limit_;
	};

	double Value::asDouble() const
	{
		switch (type_) {
		case nullValue:
			return 0.0;
		case intValue:
			return static_cast<double>(value_.int_);
		case uintValue:
			return static_cast<double>(value_.uint_);
		case realValue:
			return value_.real_;
		case booleanValue:
			return value_.bool_ ? 1.0 : 0.0;
		default:
			break;
		}
		std::ostringstream oss;
		oss << "Value is not convertible to double.";
		_wassert(L"false && oss.str().c_str()", L"src\\lib_json\\jsoncpp.cpp", 3163);
		abort();
	}
}
}   // namespace f4m_141490370

// @f4 0x1414904a0
namespace f4m_1414904a0 {
// src: PC_PDB_2019 0x1414904a0

namespace Json
{
	enum ValueType
	{
		nullValue = 0,
		intValue,
		uintValue,
		realValue,
		stringValue,
		booleanValue,
		arrayValue,
		objectValue
	};

	class Value
	{
	public:
		union ValueHolder
		{
			__int64 int_;
			unsigned __int64 uint_;
			double real_;
			bool bool_;
			char* string_;
			void* map_;
		};

		float asFloat() const;

	private:
		struct CommentInfo;

		ValueHolder value_;
		ValueType type_ : 8;
		unsigned int allocated_ : 1;
		CommentInfo* comments_;
		unsigned __int64 start_;
		unsigned __int64 limit_;
	};

	float Value::asFloat() const
	{
		switch (type_) {
		case nullValue:
			return 0.0f;
		case intValue:
			return static_cast<float>(value_.int_);
		case uintValue:
			return static_cast<float>(value_.uint_);
		case realValue:
			return static_cast<float>(value_.real_);
		case booleanValue:
			return value_.bool_ ? 1.0f : 0.0f;
		default:
			break;
		}
		std::ostringstream oss;
		oss << "Value is not convertible to float.";
		_wassert(L"false && oss.str().c_str()", L"src\\lib_json\\jsoncpp.cpp", 3185);
		abort();
	}
}
}   // namespace f4m_1414904a0

// @f4 0x1414905d0
namespace f4m_1414905d0 {
// src: PC_PDB_2019 0x1414905d0

namespace Json
{
	enum ValueType
	{
		nullValue = 0,
		intValue,
		uintValue,
		realValue,
		stringValue,
		booleanValue,
		arrayValue,
		objectValue
	};

	class Value
	{
	public:
		union ValueHolder
		{
			__int64 int_;
			unsigned __int64 uint_;
			double real_;
			bool bool_;
			char* string_;
			void* map_;
		};

		__int64 asInt64() const;
		bool isInt64() const;

	private:
		struct CommentInfo;

		ValueHolder value_;
		ValueType type_ : 8;
		unsigned int allocated_ : 1;
		CommentInfo* comments_;
		unsigned __int64 start_;
		unsigned __int64 limit_;
	};

	static inline bool InRange(double adValue, __int64 aiMin, __int64 aiMax)
	{
		return adValue >= aiMin && adValue <= aiMax;
	}

	__int64 Value::asInt64() const
	{
		switch (type_) {
		case nullValue:
			return 0;
		case intValue:
			return value_.int_;
		case uintValue:
			if (!isInt64()) {
				std::ostringstream oss;
				oss << "LargestUInt out of Int64 range";
				_wassert(L"false && oss.str().c_str()", L"src\\lib_json\\jsoncpp.cpp", 3090);
				abort();
			}
			return static_cast<__int64>(value_.uint_);
		case realValue:
			if (!InRange(value_.real_, -9223372036854775807i64 - 1, 9223372036854775807i64)) {
				std::ostringstream oss;
				oss << "double out of Int64 range";
				_wassert(L"false && oss.str().c_str()", L"src\\lib_json\\jsoncpp.cpp", 3094);
				abort();
			}
			return static_cast<__int64>(value_.real_);
		case booleanValue:
			return value_.bool_ ? 1 : 0;
		default: {
			std::ostringstream oss;
			oss << "Value is not convertible to Int64.";
			_wassert(L"false && oss.str().c_str()", L"src\\lib_json\\jsoncpp.cpp", 3103);
			abort();
		}
		}
	}
}
}   // namespace f4m_1414905d0

// @f4 0x141490880
namespace f4m_141490880 {
// src: PC_PDB_2019 0x141490880

namespace Json
{
	enum ValueType
	{
		nullValue = 0,
		intValue,
		uintValue,
		realValue,
		stringValue,
		booleanValue,
		arrayValue,
		objectValue
	};

	class Value
	{
	public:
		union ValueHolder
		{
			__int64 int_;
			unsigned __int64 uint_;
			double real_;
			bool bool_;
			char* string_;
			void* map_;
		};

		int asInt() const;
		bool isInt() const;

	private:
		struct CommentInfo;

		ValueHolder value_;
		ValueType type_ : 8;
		unsigned int allocated_ : 1;
		CommentInfo* comments_;
		unsigned __int64 start_;
		unsigned __int64 limit_;
	};

	static inline bool InRange(double adValue, int aiMin, int aiMax)
	{
		return adValue >= aiMin && adValue <= aiMax;
	}

	int Value::asInt() const
	{
		switch (type_) {
		case nullValue:
			return 0;
		case intValue:
			if (!isInt()) {
				std::ostringstream oss;
				oss << "LargestInt out of Int range";
				_wassert(L"false && oss.str().c_str()", L"src\\lib_json\\jsoncpp.cpp", 3042);
				abort();
			}
			return static_cast<int>(value_.int_);
		case uintValue:
			if (!isInt()) {
				std::ostringstream oss;
				oss << "LargestUInt out of Int range";
				_wassert(L"false && oss.str().c_str()", L"src\\lib_json\\jsoncpp.cpp", 3045);
				abort();
			}
			return static_cast<int>(value_.uint_);
		case realValue:
			if (!InRange(value_.real_, -2147483647 - 1, 2147483647)) {
				std::ostringstream oss;
				oss << "double out of Int range";
				_wassert(L"false && oss.str().c_str()", L"src\\lib_json\\jsoncpp.cpp", 3049);
				abort();
			}
			return static_cast<int>(value_.real_);
		case booleanValue:
			return value_.bool_ ? 1 : 0;
		default: {
			std::ostringstream oss;
			oss << "Value is not convertible to Int.";
			_wassert(L"false && oss.str().c_str()", L"src\\lib_json\\jsoncpp.cpp", 3058);
			abort();
		}
		}
	}
}
}   // namespace f4m_141490880

// @f4 0x141490be0
namespace f4m_141490be0 {
// src: PC_PDB_2019 0x141490be0

namespace Json
{
	enum ValueType
	{
		nullValue = 0,
		intValue,
		uintValue,
		realValue,
		stringValue,
		booleanValue,
		arrayValue,
		objectValue
	};

	std::string valueToString(__int64 aValue);
	std::string valueToString(unsigned __int64 aValue);
	std::string valueToString(double aValue);

	class Value
	{
	public:
		union ValueHolder
		{
			__int64 int_;
			unsigned __int64 uint_;
			double real_;
			bool bool_;
			char* string_;
			void* map_;
		};

		std::string asString() const;

	private:
		struct CommentInfo;

		ValueHolder value_;
		ValueType type_ : 8;
		unsigned int allocated_ : 1;
		CommentInfo* comments_;
		unsigned __int64 start_;
		unsigned __int64 limit_;
	};

	static inline void decodePrefixedString(bool abIsPrefixed, const char* apPrefixed, unsigned int* apLength, const char** apValue)
	{
		if (!abIsPrefixed) {
			*apLength = static_cast<unsigned int>(strlen(apPrefixed));
			*apValue = apPrefixed;
		} else {
			*apLength = *reinterpret_cast<const unsigned int*>(apPrefixed);
			*apValue = apPrefixed + sizeof(unsigned int);
		}
	}

	std::string Value::asString() const
	{
		switch (type_) {
		case nullValue:
			return "";
		case stringValue: {
			if (value_.string_ == 0) {
				return "";
			}
			unsigned int uiLength;
			const char* pValue;
			decodePrefixedString(allocated_ != 0, value_.string_, &uiLength, &pValue);
			return std::string(pValue, uiLength);
		}
		case booleanValue:
			return value_.bool_ ? "true" : "false";
		case intValue:
			return valueToString(value_.int_);
		case uintValue:
			return valueToString(value_.uint_);
		case realValue:
			return valueToString(value_.real_);
		default: {
			std::ostringstream oss;
			oss << "Type is not convertible to string";
			_wassert(L"false && oss.str().c_str()", L"src\\lib_json\\jsoncpp.cpp", 3025);
			abort();
		}
		}
	}
}
}   // namespace f4m_141490be0

// @f4 0x141490db0
namespace f4m_141490db0 {
// src: PC_PDB_2019 0x141490db0
// src: jsoncpp 1.6.2 src/lib_json/json_value.cpp (Value::asUInt64)

extern wchar_t DAT_142db8898[];
extern wchar_t DAT_142db8db0[];
extern void (__cdecl* DAT_142c17b18)(const wchar_t*, const wchar_t*, unsigned int);

namespace Json {
enum ValueType { nullValue = 0, intValue, uintValue, realValue, stringValue, booleanValue, arrayValue, objectValue };

class Value {
public:
  typedef long long Int64;
  typedef unsigned long long UInt64;
  class CZString {
  public:
    bool operator<(const CZString& other) const;
  private:
    const char* cstr_;
    unsigned int index_;
  };
  typedef std::map<CZString, Value> ObjectValues;
  UInt64 asUInt64() const;
  bool isUInt64() const;
private:
  class CommentInfo {
  public:
    ~CommentInfo();
    char* comment_;
  };
  union ValueHolder {
    long long int_;
    unsigned long long uint_;
    double real_;
    bool bool_;
    char* string_;
    ObjectValues* map_;
  } value_;
  ValueType type_ : 8;
  unsigned int allocated_ : 1;
  CommentInfo* comments_;
  unsigned long long start_;
  unsigned long long limit_;
};

static const Value::UInt64 maxUInt64 = Value::UInt64(-1);

template <typename T, typename U>
static inline bool InRange(double d, T min, U max) {
  return d >= min && d <= max;
}

Value::UInt64 Value::asUInt64() const {
  switch (type_) {
  case intValue:
    if (!(isUInt64())) {
      std::ostringstream oss;
      oss << "LargestInt out of UInt64 range";
      DAT_142c17b18(DAT_142db8db0, DAT_142db8898, 3109);
      abort();
    }
    return UInt64(value_.int_);
  case uintValue:
    return UInt64(value_.uint_);
  case realValue:
    if (!(InRange(value_.real_, 0, maxUInt64))) {
      std::ostringstream oss;
      oss << "double out of UInt64 range";
      DAT_142c17b18(DAT_142db8db0, DAT_142db8898, 3115);
      abort();
    }
    return UInt64(value_.real_);
  case nullValue:
    return 0;
  case booleanValue:
    return value_.bool_ ? 1 : 0;
  default:
    break;
  }
  {
    std::ostringstream oss;
    oss << "Value is not convertible to UInt64.";
    DAT_142c17b18(DAT_142db8db0, DAT_142db8898, 3124);
    abort();
  }
}
}
}   // namespace f4m_141490db0
