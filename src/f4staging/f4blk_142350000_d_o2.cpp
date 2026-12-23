// src/f4staging/f4blk_142350000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stddef.h>
#include <string.h>

// @f4 0x14235da10
namespace f4m_14235da10 {
// src: reasoned
struct Impl_14235da10 {
    int (*pfnSlot0)(Impl_14235da10* self, uint64_t a, uint64_t b, uint64_t* pOut);
};
struct Obj_14235da10 {
    char pad[0x120];
    Impl_14235da10* pImpl;
    char pad2[0x384 - 0x128];
    bool bFlag;
};

uint64_t FUN_14235c120(Obj_14235da10* self, Impl_14235da10* pImpl, uint64_t a, uint64_t b, int r, uint64_t tmp, uint64_t c, bool flag);

// src: reasoned
uint64_t FUN_14235da10(Obj_14235da10* self, uint64_t a, uint64_t b, uint64_t c) {
    uint64_t tmp = a;
    int r = self->pImpl->pfnSlot0(self->pImpl, a, b, &tmp);
    return FUN_14235c120(self, self->pImpl, a, b, r, tmp, c, !self->bFlag);
}
}   // namespace f4m_14235da10

// @f4 0x14235dc90
namespace f4m_14235dc90 {
struct Object_14235dc90;

typedef void (*Callback_14235dc90)(Object_14235dc90* object, void* a, void* b, void* c);

struct Object_14235dc90
{
    char pad000[0x218];
    Callback_14235dc90 callback;    // 0x218

    void FUN_14235dc90(void* a, void* b, void* c);
};

int FUN_142357b40(Object_14235dc90* object);
void FUN_14235da10(Object_14235dc90* object, void* a, void* b, void* c);

void Object_14235dc90::FUN_14235dc90(void* a, void* b, void* c)
{
    if (!FUN_142357b40(this))
    {
        callback = FUN_14235da10;
        FUN_14235da10(this, a, b, c);
    }
}
}   // namespace f4m_14235dc90

