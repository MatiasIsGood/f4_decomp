// src/f4staging/f4blk_1417f0000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1417fa130
namespace f4m_1417fa130 {
// Havok: the size in bytes of one class member under a target platform's layout rules.

// src: PC_PDB_2019 (class name)
class hkClass {
public:
    // src: PC_PDB_2019 0x1414ffa80
    int getObjectSize() const;
};

// src: PC_PDB_2019 (class name)
class hkClassMember {
public:
    // src: Havok SDK (enum hkClassMember::Type)
    enum Type {
        TYPE_VOID,
        TYPE_BOOL,
        TYPE_CHAR,
        TYPE_INT8,
        TYPE_UINT8,
        TYPE_INT16,
        TYPE_UINT16,
        TYPE_INT32,
        TYPE_UINT32,
        TYPE_INT64,
        TYPE_UINT64,
        TYPE_REAL,
        TYPE_VECTOR4,
        TYPE_QUATERNION,
        TYPE_MATRIX3,
        TYPE_ROTATION,
        TYPE_QSTRANSFORM,
        TYPE_MATRIX4,
        TYPE_TRANSFORM,
        TYPE_ZERO,
        TYPE_POINTER,
        TYPE_FUNCTIONPOINTER,
        TYPE_ARRAY,
        TYPE_INPLACEARRAY,
        TYPE_ENUM,
        TYPE_STRUCT,
        TYPE_SIMPLEARRAY,
        TYPE_HOMOGENEOUSARRAY,
        TYPE_VARIANT,
        TYPE_CSTRING,
        TYPE_ULONG,
        TYPE_FLAGS,
        TYPE_HALF,
        TYPE_STRINGPTR,
        TYPE_RELARRAY,
        TYPE_MAX
    };

    // src: PC_PDB_2019 0x1417c4730
    int getSizeInBytes() const;
    // src: PC_PDB_2019 0x1417c4ce0
    int getCstyleArraySize() const;

    // src: Havok SDK
    Type getSubType() const { return static_cast<Type>(m_subtype); }

    const char* m_name;     // src: Havok SDK
    const hkClass* m_class; // src: Havok SDK
    void* m_enum;           // src: Havok SDK
    uint8_t m_type;         // src: Havok SDK
    uint8_t m_subtype;      // src: Havok SDK
    int16_t m_cArraySize;   // src: Havok SDK
    uint16_t m_flags;       // src: Havok SDK
    uint16_t m_offset;      // src: Havok SDK
    const void* m_attributes;  // src: Havok SDK
};

// The struct class of a struct member (hkClassMember::getStructClass in the Havok SDK).
const hkClass& FUN_1417c4cb0(const hkClassMember* member);

// src: PC_PDB_2019 (class name)
class hkStructureLayout {
public:
    // src: Havok SDK
    struct LayoutRules {
        uint8_t m_bytesInPointer;
        uint8_t m_littleEndian;
        uint8_t m_reusePaddingOptimization;
        uint8_t m_emptyBaseClassOptimization;
    };
};

// src: PC_PDB_2019 (class name)
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();

    uint16_t m_memSizeAndFlags;  // src: Havok SDK
    int16_t m_referenceCount;    // src: Havok SDK
};

class hkStreamWriter;

// src: PC_PDB_2019 (class name)
class hkOstream : public hkReferencedObject {
public:
    // src: PC_PDB_2019 0x14174d030
    hkOstream& operator<<(const char* text);

    hkStreamWriter* m_writer;  // src: Havok SDK
};

// src: PC_PDB_2019 (class name)
class hkErrStream : public hkOstream {
public:
    // src: PC_PDB_2019 0x1416de070
    hkErrStream(void* buffer, int bufferSize);
    // src: PC_PDB_2019 0x1416de130
    virtual ~hkErrStream();
};

// src: PC_PDB_2019 (class name)
class hkError {
public:
    // src: PC_PDB_2019 0x1416de030
    static int messageError(int id, const char* description, const char* file, int line);
};

// src: a string in the executable ("structureLayout::getMemberSize()")
int getMemberSize(const hkClassMember& member, const hkStructureLayout::LayoutRules& rules, hkClassMember::Type type)
{
    int size = 0;
    switch (type) {
        case hkClassMember::TYPE_BOOL:
        case hkClassMember::TYPE_CHAR:
        case hkClassMember::TYPE_INT8:
        case hkClassMember::TYPE_UINT8:
        case hkClassMember::TYPE_INT16:
        case hkClassMember::TYPE_UINT16:
        case hkClassMember::TYPE_INT32:
        case hkClassMember::TYPE_UINT32:
        case hkClassMember::TYPE_INT64:
        case hkClassMember::TYPE_UINT64:
        case hkClassMember::TYPE_REAL:
        case hkClassMember::TYPE_VECTOR4:
        case hkClassMember::TYPE_QUATERNION:
        case hkClassMember::TYPE_MATRIX3:
        case hkClassMember::TYPE_ROTATION:
        case hkClassMember::TYPE_QSTRANSFORM:
        case hkClassMember::TYPE_MATRIX4:
        case hkClassMember::TYPE_TRANSFORM:
        case hkClassMember::TYPE_ENUM:
        case hkClassMember::TYPE_FLAGS:
        case hkClassMember::TYPE_HALF:
            size = member.getSizeInBytes();
            break;
        case hkClassMember::TYPE_POINTER:
        case hkClassMember::TYPE_FUNCTIONPOINTER:
        case hkClassMember::TYPE_CSTRING:
        case hkClassMember::TYPE_ULONG:
        case hkClassMember::TYPE_STRINGPTR:
            size = rules.m_bytesInPointer;
            size *= member.getCstyleArraySize() ? member.getCstyleArraySize() : 1;
            break;
        case hkClassMember::TYPE_VARIANT:
            size = 2 * rules.m_bytesInPointer;
            break;
        case hkClassMember::TYPE_RELARRAY:
            size = sizeof(int);
            break;
        case hkClassMember::TYPE_ARRAY:
            size = sizeof(int);
            // the capacity, then the pointer and size of a simple array
        case hkClassMember::TYPE_SIMPLEARRAY:
            size += rules.m_bytesInPointer + sizeof(int);
            break;
        case hkClassMember::TYPE_STRUCT:
            size = FUN_1417c4cb0(&member).getObjectSize();
            size *= member.getCstyleArraySize() ? member.getCstyleArraySize() : 1;
            break;
        case hkClassMember::TYPE_ZERO:
            size = getMemberSize(member, rules, member.getSubType());
            break;
        case hkClassMember::TYPE_HOMOGENEOUSARRAY:
            size = 2 * rules.m_bytesInPointer + sizeof(int);
            break;
        case hkClassMember::TYPE_INPLACEARRAY:
            break;
        default: {
            char assertBuf[512];
            hkErrStream ostr(assertBuf, sizeof(assertBuf));
            ostr << "Unknown class member type in structureLayout::getMemberSize().";
            if (hkError::messageError(0x50a18b58, assertBuf, "Util\\hkStructureLayout.cpp", 211)) {
                __debugbreak();
            }
            break;
        }
    }
    return size;
}
}   // namespace f4m_1417fa130

