// src/f4staging/f4blk_1426c0000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <ctype.h>
#include <stdint.h>

// @f4 0x1426c8070
namespace f4m_1426c8070 {
void FreeDefaultAlignedAllocation(void* a_ptr);

namespace bnet_std { struct void_t {}; }

namespace bnet
{
	class HttpResponseInfo;
	class SessionAuthResult;

	struct RequestBuffers
	{
		~RequestBuffers() { FUN_14260c2a0(); }
		void FUN_14260c2a0();
		uint8_t unk00[0x1070];
	};

	class __declspec(novtable) HttpRequestBase
	{
	public:
		virtual ~HttpRequestBase() { FUN_14260c030(); }
		void FUN_14260c030();
		uint8_t unk08[0x215D0];
	};

	template <class R, class A> class Callback
	{
	public:
		~Callback()
		{
			if (release)
				release(context);
			context = 0;
		}
		void* context;
		void (*release)(void*);
	};

	template <class C> class HttpRequest : public HttpRequestBase
	{
	public:
		virtual ~HttpRequest() {}
		static void operator delete(void* a_ptr) { FreeDefaultAlignedAllocation(a_ptr); }

		RequestBuffers buffers;  // 215D8
		C callback;              // 22648
	};

	template class HttpRequest<Callback<SessionAuthResult, HttpResponseInfo> >;
}
}   // namespace f4m_1426c8070