// @f4 0x14235ddf0
#pragma push_macro("FASTCALL")
#pragma push_macro("PTRCALL")
#pragma push_macro("PTRFASTCALL")
#pragma push_macro("XMLCALL")
#pragma push_macro("XML_DTD")
#pragma push_macro("XML_FALSE")
#pragma push_macro("XML_N_LITERAL_TYPES")
#pragma push_macro("XML_N_STATES")
#pragma push_macro("XML_TRUE")
#pragma push_macro("attlistDeclHandler")
#pragma push_macro("buffer")
#pragma push_macro("bufferEnd")
#pragma push_macro("bufferPtr")
#pragma push_macro("characterDataHandler")
#pragma push_macro("commentHandler")
#pragma push_macro("curBase")
#pragma push_macro("declAttributeId")
#pragma push_macro("declAttributeIsCdata")
#pragma push_macro("declAttributeIsId")
#pragma push_macro("declAttributeType")
#pragma push_macro("declElementType")
#pragma push_macro("declEntity")
#pragma push_macro("declNotationName")
#pragma push_macro("declNotationPublicId")
#pragma push_macro("defaultExpandInternalEntities")
#pragma push_macro("defaultHandler")
#pragma push_macro("doctypeName")
#pragma push_macro("doctypePubid")
#pragma push_macro("doctypeSysid")
#pragma push_macro("elementDeclHandler")
#pragma push_macro("encoding")
#pragma push_macro("endCdataSectionHandler")
#pragma push_macro("endDoctypeDeclHandler")
#pragma push_macro("endElementHandler")
#pragma push_macro("endNamespaceDeclHandler")
#pragma push_macro("entityDeclHandler")
#pragma push_macro("errorCode")
#pragma push_macro("eventEndPtr")
#pragma push_macro("eventPtr")
#pragma push_macro("externalEntityRefHandler")
#pragma push_macro("externalEntityRefHandlerArg")
#pragma push_macro("handlerArg")
#pragma push_macro("hash_secret_salt")
#pragma push_macro("inheritedBindings")
#pragma push_macro("initEncoding")
#pragma push_macro("isParamEntity")
#pragma push_macro("nSpecifiedAtts")
#pragma push_macro("notStandaloneHandler")
#pragma push_macro("notationDeclHandler")
#pragma push_macro("openInternalEntities")
#pragma push_macro("paramEntityParsing")
#pragma push_macro("parentParser")
#pragma push_macro("parseEndByteIndex")
#pragma push_macro("parseEndPtr")
#pragma push_macro("position")
#pragma push_macro("positionPtr")
#pragma push_macro("processingInstructionHandler")
#pragma push_macro("processor")
#pragma push_macro("prologState")
#pragma push_macro("protocolEncodingName")
#pragma push_macro("ps_parsing")
#pragma push_macro("skippedEntityHandler")
#pragma push_macro("startCdataSectionHandler")
#pragma push_macro("startDoctypeDeclHandler")
#pragma push_macro("startElementHandler")
#pragma push_macro("startNamespaceDeclHandler")
#pragma push_macro("tagLevel")
#pragma push_macro("tagStack")
#pragma push_macro("tempPool")
#pragma push_macro("unknownEncodingData")
#pragma push_macro("unknownEncodingMem")
#pragma push_macro("unknownEncodingRelease")
#pragma push_macro("unparsedEntityDeclHandler")
#pragma push_macro("useForeignDTD")
#pragma push_macro("userData")
#pragma push_macro("xmlDeclHandler")
namespace f4m_14235ddf0 {
/* expat 2.1.0, xmlparse.c: parserInit, the library's own text, unchanged. The declarations before it are copied from the
 * library's own headers and files, with the game's build configuration applied. */


// src: expat 2.1.0 winconfig.h
#define XML_DTD 1

// src: expat 2.1.0 expat_external.h
#define XMLCALL __cdecl
typedef char XML_Char;
typedef long XML_Index;
typedef unsigned long XML_Size;

// src: expat 2.1.0 expat.h
struct XML_ParserStruct;
typedef struct XML_ParserStruct *XML_Parser;
typedef unsigned char XML_Bool;
#define XML_TRUE   ((XML_Bool) 1)
#define XML_FALSE  ((XML_Bool) 0)

enum XML_Error {
  XML_ERROR_NONE,
  XML_ERROR_NO_MEMORY,
  XML_ERROR_SYNTAX,
  XML_ERROR_NO_ELEMENTS,
  XML_ERROR_INVALID_TOKEN,
  XML_ERROR_UNCLOSED_TOKEN,
  XML_ERROR_PARTIAL_CHAR,
  XML_ERROR_TAG_MISMATCH,
  XML_ERROR_DUPLICATE_ATTRIBUTE,
  XML_ERROR_JUNK_AFTER_DOC_ELEMENT,
  XML_ERROR_PARAM_ENTITY_REF,
  XML_ERROR_UNDEFINED_ENTITY,
  XML_ERROR_RECURSIVE_ENTITY_REF,
  XML_ERROR_ASYNC_ENTITY,
  XML_ERROR_BAD_CHAR_REF,
  XML_ERROR_BINARY_ENTITY_REF,
  XML_ERROR_ATTRIBUTE_EXTERNAL_ENTITY_REF,
  XML_ERROR_MISPLACED_XML_PI,
  XML_ERROR_UNKNOWN_ENCODING,
  XML_ERROR_INCORRECT_ENCODING,
  XML_ERROR_UNCLOSED_CDATA_SECTION,
  XML_ERROR_EXTERNAL_ENTITY_HANDLING,
  XML_ERROR_NOT_STANDALONE,
  XML_ERROR_UNEXPECTED_STATE,
  XML_ERROR_ENTITY_DECLARED_IN_PE,
  XML_ERROR_FEATURE_REQUIRES_XML_DTD,
  XML_ERROR_CANT_CHANGE_FEATURE_ONCE_PARSING,
  /* Added in 1.95.7. */
  XML_ERROR_UNBOUND_PREFIX,
  /* Added in 1.95.8. */
  XML_ERROR_UNDECLARING_PREFIX,
  XML_ERROR_INCOMPLETE_PE,
  XML_ERROR_XML_DECL,
  XML_ERROR_TEXT_DECL,
  XML_ERROR_PUBLICID,
  XML_ERROR_SUSPENDED,
  XML_ERROR_NOT_SUSPENDED,
  XML_ERROR_ABORTED,
  XML_ERROR_FINISHED,
  XML_ERROR_SUSPEND_PE,
  /* Added in 2.0. */
  XML_ERROR_RESERVED_PREFIX_XML,
  XML_ERROR_RESERVED_PREFIX_XMLNS,
  XML_ERROR_RESERVED_NAMESPACE_URI
};

enum XML_Content_Type {
  XML_CTYPE_EMPTY = 1,
  XML_CTYPE_ANY,
  XML_CTYPE_MIXED,
  XML_CTYPE_NAME,
  XML_CTYPE_CHOICE,
  XML_CTYPE_SEQ
};

enum XML_Content_Quant {
  XML_CQUANT_NONE,
  XML_CQUANT_OPT,
  XML_CQUANT_REP,
  XML_CQUANT_PLUS
};
typedef struct XML_cp XML_Content;

typedef void (XMLCALL *XML_ElementDeclHandler) (void *userData,
                                                const XML_Char *name,
                                                XML_Content *model);

typedef void (XMLCALL *XML_AttlistDeclHandler) (
                                    void            *userData,
                                    const XML_Char  *elname,
                                    const XML_Char  *attname,
                                    const XML_Char  *att_type,
                                    const XML_Char  *dflt,
                                    int              isrequired);

typedef void (XMLCALL *XML_XmlDeclHandler) (void           *userData,
                                            const XML_Char *version,
                                            const XML_Char *encoding,
                                            int             standalone);

typedef struct {
  void *(*malloc_fcn)(size_t size);
  void *(*realloc_fcn)(void *ptr, size_t size);
  void (*free_fcn)(void *ptr);
} XML_Memory_Handling_Suite;

typedef void (XMLCALL *XML_StartElementHandler) (void *userData,
                                                 const XML_Char *name,
                                                 const XML_Char **atts);

typedef void (XMLCALL *XML_EndElementHandler) (void *userData,
                                               const XML_Char *name);

typedef void (XMLCALL *XML_CharacterDataHandler) (void *userData,
                                                  const XML_Char *s,
                                                  int len);

typedef void (XMLCALL *XML_ProcessingInstructionHandler) (
                                                void *userData,
                                                const XML_Char *target,
                                                const XML_Char *data);

typedef void (XMLCALL *XML_CommentHandler) (void *userData,
                                            const XML_Char *data);
typedef void (XMLCALL *XML_StartCdataSectionHandler) (void *userData);
typedef void (XMLCALL *XML_EndCdataSectionHandler) (void *userData);

typedef void (XMLCALL *XML_DefaultHandler) (void *userData,
                                            const XML_Char *s,
                                            int len);

typedef void (XMLCALL *XML_StartDoctypeDeclHandler) (
                                            void *userData,
                                            const XML_Char *doctypeName,
                                            const XML_Char *sysid,
                                            const XML_Char *pubid,
                                            int has_internal_subset);
typedef void (XMLCALL *XML_EndDoctypeDeclHandler)(void *userData);

typedef void (XMLCALL *XML_EntityDeclHandler) (
                              void *userData,
                              const XML_Char *entityName,
                              int is_parameter_entity,
                              const XML_Char *value,
                              int value_length,
                              const XML_Char *base,
                              const XML_Char *systemId,
                              const XML_Char *publicId,
                              const XML_Char *notationName);

typedef void (XMLCALL *XML_UnparsedEntityDeclHandler) (
                                    void *userData,
                                    const XML_Char *entityName,
                                    const XML_Char *base,
                                    const XML_Char *systemId,
                                    const XML_Char *publicId,
                                    const XML_Char *notationName);

typedef void (XMLCALL *XML_NotationDeclHandler) (
                                    void *userData,
                                    const XML_Char *notationName,
                                    const XML_Char *base,
                                    const XML_Char *systemId,
                                    const XML_Char *publicId);

typedef void (XMLCALL *XML_StartNamespaceDeclHandler) (
                                    void *userData,
                                    const XML_Char *prefix,
                                    const XML_Char *uri);

typedef void (XMLCALL *XML_EndNamespaceDeclHandler) (
                                    void *userData,
                                    const XML_Char *prefix);
typedef int (XMLCALL *XML_NotStandaloneHandler) (void *userData);

typedef int (XMLCALL *XML_ExternalEntityRefHandler) (
                                    XML_Parser parser,
                                    const XML_Char *context,
                                    const XML_Char *base,
                                    const XML_Char *systemId,
                                    const XML_Char *publicId);

typedef void (XMLCALL *XML_SkippedEntityHandler) (
                                    void *userData,
                                    const XML_Char *entityName,
                                    int is_parameter_entity);

typedef struct {
  int map[256];
  void *data;
  int (XMLCALL *convert)(void *data, const char *s);
  void (XMLCALL *release)(void *data);
} XML_Encoding;

typedef int (XMLCALL *XML_UnknownEncodingHandler) (
                                    void *encodingHandlerData,
                                    const XML_Char *name,
                                    XML_Encoding *info);

enum XML_Parsing {
  XML_INITIALIZED,
  XML_PARSING,
  XML_FINISHED,
  XML_SUSPENDED
};

typedef struct {
  enum XML_Parsing parsing;
  XML_Bool finalBuffer;
} XML_ParsingStatus;

enum XML_ParamEntityParsing {
  XML_PARAM_ENTITY_PARSING_NEVER,
  XML_PARAM_ENTITY_PARSING_UNLESS_STANDALONE,
  XML_PARAM_ENTITY_PARSING_ALWAYS
};

// src: expat 2.1.0 internal.h
#define FASTCALL
#define PTRCALL
#define PTRFASTCALL

// src: expat 2.1.0 xmltok.h
#define XML_N_STATES 4
#define XML_N_LITERAL_TYPES 2

typedef struct position {
  /* first line and first column are 0 not 1 */
  XML_Size lineNumber;
  XML_Size columnNumber;
} POSITION;

typedef struct {
  const char *name;
  const char *valuePtr;
  const char *valueEnd;
  char normalized;
} ATTRIBUTE;
struct encoding;
typedef struct encoding ENCODING;

typedef int (PTRCALL *SCANNER)(const ENCODING *,
                               const char *,
                               const char *,
                               const char **);

struct encoding {
  SCANNER scanners[XML_N_STATES];
  SCANNER literalScanners[XML_N_LITERAL_TYPES];
  int (PTRCALL *sameName)(const ENCODING *,
                          const char *,
                          const char *);
  int (PTRCALL *nameMatchesAscii)(const ENCODING *,
                                  const char *,
                                  const char *,
                                  const char *);
  int (PTRFASTCALL *nameLength)(const ENCODING *, const char *);
  const char *(PTRFASTCALL *skipS)(const ENCODING *, const char *);
  int (PTRCALL *getAtts)(const ENCODING *enc,
                         const char *ptr,
                         int attsMax,
                         ATTRIBUTE *atts);
  int (PTRFASTCALL *charRefNumber)(const ENCODING *enc, const char *ptr);
  int (PTRCALL *predefinedEntityName)(const ENCODING *,
                                      const char *,
                                      const char *);
  void (PTRCALL *updatePosition)(const ENCODING *,
                                 const char *ptr,
                                 const char *end,
                                 POSITION *);
  int (PTRCALL *isPublicId)(const ENCODING *enc,
                            const char *ptr,
                            const char *end,
                            const char **badPtr);
  void (PTRCALL *utf8Convert)(const ENCODING *enc,
                              const char **fromP,
                              const char *fromLim,
                              char **toP,
                              const char *toLim);
  void (PTRCALL *utf16Convert)(const ENCODING *enc,
                               const char **fromP,
                               const char *fromLim,
                               unsigned short **toP,
                               const unsigned short *toLim);
  int minBytesPerChar;
  char isUtf8;
  char isUtf16;
};

typedef struct {
  ENCODING initEnc;
  const ENCODING **encPtr;
} INIT_ENCODING;
// XmlInitEncoding (src: expat 2.1.0 xmltok.h), declared and called through its placeholder FUN_14244c2b0: the shared symbol map does not name it
int FUN_14244c2b0(INIT_ENCODING *, const ENCODING **, const char *name);

// src: expat 2.1.0 xmlrole.h
typedef struct prolog_state {
  int (PTRCALL *handler) (struct prolog_state *state,
                          int tok,
                          const char *ptr,
                          const char *end,
                          const ENCODING *enc);
  unsigned level;
  int role_none;
  unsigned includeLevel;
  int documentEntity;
  int inEntityValue;
} PROLOG_STATE;
// XmlPrologStateInit (src: expat 2.1.0 xmlrole.h), declared and called through its placeholder FUN_14244e0d0: the shared symbol map does not name it
void FUN_14244e0d0(PROLOG_STATE *);

// src: expat 2.1.0 xmlparse.c
typedef const XML_Char *KEY;

typedef struct {
  KEY name;
} NAMED;

typedef struct {
  NAMED **v;
  unsigned char power;
  size_t size;
  size_t used;
  const XML_Memory_Handling_Suite *mem;
} HASH_TABLE;

typedef struct binding {
  struct prefix *prefix;
  struct binding *nextTagBinding;
  struct binding *prevPrefixBinding;
  const struct attribute_id *attId;
  XML_Char *uri;
  int uriLen;
  int uriAlloc;
} BINDING;

typedef struct prefix {
  const XML_Char *name;
  BINDING *binding;
} PREFIX;

typedef struct {
  const XML_Char *str;
  const XML_Char *localPart;
  const XML_Char *prefix;
  int strLen;
  int uriLen;
  int prefixLen;
} TAG_NAME;

typedef struct tag {
  struct tag *parent;           /* parent of this element */
  const char *rawName;          /* tagName in the original encoding */
  int rawNameLength;
  TAG_NAME name;                /* tagName in the API encoding */
  char *buf;                    /* buffer for name components */
  char *bufEnd;                 /* end of the buffer */
  BINDING *bindings;
} TAG;

typedef struct {
  const XML_Char *name;
  const XML_Char *textPtr;
  int textLen;                  /* length in XML_Chars */
  int processed;                /* # of processed bytes - when suspended */
  const XML_Char *systemId;
  const XML_Char *base;
  const XML_Char *publicId;
  const XML_Char *notation;
  XML_Bool open;
  XML_Bool is_param;
  XML_Bool is_internal; /* true if declared in internal subset outside PE */
} ENTITY;

typedef struct {
  enum XML_Content_Type         type;
  enum XML_Content_Quant        quant;
  const XML_Char *              name;
  int                           firstchild;
  int                           lastchild;
  int                           childcnt;
  int                           nextsib;
} CONTENT_SCAFFOLD;

typedef struct block {
  struct block *next;
  int size;
  XML_Char s[1];
} BLOCK;

typedef struct {
  BLOCK *blocks;
  BLOCK *freeBlocks;
  const XML_Char *end;
  XML_Char *ptr;
  XML_Char *start;
  const XML_Memory_Handling_Suite *mem;
} STRING_POOL;

typedef struct attribute_id {
  XML_Char *name;
  PREFIX *prefix;
  XML_Bool maybeTokenized;
  XML_Bool xmlns;
} ATTRIBUTE_ID;

typedef struct {
  const ATTRIBUTE_ID *id;
  XML_Bool isCdata;
  const XML_Char *value;
} DEFAULT_ATTRIBUTE;

typedef struct {
  unsigned long version;
  unsigned long hash;
  const XML_Char *uriName;
} NS_ATT;

typedef struct {
  const XML_Char *name;
  PREFIX *prefix;
  const ATTRIBUTE_ID *idAtt;
  int nDefaultAtts;
  int allocDefaultAtts;
  DEFAULT_ATTRIBUTE *defaultAtts;
} ELEMENT_TYPE;

typedef struct {
  HASH_TABLE generalEntities;
  HASH_TABLE elementTypes;
  HASH_TABLE attributeIds;
  HASH_TABLE prefixes;
  STRING_POOL pool;
  STRING_POOL entityValuePool;
  /* false once a parameter entity reference has been skipped */
  XML_Bool keepProcessing;
  /* true once an internal or external PE reference has been encountered;
     this includes the reference to an external subset */
  XML_Bool hasParamEntityRefs;
  XML_Bool standalone;
  /* indicates if external PE has been read */
  XML_Bool paramEntityRead;
  HASH_TABLE paramEntities;
  PREFIX defaultPrefix;
  /* === scaffolding for building content model === */
  XML_Bool in_eldecl;
  CONTENT_SCAFFOLD *scaffold;
  unsigned contentStringLen;
  unsigned scaffSize;
  unsigned scaffCount;
  int scaffLevel;
  int *scaffIndex;
} DTD;

typedef struct open_internal_entity {
  const char *internalEventPtr;
  const char *internalEventEndPtr;
  struct open_internal_entity *next;
  ENTITY *entity;
  int startTagLevel;
  XML_Bool betweenDecl; /* WFC: PE Between Declarations */
} OPEN_INTERNAL_ENTITY;

typedef enum XML_Error PTRCALL Processor(XML_Parser parser,
                                         const char *start,
                                         const char *end,
                                         const char **endPtr);
/* expat declares prologInitProcessor static (file-local); the game keeps it as a function of its own, so it is declared here without static, because C cannot declare a static function without its body. */
// prologInitProcessor (src: expat 2.1.0 xmlparse.c), declared and used through its placeholder FUN_14235dc90: the shared symbol map does not name it
Processor FUN_14235dc90;

/* expat declares poolCopyString static (file-local); the game calls it out of line, so it is declared here without static, because C cannot declare a static function without its body. */
// poolCopyString (src: expat 2.1.0 xmlparse.c), declared and called through its placeholder FUN_1423583c0: the shared symbol map does not name it
const XML_Char * FASTCALL
FUN_1423583c0(STRING_POOL *pool, const XML_Char *s);

struct XML_ParserStruct {
  /* The first member must be userData so that the XML_GetUserData
     macro works. */
  void *m_userData;
  void *m_handlerArg;
  char *m_buffer;
  const XML_Memory_Handling_Suite m_mem;
  /* first character to be parsed */
  const char *m_bufferPtr;
  /* past last character to be parsed */
  char *m_bufferEnd;
  /* allocated end of buffer */
  const char *m_bufferLim;
  XML_Index m_parseEndByteIndex;
  const char *m_parseEndPtr;
  XML_Char *m_dataBuf;
  XML_Char *m_dataBufEnd;
  XML_StartElementHandler m_startElementHandler;
  XML_EndElementHandler m_endElementHandler;
  XML_CharacterDataHandler m_characterDataHandler;
  XML_ProcessingInstructionHandler m_processingInstructionHandler;
  XML_CommentHandler m_commentHandler;
  XML_StartCdataSectionHandler m_startCdataSectionHandler;
  XML_EndCdataSectionHandler m_endCdataSectionHandler;
  XML_DefaultHandler m_defaultHandler;
  XML_StartDoctypeDeclHandler m_startDoctypeDeclHandler;
  XML_EndDoctypeDeclHandler m_endDoctypeDeclHandler;
  XML_UnparsedEntityDeclHandler m_unparsedEntityDeclHandler;
  XML_NotationDeclHandler m_notationDeclHandler;
  XML_StartNamespaceDeclHandler m_startNamespaceDeclHandler;
  XML_EndNamespaceDeclHandler m_endNamespaceDeclHandler;
  XML_NotStandaloneHandler m_notStandaloneHandler;
  XML_ExternalEntityRefHandler m_externalEntityRefHandler;
  XML_Parser m_externalEntityRefHandlerArg;
  XML_SkippedEntityHandler m_skippedEntityHandler;
  XML_UnknownEncodingHandler m_unknownEncodingHandler;
  XML_ElementDeclHandler m_elementDeclHandler;
  XML_AttlistDeclHandler m_attlistDeclHandler;
  XML_EntityDeclHandler m_entityDeclHandler;
  XML_XmlDeclHandler m_xmlDeclHandler;
  const ENCODING *m_encoding;
  INIT_ENCODING m_initEncoding;
  const ENCODING *m_internalEncoding;
  const XML_Char *m_protocolEncodingName;
  XML_Bool m_ns;
  XML_Bool m_ns_triplets;
  void *m_unknownEncodingMem;
  void *m_unknownEncodingData;
  void *m_unknownEncodingHandlerData;
  void (XMLCALL *m_unknownEncodingRelease)(void *);
  PROLOG_STATE m_prologState;
  Processor *m_processor;
  enum XML_Error m_errorCode;
  const char *m_eventPtr;
  const char *m_eventEndPtr;
  const char *m_positionPtr;
  OPEN_INTERNAL_ENTITY *m_openInternalEntities;
  OPEN_INTERNAL_ENTITY *m_freeInternalEntities;
  XML_Bool m_defaultExpandInternalEntities;
  int m_tagLevel;
  ENTITY *m_declEntity;
  const XML_Char *m_doctypeName;
  const XML_Char *m_doctypeSysid;
  const XML_Char *m_doctypePubid;
  const XML_Char *m_declAttributeType;
  const XML_Char *m_declNotationName;
  const XML_Char *m_declNotationPublicId;
  ELEMENT_TYPE *m_declElementType;
  ATTRIBUTE_ID *m_declAttributeId;
  XML_Bool m_declAttributeIsCdata;
  XML_Bool m_declAttributeIsId;
  DTD *m_dtd;
  const XML_Char *m_curBase;
  TAG *m_tagStack;
  TAG *m_freeTagList;
  BINDING *m_inheritedBindings;
  BINDING *m_freeBindingList;
  int m_attsSize;
  int m_nSpecifiedAtts;
  int m_idAttIndex;
  ATTRIBUTE *m_atts;
  NS_ATT *m_nsAtts;
  unsigned long m_nsAttsVersion;
  unsigned char m_nsAttsPower;
  POSITION m_position;
  STRING_POOL m_tempPool;
  STRING_POOL m_temp2Pool;
  char *m_groupConnector;
  unsigned int m_groupSize;
  XML_Char m_namespaceSeparator;
  XML_Parser m_parentParser;
  XML_ParsingStatus m_parsingStatus;
  XML_Bool m_isParamEntity;
  XML_Bool m_useForeignDTD;
  enum XML_ParamEntityParsing m_paramEntityParsing;
  unsigned long m_hash_secret_salt;
};
#define userData (parser->m_userData)
#define handlerArg (parser->m_handlerArg)
#define startElementHandler (parser->m_startElementHandler)
#define endElementHandler (parser->m_endElementHandler)
#define characterDataHandler (parser->m_characterDataHandler)
#define processingInstructionHandler (parser->m_processingInstructionHandler)
#define commentHandler (parser->m_commentHandler)
#define startCdataSectionHandler (parser->m_startCdataSectionHandler)
#define endCdataSectionHandler (parser->m_endCdataSectionHandler)
#define defaultHandler (parser->m_defaultHandler)
#define startDoctypeDeclHandler (parser->m_startDoctypeDeclHandler)
#define endDoctypeDeclHandler (parser->m_endDoctypeDeclHandler)
#define unparsedEntityDeclHandler (parser->m_unparsedEntityDeclHandler)
#define notationDeclHandler (parser->m_notationDeclHandler)
#define startNamespaceDeclHandler (parser->m_startNamespaceDeclHandler)
#define endNamespaceDeclHandler (parser->m_endNamespaceDeclHandler)
#define notStandaloneHandler (parser->m_notStandaloneHandler)
#define externalEntityRefHandler (parser->m_externalEntityRefHandler)
#define externalEntityRefHandlerArg (parser->m_externalEntityRefHandlerArg)
#define skippedEntityHandler (parser->m_skippedEntityHandler)
#define elementDeclHandler (parser->m_elementDeclHandler)
#define attlistDeclHandler (parser->m_attlistDeclHandler)
#define entityDeclHandler (parser->m_entityDeclHandler)
#define xmlDeclHandler (parser->m_xmlDeclHandler)
#define encoding (parser->m_encoding)
#define initEncoding (parser->m_initEncoding)
#define unknownEncodingMem (parser->m_unknownEncodingMem)
#define unknownEncodingData (parser->m_unknownEncodingData)
#define unknownEncodingRelease (parser->m_unknownEncodingRelease)
#define protocolEncodingName (parser->m_protocolEncodingName)
#define prologState (parser->m_prologState)
#define processor (parser->m_processor)
#define errorCode (parser->m_errorCode)
#define eventPtr (parser->m_eventPtr)
#define eventEndPtr (parser->m_eventEndPtr)
#define positionPtr (parser->m_positionPtr)
#define position (parser->m_position)
#define openInternalEntities (parser->m_openInternalEntities)
#define defaultExpandInternalEntities (parser->m_defaultExpandInternalEntities)
#define tagLevel (parser->m_tagLevel)
#define buffer (parser->m_buffer)
#define bufferPtr (parser->m_bufferPtr)
#define bufferEnd (parser->m_bufferEnd)
#define parseEndByteIndex (parser->m_parseEndByteIndex)
#define parseEndPtr (parser->m_parseEndPtr)
#define curBase (parser->m_curBase)
#define declEntity (parser->m_declEntity)
#define doctypeName (parser->m_doctypeName)
#define doctypeSysid (parser->m_doctypeSysid)
#define doctypePubid (parser->m_doctypePubid)
#define declAttributeType (parser->m_declAttributeType)
#define declNotationName (parser->m_declNotationName)
#define declNotationPublicId (parser->m_declNotationPublicId)
#define declElementType (parser->m_declElementType)
#define declAttributeId (parser->m_declAttributeId)
#define declAttributeIsCdata (parser->m_declAttributeIsCdata)
#define declAttributeIsId (parser->m_declAttributeIsId)
#define inheritedBindings (parser->m_inheritedBindings)
#define tagStack (parser->m_tagStack)
#define nSpecifiedAtts (parser->m_nSpecifiedAtts)
#define tempPool (parser->m_tempPool)
#define parentParser (parser->m_parentParser)
#define ps_parsing (parser->m_parsingStatus.parsing)
#define isParamEntity (parser->m_isParamEntity)
#define useForeignDTD (parser->m_useForeignDTD)
#define paramEntityParsing (parser->m_paramEntityParsing)
#define hash_secret_salt (parser->m_hash_secret_salt)

// src: f4decomp symbol map
/* expat declares this function static (file-local); it is written here with external linkage, because the checker cannot see a static function that nothing in this file calls. */
void
parserInit(XML_Parser parser, const XML_Char *encodingName)
{
  processor = FUN_14235dc90;
  FUN_14244e0d0(&prologState);
  protocolEncodingName = (encodingName != NULL
                          ? FUN_1423583c0(&tempPool, encodingName)
                          : NULL);
  curBase = NULL;
  FUN_14244c2b0(&initEncoding, &encoding, 0);
  userData = NULL;
  handlerArg = NULL;
  startElementHandler = NULL;
  endElementHandler = NULL;
  characterDataHandler = NULL;
  processingInstructionHandler = NULL;
  commentHandler = NULL;
  startCdataSectionHandler = NULL;
  endCdataSectionHandler = NULL;
  defaultHandler = NULL;
  startDoctypeDeclHandler = NULL;
  endDoctypeDeclHandler = NULL;
  unparsedEntityDeclHandler = NULL;
  notationDeclHandler = NULL;
  startNamespaceDeclHandler = NULL;
  endNamespaceDeclHandler = NULL;
  notStandaloneHandler = NULL;
  externalEntityRefHandler = NULL;
  externalEntityRefHandlerArg = parser;
  skippedEntityHandler = NULL;
  elementDeclHandler = NULL;
  attlistDeclHandler = NULL;
  entityDeclHandler = NULL;
  xmlDeclHandler = NULL;
  bufferPtr = buffer;
  bufferEnd = buffer;
  parseEndByteIndex = 0;
  parseEndPtr = NULL;
  declElementType = NULL;
  declAttributeId = NULL;
  declEntity = NULL;
  doctypeName = NULL;
  doctypeSysid = NULL;
  doctypePubid = NULL;
  declAttributeType = NULL;
  declNotationName = NULL;
  declNotationPublicId = NULL;
  declAttributeIsCdata = XML_FALSE;
  declAttributeIsId = XML_FALSE;
  memset(&position, 0, sizeof(POSITION));
  errorCode = XML_ERROR_NONE;
  eventPtr = NULL;
  eventEndPtr = NULL;
  positionPtr = NULL;
  openInternalEntities = NULL;
  defaultExpandInternalEntities = XML_TRUE;
  tagLevel = 0;
  tagStack = NULL;
  inheritedBindings = NULL;
  nSpecifiedAtts = 0;
  unknownEncodingMem = NULL;
  unknownEncodingRelease = NULL;
  unknownEncodingData = NULL;
  parentParser = NULL;
  ps_parsing = XML_INITIALIZED;
#ifdef XML_DTD
  isParamEntity = XML_FALSE;
  useForeignDTD = XML_FALSE;
  paramEntityParsing = XML_PARAM_ENTITY_PARSING_NEVER;
#endif
  hash_secret_salt = 0;
}
}   // namespace f4m_14235ddf0
#pragma pop_macro("FASTCALL")
#pragma pop_macro("PTRCALL")
#pragma pop_macro("PTRFASTCALL")
#pragma pop_macro("XMLCALL")
#pragma pop_macro("XML_DTD")
#pragma pop_macro("XML_FALSE")
#pragma pop_macro("XML_N_LITERAL_TYPES")
#pragma pop_macro("XML_N_STATES")
#pragma pop_macro("XML_TRUE")
#pragma pop_macro("attlistDeclHandler")
#pragma pop_macro("buffer")
#pragma pop_macro("bufferEnd")
#pragma pop_macro("bufferPtr")
#pragma pop_macro("characterDataHandler")
#pragma pop_macro("commentHandler")
#pragma pop_macro("curBase")
#pragma pop_macro("declAttributeId")
#pragma pop_macro("declAttributeIsCdata")
#pragma pop_macro("declAttributeIsId")
#pragma pop_macro("declAttributeType")
#pragma pop_macro("declElementType")
#pragma pop_macro("declEntity")
#pragma pop_macro("declNotationName")
#pragma pop_macro("declNotationPublicId")
#pragma pop_macro("defaultExpandInternalEntities")
#pragma pop_macro("defaultHandler")
#pragma pop_macro("doctypeName")
#pragma pop_macro("doctypePubid")
#pragma pop_macro("doctypeSysid")
#pragma pop_macro("elementDeclHandler")
#pragma pop_macro("encoding")
#pragma pop_macro("endCdataSectionHandler")
#pragma pop_macro("endDoctypeDeclHandler")
#pragma pop_macro("endElementHandler")
#pragma pop_macro("endNamespaceDeclHandler")
#pragma pop_macro("entityDeclHandler")
#pragma pop_macro("errorCode")
#pragma pop_macro("eventEndPtr")
#pragma pop_macro("eventPtr")
#pragma pop_macro("externalEntityRefHandler")
#pragma pop_macro("externalEntityRefHandlerArg")
#pragma pop_macro("handlerArg")
#pragma pop_macro("hash_secret_salt")
#pragma pop_macro("inheritedBindings")
#pragma pop_macro("initEncoding")
#pragma pop_macro("isParamEntity")
#pragma pop_macro("nSpecifiedAtts")
#pragma pop_macro("notStandaloneHandler")
#pragma pop_macro("notationDeclHandler")
#pragma pop_macro("openInternalEntities")
#pragma pop_macro("paramEntityParsing")
#pragma pop_macro("parentParser")
#pragma pop_macro("parseEndByteIndex")
#pragma pop_macro("parseEndPtr")
#pragma pop_macro("position")
#pragma pop_macro("positionPtr")
#pragma pop_macro("processingInstructionHandler")
#pragma pop_macro("processor")
#pragma pop_macro("prologState")
#pragma pop_macro("protocolEncodingName")
#pragma pop_macro("ps_parsing")
#pragma pop_macro("skippedEntityHandler")
#pragma pop_macro("startCdataSectionHandler")
#pragma pop_macro("startDoctypeDeclHandler")
#pragma pop_macro("startElementHandler")
#pragma pop_macro("startNamespaceDeclHandler")
#pragma pop_macro("tagLevel")
#pragma pop_macro("tagStack")
#pragma pop_macro("tempPool")
#pragma pop_macro("unknownEncodingData")
#pragma pop_macro("unknownEncodingMem")
#pragma pop_macro("unknownEncodingRelease")
#pragma pop_macro("unparsedEntityDeclHandler")
#pragma pop_macro("useForeignDTD")
#pragma pop_macro("userData")
#pragma pop_macro("xmlDeclHandler")