// @f4 0x1417fae50
namespace f4m_1417fae50 {
class hkStreamReader;

// Havok 2014.1 hkSerializeUtil.h
namespace hkSerializeUtil
{
	struct ErrorDetails
	{
		ErrorDetails() : id(ERRORID_NONE) {}

		enum ErrorID
		{
			ERRORID_NONE,
			ERRORID_READ_FAILED,
			ERRORID_UNSUPPORTED_FORMAT,
			ERRORID_PACKFILE_PLATFORM,
			ERRORID_VERSIONING_FAILED,
			ERRORID_NONHEAP_OBJECT,
			ERRORID_LOAD_FAILED,
			ERRORID_DEPRECATED_NOT_INITIALIZED,
			ERRORID_MAX_ID,
		};

		void raiseError( ErrorID i, const char* msg )
		{
			if(id == ERRORID_NONE)
			{
				id = i;
				defaultMessage = msg;
			}
		}

		hkEnum<ErrorID, hkInt32> id;
		hkStringPtr defaultMessage;
	};
}

// Havok 2014.1 hkXmlParser.h, hkXmlParser.inl
class hkXmlParser : public hkReferencedObject
{
	public:
		enum NodeType
		{
			INVALID,
			START_ELEMENT,
			END_ELEMENT,
			CHARACTERS,
			MAX_ID
		};

		struct Attribute
		{
			hkStringPtr name;
			hkStringPtr value;
		};

		struct StartElement;

		struct Node : public hkReferencedObject
		{
			inline StartElement* asStart();

			NodeType type;
		};

		struct StartElement : public Node
		{
			hkStringPtr name;
			hkArray<Attribute> attributes;
		};

		hkXmlParser();
		~hkXmlParser();

		virtual hkResult nextNode( Node** nodeOut, hkStreamReader* reader );

	protected:
		hkArray<Node*> m_pendingNodes;
		hkStringPtr m_lastError;
};

inline hkXmlParser::StartElement* hkXmlParser::Node::asStart()
{
	return (type==START_ELEMENT) ? static_cast<hkXmlParser::StartElement*>(this) : 0;
}

// Havok 2014.1 hkSerializeDeprecated.h
class hkSerializeDeprecated : public hkReferencedObject, public hkSingleton<hkSerializeDeprecated>
{
	public:
		struct XmlPackfileHeader
		{
			int m_classVersion;
			hkStringPtr m_contentsVersion;
			hkStringPtr m_topLevelObject;
			hkUint16 m_maxpredicate;
			hkArray<hkUint16> m_truePredicates;
		};

		virtual hkResult readXmlPackfileHeader(hkStreamReader* stream, XmlPackfileHeader& out, hkSerializeUtil::ErrorDetails* errorOut);
};

// src: PC_PDB_2019 0x1417fae50
hkResult hkSerializeDeprecated::readXmlPackfileHeader(hkStreamReader* stream, XmlPackfileHeader& out, hkSerializeUtil::ErrorDetails* errorOut)
{
	if( errorOut )
	{
		hkXmlParser parser;
		hkXmlParser::Node* node = 0;
		if( parser.nextNode(&node, stream) == HK_SUCCESS )
		{
			hkXmlParser::StartElement* start = node->asStart();
			if( start && start->name == "hkpackfile" )
			{
				errorOut->raiseError( hkSerializeUtil::ErrorDetails::ERRORID_DEPRECATED_NOT_INITIALIZED,
					"Packfile versioning support is not linked. Versioning packfiles at runtime was deprecated in Havok-7.0.0.\n"
					"To do so requires linking some deprecated code from Source/Common/Compat/Deprecated\n"
					"If you are using hkProductFeatures.cxx, ensure you do not define HK_EXCLUDE_FEATURE_SerializeDeprecatedPre700.\n"
					"Note that by default this pulls in a lot of code and data (mainly previous versions of hkClasses).\n"
					"Some extra effort is required to strip the unused code and data but it will still cost several hundred Kb.\n"
					"Alternatively, you can use Tools/PackfileConvert/AsseetCc2 to convert your packfiles the the latest version before loading.\n" );
			}
			node->removeReference();
		}
	}
	return HK_FAILURE;
}
}   // namespace f4m_1417fae50