// @f4 0x1426c80d0
namespace f4m_1426c80d0 {
extern "C" {
    extern void* DAT_14306ef38;
    void FUN_14260c2a0(void* p);
    void FUN_14260c030(void* p);
    void FUN_140003110(void* p);
}

struct Member_1426c80d0 {
    ~Member_1426c80d0() {
        FUN_14260c2a0(this);
    }
};

struct Base_1426c80d0 {
    void* vftable;
    ~Base_1426c80d0() {
        FUN_14260c030(this);
    }
};

struct HttpRequest_1426c80d0 : public Base_1426c80d0 {
    char unk08[0x215d0];
    Member_1426c80d0 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    ~HttpRequest_1426c80d0() {
        vftable = &DAT_14306ef38;
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor_1426c80d0(HttpRequest_1426c80d0* p, unsigned int flags) {
    p->~HttpRequest_1426c80d0();
    if (flags & 1) {
        FUN_140003110(p);
    }
    return p;
}
}   // namespace f4m_1426c80d0

// @f4 0x1426c8150
namespace f4m_1426c8150 {
struct CbBase_1426d9e70;
struct WRef { void* p; };
struct ErrorText { char* data; size_t length; char local[16]; };
struct SessionError { char state[0xc60]; ErrorText message; };
bool FUN_14267f810(void*);
size_t FUN_14259b740(const char*);
void FUN_1425fc510(ErrorText*,const char*,size_t);
void FUN_14267e760(void*);
void FUN_14267e9b0(void*);
void FUN_142675f20(void*);
void FUN_142606a30(void*,const char*,const char*);
void FUN_142676060(void*);
int FUN_1425ac9f0(int);
const char* FUN_1425acaf0(int);
extern const char DAT_14305c608[], DAT_14305c60c[], DAT_142c4bb83[];
extern unsigned char DAT_143072038[];
struct ExternalCredentials { void* provider; unsigned scheme; const char* token; size_t length; const char* inlineMarker; size_t capacity; char inlineToken[16]; };
struct OptionalLanguage { int code; bool present; OptionalLanguage(const OptionalLanguage& other):code(other.code),present(other.present) {} ~OptionalLanguage() { if (present) present=false; } };
namespace bnet {
class SessionTokenRequest {
public:
    SessionTokenRequest(const void*,const void*,const CbBase_1426d9e70&);
    virtual ~SessionTokenRequest();
protected:
    char requestData[0x215d0];
    char payload[0x1070];
    SessionError* error;
    char responseData[16];
    unsigned __int64 status;
};
// What 0x14264bc40 returns for the session: only its OAuth client id (a char array at +0x1f8) is read here.
struct SessionConfig_1426c8150 { char pad[0x1f8]; char clientId[1]; };
SessionConfig_1426c8150* FUN_14264bc40(const void* session);
void FUN_14267ebd0(void* request, const void* extra);
extern const char DAT_1430705d8[];          // "Missing OAuth client id"
extern const char DAT_1430720a8[];          // "/game-account/external-link"
extern unsigned char DAT_143072148[];       // GameAccountExternalLinkRequest's vtable

// The external-link request: the external-login request's body plus a flag set when it is built, and an extra
// argument handed to 0x14267ebd0. The client id comes from the session instead of a parameter.
class GameAccountExternalLinkRequest_1426c8150 : public SessionTokenRequest {
public:
    GameAccountExternalLinkRequest_1426c8150(const void* session, const void* extra, const ExternalCredentials& credentials, const void*, OptionalLanguage language, const CbBase_1426d9e70& callback);
    bool built;
};
GameAccountExternalLinkRequest_1426c8150::GameAccountExternalLinkRequest_1426c8150(const void* session, const void* extra, const ExternalCredentials& credentials, const void*, OptionalLanguage language, const CbBase_1426d9e70& callback)
: SessionTokenRequest(session,DAT_1430720a8,callback) {
    *(void**)this = (void*)DAT_143072148;
    SessionConfig_1426c8150* config = FUN_14264bc40(session);
    const char* clientId = config->clientId;
    if (FUN_14267f810(this) || *clientId) {
        built = true;
        FUN_14267e760(this);
        FUN_14267e9b0(this);
        FUN_14267ebd0(this, extra);
        WRef writer={(void*)payload};
        FUN_142675f20(writer.p);
        const char* scheme;
        switch(credentials.scheme) {
        case 0: scheme=DAT_14305c608; break;
        case 1: scheme=DAT_14305c60c; break;
        case 2: scheme="steam"; break;
        case 3: scheme="google"; break;
        default: scheme=DAT_142c4bb83; break;
        }
        FUN_142606a30(writer.p,"scheme",scheme);
        FUN_142606a30(writer.p,"token",credentials.inlineMarker==credentials.token ? credentials.inlineToken : credentials.token);
        if (clientId && *clientId) FUN_142606a30(writer.p,"client_id",clientId);
        if (language.present) FUN_142606a30(writer.p,"language",FUN_1425acaf0(FUN_1425ac9f0(language.code)));
        FUN_142676060(writer.p);
    } else {
        status = 0x1000000000002ull;
        ErrorText& message=error->message;
        if (!message.length) {
            message.length=0;
            message.local[0]=0;
            FUN_1425fc510(&message,DAT_1430705d8,FUN_14259b740(DAT_1430705d8));
        }
    }
}
}
}   // namespace f4m_1426c8150

// @f4 0x1426c8340
namespace f4m_1426c8340 {
extern "C" {
    extern void* DAT_14306ef38;
    void FUN_14260c2a0(void* p);
    void FUN_14260c030(void* p);
}

struct Member_1426c8340 {
    ~Member_1426c8340() {
        FUN_14260c2a0(this);
    }
};

struct Base_1426c8340 {
    void* vftable;
    ~Base_1426c8340() {
        FUN_14260c030(this);
    }
};

struct HttpRequest_1426c8340 : public Base_1426c8340 {
    char unk08[0x215d0];
    Member_1426c8340 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    ~HttpRequest_1426c8340();
};

// src: PDB 1.10.155
HttpRequest_1426c8340::~HttpRequest_1426c8340() {
    vftable = &DAT_14306ef38;
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_1426c8340

// @f4 0x1426c83a0
namespace f4m_1426c83a0 {
extern "C" {
    extern void* DAT_14306ef38;
    void FUN_14260c2a0(void* p);
    void FUN_14260c030(void* p);
    void FUN_140003110(void* p);
}

struct Member_1426c83a0 {
    ~Member_1426c83a0() {
        FUN_14260c2a0(this);
    }
};

struct Base_1426c83a0 {
    void* vftable;
    ~Base_1426c83a0() {
        FUN_14260c030(this);
    }
};

struct HttpRequest_1426c83a0 : public Base_1426c83a0 {
    char unk08[0x215d0];
    Member_1426c83a0 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    ~HttpRequest_1426c83a0() {
        vftable = &DAT_14306ef38;
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor_1426c83a0(HttpRequest_1426c83a0* p, unsigned int flags) {
    p->~HttpRequest_1426c83a0();
    if (flags & 1) {
        FUN_140003110(p);
    }
    return p;
}
}   // namespace f4m_1426c83a0

// @f4 0x1426c8420
namespace f4m_1426c8420 {
struct GlobalInfo;

struct JsonBuilder
{
    char m_json[4096];
    char m_editionStack[24];
};

struct _FUN_1426d9f70
{
    const void* const* vftable;
    char gap_08[0x215d0];

    ~_FUN_1426d9f70();
    _FUN_1426d9f70(GlobalInfo* info, const char* url, void* callback);
};

struct GameAccountGameCodeAuthRequest : _FUN_1426d9f70
{
    JsonBuilder m_builder;

    GameAccountGameCodeAuthRequest(GlobalInfo& info, char* code, char* clientId, void* callback);
};

extern const void* const DAT_143072258[];

void FUN_142675f20(JsonBuilder* builder);
void FUN_142606a30(JsonBuilder* builder, const char* key, const char* value);
void FUN_142676060(JsonBuilder* builder);

// src: RTTI
GameAccountGameCodeAuthRequest::GameAccountGameCodeAuthRequest(GlobalInfo& info, char* code, char* clientId, void* callback)
    : _FUN_1426d9f70(&info, "/game-account/game-code-login", callback)
{
    vftable = DAT_143072258;
    FUN_142675f20(&m_builder);
    FUN_142606a30(&m_builder, "code", code);

    if (clientId != 0 && *clientId != 0)
        FUN_142606a30(&m_builder, "client_id", clientId);

    FUN_142676060(&m_builder);
}
}   // namespace f4m_1426c8420

// @f4 0x1426c84d0
namespace f4m_1426c84d0 {
extern "C" {
    extern void* DAT_14306ef38;
    void FUN_14260c2a0(void* p);
    void FUN_14260c030(void* p);
}

struct Member_1426c84d0 {
    ~Member_1426c84d0() {
        FUN_14260c2a0(this);
    }
};

struct Base_1426c84d0 {
    void* vftable;
    ~Base_1426c84d0() {
        FUN_14260c030(this);
    }
};

struct HttpRequest_1426c84d0 : public Base_1426c84d0 {
    char unk08[0x215d0];
    Member_1426c84d0 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    ~HttpRequest_1426c84d0();
};

// src: PDB 1.10.155
HttpRequest_1426c84d0::~HttpRequest_1426c84d0() {
    vftable = &DAT_14306ef38;
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_1426c84d0

// @f4 0x1426c8530
namespace f4m_1426c8530 {
extern "C" {
    extern void* DAT_14306ef38;
    void FUN_14260c2a0(void* p);
    void FUN_14260c030(void* p);
    void FUN_140003110(void* p);
}

struct Member_1426c8530 {
    ~Member_1426c8530() {
        FUN_14260c2a0(this);
    }
};

struct Base_1426c8530 {
    void* vftable;
    ~Base_1426c8530() {
        FUN_14260c030(this);
    }
};

struct HttpRequest_1426c8530 : public Base_1426c8530 {
    char unk08[0x215d0];
    Member_1426c8530 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    ~HttpRequest_1426c8530() {
        vftable = &DAT_14306ef38;
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor_1426c8530(HttpRequest_1426c8530* p, unsigned int flags) {
    p->~HttpRequest_1426c8530();
    if (flags & 1) {
        FUN_140003110(p);
    }
    return p;
}
}   // namespace f4m_1426c8530

// @f4 0x1426c85b0
namespace f4m_1426c85b0 {
// True for white space or a square bracket.
bool FUN_1426c85b0(char c)
{
    return isspace(c) || c == '[' || c == ']';
}
}   // namespace f4m_1426c85b0

// @f4 0x1426c85e0
namespace f4m_1426c85e0 {
// True for white space, a backslash or a double quote.
bool FUN_1426c85e0(char c)
{
    return isspace(c) || c == '\\' || c == '"';
}
}   // namespace f4m_1426c85e0

// @f4 0x1426c8610
namespace f4m_1426c8610 {
// True for white space or a comma.
bool FUN_1426c8610(char c)
{
    return isspace(c) || c == ',';
}
}   // namespace f4m_1426c8610

// @f4 0x1426c8640
namespace f4m_1426c8640 {
// True for white space, a backslash or a double quote.
bool FUN_1426c8640(char c)
{
    return isspace(c) || c == '\\' || c == '"';
}
}   // namespace f4m_1426c8640

// @f4 0x1426c8690
namespace f4m_1426c8690 {
struct JsonParser;
struct TextBuffer;
struct JsonReader
{
    const void* readerState;
    JsonParser* parser;
};
struct TextView
{
    const char* data;
    size_t size;
};

int32_t FUN_1426a0030(JsonParser* parser, const char* key, TextView* text);
void FUN_1426c9530(const TextView* text, TextBuffer* decoded);

bool FUN_1426c8690(const JsonReader* reader, const char* key, TextBuffer* decoded)
{
    TextView text = {};
    if (FUN_1426a0030(reader->parser, key, &text) == 0)
    {
        FUN_1426c9530(&text, decoded);
        return true;
    }
    return false;
}
}   // namespace f4m_1426c8690

// @f4 0x1426c86f0
namespace f4m_1426c86f0 {
struct Reader;
struct Record
{
    void* data;
    size_t size;
};

struct RecordReader
{
    void* dispatch;
    Reader* reader;
};

int FUN_1426a0030(Reader* reader, uint32_t recordIndex, Record* record);
void FUN_1426a1070(Record* record, void* output);

bool FUN_1426c86f0(RecordReader* source, uint32_t recordIndex, void* output)
{
    Record record = {};
    if (FUN_1426a0030(source->reader, recordIndex, &record) == 0)
    {
        FUN_1426a1070(&record, output);
        return true;
    }
    return false;
}
}   // namespace f4m_1426c86f0

// @f4 0x1426c8760
namespace f4m_1426c8760 {
// A borrowed byte range: not owned, just a pointer and a count.
struct StringRange {
    const char* data;
    uintptr_t length;
};

class LookupTable {
public:
    void* unk00;
    void* unk08;

    bool FUN_1426c8760(const char* key, void* dest);
};

int FUN_1426a0030(void* table, const char* key, StringRange* out);
void FUN_1426c9710(const StringRange* src, void* dest);

bool LookupTable::FUN_1426c8760(const char* key, void* dest)
{
    StringRange range = {};
    if (FUN_1426a0030(unk08, key, &range) == 0)
    {
        FUN_1426c9710(&range, dest);
        return true;
    }
    return false;
}
}   // namespace f4m_1426c8760

// @f4 0x1426c87c0
namespace f4m_1426c87c0 {
void FUN_1426c87e0(void* first, void* second, void* third, void* fourth, uint8_t fifth);

void FUN_1426c87c0(void* first, void* second, void* third, void* fourth)
{
    FUN_1426c87e0(first, second, third, fourth, 1);
}
}   // namespace f4m_1426c87c0

// @f4 0x1426c8970
namespace f4m_1426c8970 {
// FUN_1426c8970: reads one required member of a JSON object through a reader function. When the member is found it is
// handed to the reader and the reader's answer is returned; when it is missing, a "not found" message is reported and
// the error set. The reader context, the
// JSON value and the error are private stand-ins in own words.

struct JsonObject;
struct MessageSink;

struct JsonValue
{
    int32_t type;
};

typedef bool (*ReadFunction)(JsonValue* value, void* out, uint64_t* error, MessageSink* messages);

int FUN_14269fb10(JsonObject* object, const char* key, JsonValue** value);   // finds a member by name
void FUN_142694bc0(MessageSink* messages, const char* format, ...);         // reports a formatted message

struct JsonReader
{
    bool FUN_1426c8970(const char* key, ReadFunction read, void* out);

    const char* name;
    JsonObject* object;
    uint64_t* error;
    MessageSink* messages;
};

bool JsonReader::FUN_1426c8970(const char* key, ReadFunction read, void* out)
{
    JsonValue* value;
    if (FUN_14269fb10(object, key, &value) == 0)
        return read(value, out, error, messages);
    FUN_142694bc0(messages, "%s: \"%s\" not found in JSON", name, key);
    *error = 0x2000000000005;
    return false;
}
}   // namespace f4m_1426c8970

// @f4 0x1426c8a00
namespace f4m_1426c8a00 {
struct JsonValue
{
    int32_t type;
};

struct ReadStatus
{
    uint64_t code;
};

struct JsonReader
{
    const char* path;
    const JsonValue* object;
    ReadStatus* status;
    void* diagnostics;
};

typedef bool (*ReadProperty)(const JsonValue*, void*, ReadStatus*, void*);

int FUN_14269fb10(const JsonValue* object, const char* key, const JsonValue** value);
void FUN_142694bc0(void* diagnostics, const char* format, ...);

bool FUN_1426c8a00(JsonReader* reader, const char* key, ReadProperty read,
                   void* destination, bool optional, bool ignoreNull)
{
    const JsonValue* value;
    if (FUN_14269fb10(reader->object, key, &value) == 0)
    {
        if (!ignoreNull || value->type != 6)
            return read(value, destination, reader->status, reader->diagnostics);
    }
    else if (!optional)
    {
        FUN_142694bc0(reader->diagnostics, "%s: \"%s\" not found in JSON", reader->path, key);
        reader->status->code = 0x0002000000000005ULL;
    }
    return false;
}
}   // namespace f4m_1426c8a00

// @f4 0x1426c8aa0
namespace f4m_1426c8aa0 {
// Converts a named entitlement node by handing it to a caller-supplied
// conversion callback; reports a descriptive parse failure when the node
// cannot be found in the owning JSON document.

struct ElementNode;
struct FixedStringBuffer;

extern "C" {
// src: reasoned
int FUN_14269fb10(ElementNode* node, const char* name, ElementNode*& out);
void FUN_142694bc0(FixedStringBuffer* message, const char* format, const char* readerName, const char* fieldName);
extern const char DAT_14306a278[];
}

// src: reasoned
struct BNetError
{
    unsigned __int64 code;
};

// src: reasoned
struct ConversionContext
{
    const char* readerName;
    ElementNode* node;
    BNetError* status;
    FixedStringBuffer* message;
};

bool FUN_1426c8aa0(ConversionContext* self, const char* fieldName,
                   void (*convert)(void*, void*, BNetError*, FixedStringBuffer*),
                   void* value)
{
    ElementNode* node;

    if (FUN_14269fb10(self->node, fieldName, node) == 0)
    {
        convert(node, value, self->status, self->message);
        return self->status->code != 0 ? false : true;
    }

    FUN_142694bc0(self->message, DAT_14306a278, self->readerName, fieldName);
    self->status->code = 0x2000000000005ULL;
    return false;
}
}   // namespace f4m_1426c8aa0

// @f4 0x1426c8b30
namespace f4m_1426c8b30 {
// FUN_1426c8b30: reads one named member of a JSON object through a reader function. When the member is found it is
// handed to the reader (a null member is skipped when asked) and the read succeeds unless an error was recorded;
// when it is missing and not optional, a "not found" message is reported and the error set. The reader context, the
// JSON value and the error are private stand-ins in own words.

struct JsonObject;
struct MessageSink;

struct JsonValue
{
    int32_t type;
};

typedef void (*ReadFunction)(JsonValue* value, void* out, uint64_t* error, MessageSink* messages);

int FUN_14269fb10(JsonObject* object, const char* key, JsonValue** value);   // finds a member by name
void FUN_142694bc0(MessageSink* messages, const char* format, ...);         // reports a formatted message

struct JsonReader
{
    bool FUN_1426c8b30(const char* key, ReadFunction read, void* out, bool optional, bool skipNull);

    const char* name;
    JsonObject* object;
    uint64_t* error;
    MessageSink* messages;
};

bool JsonReader::FUN_1426c8b30(const char* key, ReadFunction read, void* out, bool optional, bool skipNull)
{
    JsonValue* value;
    if (FUN_14269fb10(object, key, &value) == 0)
    {
        if (skipNull && value->type == 6)
            return false;
        read(value, out, error, messages);
        return *error == 0;
    }
    if (!optional)
    {
        FUN_142694bc0(messages, "%s: \"%s\" not found in JSON", name, key);
        *error = 0x2000000000005;
    }
    return false;
}
}   // namespace f4m_1426c8b30

// @f4 0x1426c8be0
namespace f4m_1426c8be0 {
// FUN_1426c8be0: reads one required member of a JSON object through a reader function. When the member is found it is
// handed to the reader and the reader's answer is returned; when it is missing, a "not found" message is reported and
// the error set. The reader context, the
// JSON value and the error are private stand-ins in own words.

struct JsonObject;
struct MessageSink;

struct JsonValue
{
    int32_t type;
};

typedef bool (*ReadFunction)(JsonValue* value, void* out, uint64_t* error, MessageSink* messages);

int FUN_14269fb10(JsonObject* object, const char* key, JsonValue** value);   // finds a member by name
void FUN_142694bc0(MessageSink* messages, const char* format, ...);         // reports a formatted message

struct JsonReader
{
    bool FUN_1426c8be0(const char* key, ReadFunction read, void* out);

    const char* name;
    JsonObject* object;
    uint64_t* error;
    MessageSink* messages;
};

bool JsonReader::FUN_1426c8be0(const char* key, ReadFunction read, void* out)
{
    JsonValue* value;
    if (FUN_14269fb10(object, key, &value) == 0)
        return read(value, out, error, messages);
    FUN_142694bc0(messages, "%s: \"%s\" not found in JSON", name, key);
    *error = 0x2000000000005;
    return false;
}
}   // namespace f4m_1426c8be0

// @f4 0x1426c8c70
namespace f4m_1426c8c70 {
// FUN_1426c8c70: reads one named member of a JSON object through a reader function. When the member is found it is
// handed to the reader (a null member is skipped when asked) and the reader's answer is returned;
// when it is missing and not optional, a "not found" message is reported and the error set. The reader context, the
// JSON value and the error are private stand-ins in own words.

struct JsonObject;
struct MessageSink;

struct JsonValue
{
    int32_t type;
};

typedef bool (*ReadFunction)(JsonValue* value, void* out, uint64_t* error, MessageSink* messages);

int FUN_14269fb10(JsonObject* object, const char* key, JsonValue** value);   // finds a member by name
void FUN_142694bc0(MessageSink* messages, const char* format, ...);         // reports a formatted message

struct JsonReader
{
    bool FUN_1426c8c70(const char* key, ReadFunction read, void* out, bool optional, bool skipNull);

    const char* name;
    JsonObject* object;
    uint64_t* error;
    MessageSink* messages;
};

bool JsonReader::FUN_1426c8c70(const char* key, ReadFunction read, void* out, bool optional, bool skipNull)
{
    JsonValue* value;
    if (FUN_14269fb10(object, key, &value) == 0)
    {
        if (skipNull && value->type == 6)
            return false;
        return read(value, out, error, messages);
    }
    if (!optional)
    {
        FUN_142694bc0(messages, "%s: \"%s\" not found in JSON", name, key);
        *error = 0x2000000000005;
    }
    return false;
}
}   // namespace f4m_1426c8c70

// @f4 0x1426c8d10
namespace f4m_1426c8d10 {
// FUN_1426c8d10: reads one required member of a JSON object through a reader function. When the member is found it is
// handed to the reader and the reader's answer is returned; when it is missing, a "not found" message is reported and
// the error set. The reader context, the
// JSON value and the error are private stand-ins in own words.

struct JsonObject;
struct MessageSink;

struct JsonValue
{
    int32_t type;
};

typedef bool (*ReadFunction)(JsonValue* value, void* out, uint64_t* error, MessageSink* messages);

int FUN_14269fb10(JsonObject* object, const char* key, JsonValue** value);   // finds a member by name
void FUN_142694bc0(MessageSink* messages, const char* format, ...);         // reports a formatted message

struct JsonReader
{
    bool FUN_1426c8d10(const char* key, ReadFunction read, void* out);

    const char* name;
    JsonObject* object;
    uint64_t* error;
    MessageSink* messages;
};

bool JsonReader::FUN_1426c8d10(const char* key, ReadFunction read, void* out)
{
    JsonValue* value;
    if (FUN_14269fb10(object, key, &value) == 0)
        return read(value, out, error, messages);
    FUN_142694bc0(messages, "%s: \"%s\" not found in JSON", name, key);
    *error = 0x2000000000005;
    return false;
}
}   // namespace f4m_1426c8d10

// @f4 0x1426c8da0
namespace f4m_1426c8da0 {
// FUN_1426c8da0: reads one named member of a JSON object through a reader function. When the member is found it is
// handed to the reader (a null member is skipped when asked) and the reader's answer is returned;
// when it is missing and not optional, a "not found" message is reported and the error set. The reader context, the
// JSON value and the error are private stand-ins in own words.

struct JsonObject;
struct MessageSink;

struct JsonValue
{
    int32_t type;
};

typedef bool (*ReadFunction)(JsonValue* value, void* out, uint64_t* error, MessageSink* messages);

int FUN_14269fb10(JsonObject* object, const char* key, JsonValue** value);   // finds a member by name
void FUN_142694bc0(MessageSink* messages, const char* format, ...);         // reports a formatted message

struct JsonReader
{
    bool FUN_1426c8da0(const char* key, ReadFunction read, void* out, bool optional, bool skipNull);

    const char* name;
    JsonObject* object;
    uint64_t* error;
    MessageSink* messages;
};

bool JsonReader::FUN_1426c8da0(const char* key, ReadFunction read, void* out, bool optional, bool skipNull)
{
    JsonValue* value;
    if (FUN_14269fb10(object, key, &value) == 0)
    {
        if (skipNull && value->type == 6)
            return false;
        return read(value, out, error, messages);
    }
    if (!optional)
    {
        FUN_142694bc0(messages, "%s: \"%s\" not found in JSON", name, key);
        *error = 0x2000000000005;
    }
    return false;
}
}   // namespace f4m_1426c8da0

// @f4 0x1426c8e40
namespace f4m_1426c8e40 {
struct JsonValue;
struct JsonReaderLog;

struct JsonReadError
{
    static const uint64_t MissingKey = 0x0002000000000005ULL;
    uint64_t code;
};

struct JsonReader
{
    const char* context;
    const JsonValue* object;
    JsonReadError* error;
    JsonReaderLog* log;
};

typedef bool (*ReadProperty)(const JsonValue* value, void* destination,
                             JsonReadError* error, JsonReaderLog* log);

int FUN_14269fb10(const JsonValue* object, const char* key, const JsonValue** value);
void FUN_142694bc0(JsonReaderLog* log, const char* format, ...);

bool FUN_1426c8e40(JsonReader* reader, const char* key, ReadProperty read, void* destination)
{
    const JsonValue* value;
    if (FUN_14269fb10(reader->object, key, &value) == 0)
    {
        return read(value, destination, reader->error, reader->log);
    }

    FUN_142694bc0(reader->log, "%s: \"%s\" not found in JSON", reader->context, key);
    reader->error->code = JsonReadError::MissingKey;
    return false;
}
}   // namespace f4m_1426c8e40

// @f4 0x1426c8ed0
namespace f4m_1426c8ed0 {
// FUN_1426c8ed0: reads one named member of a JSON object through a reader function. When the member is found it is
// handed to the reader (a null member is skipped when asked) and the reader's answer is returned;
// when it is missing and not optional, a "not found" message is reported and the error set. The reader context, the
// JSON value and the error are private stand-ins in own words.

struct JsonObject;
struct MessageSink;

struct JsonValue
{
    int32_t type;
};

typedef bool (*ReadFunction)(JsonValue* value, void* out, uint64_t* error, MessageSink* messages);

int FUN_14269fb10(JsonObject* object, const char* key, JsonValue** value);   // finds a member by name
void FUN_142694bc0(MessageSink* messages, const char* format, ...);         // reports a formatted message

struct JsonReader
{
    bool FUN_1426c8ed0(const char* key, ReadFunction read, void* out, bool optional, bool skipNull);

    const char* name;
    JsonObject* object;
    uint64_t* error;
    MessageSink* messages;
};

bool JsonReader::FUN_1426c8ed0(const char* key, ReadFunction read, void* out, bool optional, bool skipNull)
{
    JsonValue* value;
    if (FUN_14269fb10(object, key, &value) == 0)
    {
        if (skipNull && value->type == 6)
            return false;
        return read(value, out, error, messages);
    }
    if (!optional)
    {
        FUN_142694bc0(messages, "%s: \"%s\" not found in JSON", name, key);
        *error = 0x2000000000005;
    }
    return false;
}
}   // namespace f4m_1426c8ed0

// @f4 0x1426c8f70
namespace f4m_1426c8f70 {
struct Arg;
void FUN_1426c8f90(Arg* a, Arg* b, Arg* c, Arg* d, bool flag);

// Forwards the call with the flag off.
void FUN_1426c8f70(Arg* a, Arg* b, Arg* c, Arg* d)
{
    FUN_1426c8f90(a, b, c, d, false);
}
}   // namespace f4m_1426c8f70
