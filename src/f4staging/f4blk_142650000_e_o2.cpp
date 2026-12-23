// src/f4staging/f4blk_142650000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x14265e330
namespace f4m_14265e330 {
extern void* FUN_14267f480(void* a1);

class DataContainer {
public:
    void* FUN_14265e330();
};

void* DataContainer::FUN_14265e330()
{
    void* data = *reinterpret_cast<void**>(reinterpret_cast<uintptr_t>(this) + 0x22648);
    if (data != nullptr) {
        return reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(data) + 0x258);
    }
    return FUN_14267f480(this);
}
}   // namespace f4m_14265e330

// @f4 0x14265e350
namespace f4m_14265e350 {
extern uint8_t DAT_14305c3a0;

struct GameData_14265e350 {
    uint8_t unk22648[0x258];
};

void* FUN_14267f480(void* gameData, int index);

void* FUN_14265e350(GameData_14265e350* gameData, int index)
{
    if (index == 0x191)
        return &DAT_14305c3a0;

    void* result = *(void**)(gameData->unk22648 + 0x22648);
    if (result != 0)
        return (char*)result + 0x258;

    return FUN_14267f480(gameData, index);
}
}   // namespace f4m_14265e350

// @f4 0x14265e380
namespace f4m_14265e380 {
struct StandInStruct {
    uint8_t pad0[0x215d8];
    void* field215d8;
    uint8_t pad215e0[0x8];
    void* field215e8;
    uint8_t pad215f0[0x8];
    void* field215f8;
};

void* FUN_14265e380(StandInStruct* obj)
{
    void* rax = obj->field215d8;
    if (obj->field215e8 != rax) {
        return rax;
    }
    return &obj->field215f8;
}
}   // namespace f4m_14265e380

// @f4 0x14265e3a0
namespace f4m_14265e3a0 {
struct StandInStruct {
    uint8_t pad0[0x215f0];
    void* field;
};

void* FUN_14265e3a0(StandInStruct* obj)
{
    return obj->field;
}
}   // namespace f4m_14265e3a0

// @f4 0x14265e3b0
namespace f4m_14265e3b0 {
// Answers the block's secondary link.
void* FUN_14265e3b0(void** block)
{
    return block[1];
}
}   // namespace f4m_14265e3b0

// @f4 0x14265e3c0
namespace f4m_14265e3c0 {
struct Object {
    uint8_t pad0[0x22648];
    void** ptrArray;
};

void* FUN_14265e3c0(Object* obj)
{
    return obj->ptrArray[1];
}
}   // namespace f4m_14265e3c0

// @f4 0x14265e3d0
namespace f4m_14265e3d0 {
struct Object {
    uint8_t pad0[0x22660];
    void* field;
};

void* FUN_14265e3d0(Object* obj)
{
    return obj->field;
}
}   // namespace f4m_14265e3d0

// @f4 0x14265e3e0
namespace f4m_14265e3e0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint8_t unk30;
};

void* FUN_14265e3e0(UnkObject* self) {
    return &self->unk30;
}
}   // namespace f4m_14265e3e0

// @f4 0x14265e3f0
namespace f4m_14265e3f0 {
uint32_t FUN_14265e3f0(const void* self)
{
    return *reinterpret_cast<const uint8_t*>(static_cast<const unsigned char*>(self) + 0x128);
}
}   // namespace f4m_14265e3f0

// @f4 0x14265e400
namespace f4m_14265e400 {
// src: reasoned name
struct Item {
    char unknown000[1];
};

// Two item pointers and inline storage.  src: reasoned name
struct Slots {
    char unknown000[0xa8];
    Item* first;
    char unknown0b0[0x8];
    Item* other;
    char unknown0c0[0x8];
    Item storage;

    Item* FUN_14265e400();
};

// The first item, or the inline storage when both pointers agree.
Item* Slots::FUN_14265e400()
{
    return other != first ? first : &storage;
}
}   // namespace f4m_14265e400

// @f4 0x14265e420
namespace f4m_14265e420 {
struct StandInStruct {
    void* field0;
    uint8_t pad8[0x8];
    void* field10;
    uint8_t pad18[0x8];
    void* field20;
};

void* FUN_14265e420(StandInStruct* obj)
{
    void* rax = obj->field0;
    if (obj->field10 != rax) {
        return rax;
    }
    return &obj->field20;
}
}   // namespace f4m_14265e420

// @f4 0x14265e430
namespace f4m_14265e430 {
// src: reasoned name
struct Item {
    char unknown000[1];
};

// Two item pointers and inline storage.  src: reasoned name
struct Slots {
    char unknown000[0x48];
    Item* first;
    char unknown050[0x8];
    Item* other;
    char unknown060[0x8];
    Item storage;

    Item* FUN_14265e430();
};

// The first item, or the inline storage when both pointers agree.
Item* Slots::FUN_14265e430()
{
    return other != first ? first : &storage;
}
}   // namespace f4m_14265e430

// @f4 0x14265e440
namespace f4m_14265e440 {
struct Object;

struct Object
{
    uint8_t pad0[0x22658];
    unsigned char m22658; // +0x22658
};

void FUN_14264bd50(void*);

void FUN_14265e440(Object* apArg1)
{
    FUN_14264bd50(&apArg1->m22658);
}
}   // namespace f4m_14265e440

// @f4 0x14265e450
namespace f4m_14265e450 {
void FUN_14260caf0(void* apArg1);

void FUN_14265e450(void* apArg1)
{
    apArg1 = *(void**)((char*)apArg1 + 0x22648);
    if (*(void**)((char*)apArg1 + 0x250) != nullptr)
        return;

    apArg1 = (char*)apArg1 + 0x248;
    *(void**)((char*)apArg1 + 8) = nullptr;
    *((char*)apArg1 + 0x10) = 0;
    FUN_14260caf0(apArg1);
}
}   // namespace f4m_14265e450

// @f4 0x14265e480
namespace f4m_14265e480 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void* unk28;
};

void FUN_14265e480(UnkObject* self, void* value) {
    self->unk28 = value;
}
}   // namespace f4m_14265e480

// @f4 0x14265e490
namespace f4m_14265e490 {
struct Nested {
    uint8_t unknown000[0x28];
    void* unknown028;
};

struct Object {
    uint8_t unknown000[0x22648];
    Nested* unknown22648;
};

void FUN_14265d950(void* target, Nested** field, void* value, void* context, int flags);

void* FUN_14265e490(Object* object, void* target, void* value, void* context)
{
    object->unknown22648->unknown028 = value;
    FUN_14265d950(target, &object->unknown22648, value, context, 0);
    return target;
}
}   // namespace f4m_14265e490

// @f4 0x14265e4d0
namespace f4m_14265e4d0 {
struct Object
{
    uint8_t pad0[0x22648];
    void** vtable;
};

void FUN_14265e4d0(Object* obj, void* value)
{
    obj->vtable[1] = value;
}
}   // namespace f4m_14265e4d0

// @f4 0x14265e630
namespace f4m_14265e630 {
void FUN_14265e630(void* rcx, void* rdx)
{
    *(void**)((uintptr_t)rcx + 0x22660) = rdx;
}
}   // namespace f4m_14265e630

// @f4 0x14265e640
namespace f4m_14265e640 {
struct Object;

struct Object
{
    uint8_t pad0[0x30];
    unsigned char m30; // +0x30
};

void FUN_1425fc200(void*);

void FUN_14265e640(Object* apArg1)
{
    FUN_1425fc200(&apArg1->m30);
}
}   // namespace f4m_14265e640

// @f4 0x14265e650
namespace f4m_14265e650 {
struct Object_14265e650
{
    uint64_t value; // 0x00
};

// Returns the 64-bit field at offset 0x0.
uint64_t FUN_14265e650(const Object_14265e650* object)
{
    return object->value;
}
}   // namespace f4m_14265e650

// @f4 0x14265e660
namespace f4m_14265e660 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_14265e660(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_14265e660

// @f4 0x14265e6a0
namespace f4m_14265e6a0 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_14265e6a0(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_14265e6a0

// @f4 0x14265e7d0
namespace f4m_14265e7d0 {
extern "C" {
    extern void* DAT_1430593a8;
    void FUN_14260c2a0(void* p);
    void FUN_14260c030(void* p);
}

struct Member_14265e7d0 {
    ~Member_14265e7d0() {
        FUN_14260c2a0(this);
    }
};

struct Base_14265e7d0 {
    void* vftable;
    ~Base_14265e7d0() {
        FUN_14260c030(this);
    }
};

struct HttpRequest_14265e7d0 : public Base_14265e7d0 {
    char unk08[0x215d0];
    Member_14265e7d0 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    ~HttpRequest_14265e7d0();
};

// src: PDB 1.10.155
HttpRequest_14265e7d0::~HttpRequest_14265e7d0() {
    vftable = &DAT_1430593a8;
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_14265e7d0

// @f4 0x14265e830
namespace f4m_14265e830 {
extern "C" {
    extern void* DAT_1430593a8;
    void FUN_14260c2a0(void* p);
    void FUN_14260c030(void* p);
    void FUN_140003110(void* p);
}

struct Member_14265e830 {
    ~Member_14265e830() {
        FUN_14260c2a0(this);
    }
};

struct Base_14265e830 {
    void* vftable;
    ~Base_14265e830() {
        FUN_14260c030(this);
    }
};

struct HttpRequest_14265e830 : public Base_14265e830 {
    char unk08[0x215d0];
    Member_14265e830 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    ~HttpRequest_14265e830() {
        vftable = &DAT_1430593a8;
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor_14265e830(HttpRequest_14265e830* p, unsigned int flags) {
    p->~HttpRequest_14265e830();
    if (flags & 1) {
        FUN_140003110(p);
    }
    return p;
}
}   // namespace f4m_14265e830

// @f4 0x14265e8b0
namespace f4m_14265e8b0 {
struct HttpResp_14264ce70
{
    int uiUnknown00; // meaning unknown
    int httpStatus;
};

namespace bnet
{
    enum BNetError : uint64_t;

    class BaseCallback
    {
    public:
        virtual ~BaseCallback();
    };

    class ResendVerificationCallback : public BaseCallback
    {
    public:
        uint64_t operationId;
        bool m_dataSet;
        bool valid;
        BNetError result;
    };

    // Owner of a callback; moving it hands over the object and its deleter.
    template<class T> struct UniquePtr
    {
        T* pObject;
        void (*pDeleter)(void*);
        template<class U> UniquePtr(UniquePtr<U>&& kOther)
        {
            pObject = kOther.pObject;
            pDeleter = kOther.pDeleter;
            kOther.pObject = 0;
            kOther.pDeleter = 0;
        }
        ~UniquePtr()
        {
            if (pDeleter)
                pDeleter(pObject);
            pObject = 0;
        }
    };

    typedef UniquePtr<BaseCallback> CallbackOwner;

    // Field names are inferred from construction, append and destruction.
    template<class T, size_t N> struct FixedStorage
    {
        T* first;
        T* last;
        T* limit;
        size_t length;
        T local[N]; // Inline elements used until the container grows.
    };

    template<class T> struct OptionalValue
    {
        T value;
        bool present;
    };

    struct HttpHeader
    {
        FixedStorage<wchar_t, 48> name;
        FixedStorage<wchar_t, 4048> value;
    };

    struct JsonLevel
    {
        int kind;
        bool needsComma;
    };

    class BaseHttpRequest
    {
    public:
        virtual ~BaseHttpRequest();
        // Slot 8 reads the error recorded by the request. Method names are inferred.
        virtual BNetError GetError();
        virtual void UnknownVirtual10();
        virtual CallbackOwner HandleResponse(HttpResp_14264ce70& response, void* pUnknown) = 0;
        virtual CallbackOwner FinishWithError(BNetError result) = 0;
        virtual const char* UnknownVirtual28(int httpStatus, int platformStatus);
        virtual void UnknownVirtual30(const char* pMessage);

        OptionalValue<unsigned> service;
        OptionalValue<FixedStorage<char, 128> > host;
        uint16_t port;
        OptionalValue<FixedStorage<char, 128> > uiUnknownC0; // meaning unknown
        void* connectionProvider;
        uint64_t uiUnknown170; // meaning unknown
        void* session;
        void* connection;
        bool secure;
        uint64_t connectionResult;
        unsigned uiUnknown198; // meaning unknown
        FixedStorage<wchar_t, 2000> url;
        FixedStorage<const wchar_t*, 3> acceptedTypes;
        FixedStorage<HttpHeader, 16> headers;
        bool uiUnknown215B8; // meaning unknown
        const void* context;
        bool uiUnknown215C8; // meaning unknown
        bool uiUnknown215C9; // meaning unknown
        int64_t deadline;
    };

    template<class C> class HttpRequest : public BaseHttpRequest
    {
    public:
        virtual CallbackOwner FinishWithError(BNetError result);
        FixedStorage<char, 4096> json;
        FixedStorage<JsonLevel, 6> levels;
        UniquePtr<C> callbackOwner;
    };

    class CheckEmailRequest : public HttpRequest<ResendVerificationCallback>
    {
    public:
        virtual CallbackOwner HandleResponse(HttpResp_14264ce70& response, void* pUnknown);
    };
}

// Placeholder class from the symbol map; its handler works on the request object itself.
struct ReqHandler_14264ce70
{
    void OnHttpError(HttpResp_14264ce70* pResponse);
};
int FUN_142682670(HttpResp_14264ce70* pResponse);
bnet::BNetError FUN_142679c70(int httpStatus, int platformStatus);
bool FUN_142682e30(HttpResp_14264ce70* pResponse);
void* FUN_142682760(HttpResp_14264ce70* pResponse);
int FUN_14269f780(void* pJson, const char* pKey, bool* pValue);

// src: RTTI bnet::CheckEmailRequest, virtual slot 3 (method name inferred from the sibling request classes)
bnet::CallbackOwner bnet::CheckEmailRequest::HandleResponse(HttpResp_14264ce70& response, void* pUnknown)
{
    reinterpret_cast<ReqHandler_14264ce70*>(this)->OnHttpError(&response);
    int httpStatus = response.httpStatus;
    BNetError result = FUN_142679c70(httpStatus, FUN_142682670(&response));
    if (FUN_142682e30(&response) && result != (BNetError)0x400000000001dULL && result != (BNetError)0x4000000000020ULL)
    {
        ResendVerificationCallback* current = callbackOwner.pObject;
        current->m_dataSet = true;
        current->valid = false;
        return FinishWithError(result);
    }
    bool valid;
    if (FUN_14269f780(FUN_142682760(&response), "valid", &valid))
    {
        UnknownVirtual30("\"status\" not found in JSON");
        ResendVerificationCallback* current = callbackOwner.pObject;
        current->m_dataSet = true;
        current->valid = false;
        return FinishWithError((BNetError)0x2000000000005ULL);
    }
    ResendVerificationCallback* current = callbackOwner.pObject;
    current->m_dataSet = true;
    current->valid = valid;
    callbackOwner.pObject->result = (BNetError)0;
    return static_cast<UniquePtr<ResendVerificationCallback>&&>(callbackOwner);
}
}   // namespace f4m_14265e8b0

// @f4 0x14265e9f0
namespace f4m_14265e9f0 {
// bnet::Url, named after its destructor.
class FUN_14260c320;
typedef FUN_14260c320 Url;

void FUN_142684270(Url* url, const char* text);
void FUN_142684860(Url* url, const char* segment);

class FUN_14260c320
{
public:
    FUN_14260c320(const char* text) { FUN_142684270(this, text); }
    ~FUN_14260c320();

    char* first;
    char* last;
    char* limit;
    uint64_t length;
    char local[4000];
    char delimiters[2];
};

namespace bnet
{
// The original function is local to its source file; this namespace stands in for that file.
namespace CheckEmailFile
{
// src: PDB 1.10.155 0x14265e9f0
Url BuildUrl(const char* email)
{
    Url url("/accounts/check_email");
    FUN_142684860(&url, email);
    return url;
}
}
}
}   // namespace f4m_14265e9f0

// @f4 0x14265ea50
namespace f4m_14265ea50 {
namespace FUN_14260aed0 {

struct JsonWriter {
    uint8_t ucPad00[0x08];
};

class HttpRequestBase {
public:
    uint8_t ucPad08[0x215d0];
    JsonWriter kWriter;

    HttpRequestBase(
        uint32_t auiMethod,
        const char* apHost,
        const char* apPath,
        uint32_t auiFlag1,
        const char* apToken,
        bool abFlag2);
    virtual ~HttpRequestBase();
};

}  // namespace FUN_14260aed0

void FUN_14267e850(FUN_14260aed0::HttpRequestBase* apThis);
void FUN_14267e8d0(FUN_14260aed0::HttpRequestBase* apThis, const char* apContentType);
void FUN_142675f20(FUN_14260aed0::JsonWriter* apWriter);
void FUN_142606a30(FUN_14260aed0::JsonWriter* apWriter, const char* apKey, const char* apValue);
void FUN_142676060(FUN_14260aed0::JsonWriter* apWriter);

namespace bnet {

// src: RTTI ??_7RecoverPasswordRequest@bnet@@6B@
class RecoverPasswordRequest : public FUN_14260aed0::HttpRequestBase {
public:
    RecoverPasswordRequest(const char* apHost, const char* apUsername, const char* apToken);
    virtual ~RecoverPasswordRequest();
};

RecoverPasswordRequest::RecoverPasswordRequest(
    const char* apHost,
    const char* apUsername,
    const char* apToken)
    : HttpRequestBase(1, apHost, "/accounts/recover/password", 1, apToken, false) {
    FUN_14267e850(this);
    FUN_14267e8d0(this, "application/json");
    FUN_142675f20(&kWriter);
    FUN_142606a30(&kWriter, "username", apUsername);
    FUN_142676060(&kWriter);
}

}  // namespace bnet
}   // namespace f4m_14265ea50

// @f4 0x14265eb00
namespace f4m_14265eb00 {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

namespace FUN_14260aed0 {

struct JsonWriter {
    uint8_t ucPad00[0x08];
};

class HttpRequestBase {
public:
    uint8_t ucPad08[0x215d0];
    JsonWriter kWriter;

    HttpRequestBase(
        uint32_t auiMethod,
        const char* apHost,
        const char* apPath,
        uint32_t auiFlag1,
        const char* apToken,
        bool abFlag2);
    virtual ~HttpRequestBase();
};

}  // namespace FUN_14260aed0

void FUN_14267e850(FUN_14260aed0::HttpRequestBase* apThis);
void FUN_14267e8d0(FUN_14260aed0::HttpRequestBase* apThis, const char* apContentType);
void FUN_142675f20(FUN_14260aed0::JsonWriter* apWriter);
void FUN_142606a30(FUN_14260aed0::JsonWriter* apWriter, const char* apKey, const char* apValue);
void FUN_142676060(FUN_14260aed0::JsonWriter* apWriter);

namespace bnet {

// src: RTTI ??_7RecoverPasswordRequest@bnet@@6B@
class RecoverUsernameRequest : public FUN_14260aed0::HttpRequestBase {
public:
    RecoverUsernameRequest(const char* apHost, const char* apUsername, const char* apToken);
    virtual ~RecoverUsernameRequest();
};

RecoverUsernameRequest::RecoverUsernameRequest(
    const char* apHost,
    const char* apUsername,
    const char* apToken)
    : HttpRequestBase(1, apHost, "/accounts/recover/username", 1, apToken, false) {
    FUN_14267e850(this);
    FUN_14267e8d0(this, "application/json");
    FUN_142675f20(&kWriter);
    FUN_142606a30(&kWriter, "email_address", apUsername);
    FUN_142676060(&kWriter);
}

}  // namespace bnet
}   // namespace f4m_14265eb00

// @f4 0x14265ebb0
namespace f4m_14265ebb0 {
extern "C" {
    extern void* DAT_143050228;
    void FUN_14260c2a0(void* p);
    void FUN_14260c030(void* p);
}

struct Member_14265ebb0 {
    ~Member_14265ebb0() {
        FUN_14260c2a0(this);
    }
};

struct Base_14265ebb0 {
    void* vftable;
    ~Base_14265ebb0() {
        FUN_14260c030(this);
    }
};

struct HttpRequest_14265ebb0 : public Base_14265ebb0 {
    char unk08[0x215d0];
    Member_14265ebb0 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    ~HttpRequest_14265ebb0();
};

// src: PDB 1.10.155
HttpRequest_14265ebb0::~HttpRequest_14265ebb0() {
    vftable = &DAT_143050228;
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_14265ebb0

// @f4 0x14265ec10
namespace f4m_14265ec10 {
extern "C" {
    extern void* DAT_143050228;
    void FUN_14260c2a0(void* p);
    void FUN_14260c030(void* p);
}

struct Member_14265ec10 {
    ~Member_14265ec10() {
        FUN_14260c2a0(this);
    }
};

struct Base_14265ec10 {
    void* vftable;
    ~Base_14265ec10() {
        FUN_14260c030(this);
    }
};

struct HttpRequest_14265ec10 : public Base_14265ec10 {
    char unk08[0x215d0];
    Member_14265ec10 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    ~HttpRequest_14265ec10();
};

// src: PDB 1.10.155
HttpRequest_14265ec10::~HttpRequest_14265ec10() {
    vftable = &DAT_143050228;
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_14265ec10

// @f4 0x14265ec70
namespace f4m_14265ec70 {
extern "C" {
    extern void* DAT_143050228;
    void FUN_14260c2a0(void* p);
    void FUN_14260c030(void* p);
    void FUN_140003110(void* p);
}

struct Member_14265ec70 {
    ~Member_14265ec70() {
        FUN_14260c2a0(this);
    }
};

struct Base_14265ec70 {
    void* vftable;
    ~Base_14265ec70() {
        FUN_14260c030(this);
    }
};

struct HttpRequest_14265ec70 : public Base_14265ec70 {
    char unk08[0x215d0];
    Member_14265ec70 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    ~HttpRequest_14265ec70() {
        vftable = &DAT_143050228;
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor_14265ec70(HttpRequest_14265ec70* p, unsigned int flags) {
    p->~HttpRequest_14265ec70();
    if (flags & 1) {
        FUN_140003110(p);
    }
    return p;
}
}   // namespace f4m_14265ec70

// @f4 0x14265ecf0
namespace f4m_14265ecf0 {
extern "C" {
    extern void* DAT_143050228;
    void FUN_14260c2a0(void* p);
    void FUN_14260c030(void* p);
    void FUN_140003110(void* p);
}

struct Member_14265ecf0 {
    ~Member_14265ecf0() {
        FUN_14260c2a0(this);
    }
};

struct Base_14265ecf0 {
    void* vftable;
    ~Base_14265ecf0() {
        FUN_14260c030(this);
    }
};

struct HttpRequest_14265ecf0 : public Base_14265ecf0 {
    char unk08[0x215d0];
    Member_14265ecf0 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    ~HttpRequest_14265ecf0() {
        vftable = &DAT_143050228;
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor_14265ecf0(HttpRequest_14265ecf0* p, unsigned int flags) {
    p->~HttpRequest_14265ecf0();
    if (flags & 1) {
        FUN_140003110(p);
    }
    return p;
}
}   // namespace f4m_14265ecf0

// @f4 0x14265ed70
namespace f4m_14265ed70 {
// src: RTTI (bnet::RecoverPasswordRequest, virtual function slot 3)

struct bnet_RecoverPasswordResult {
    void* object;
    void* owner;
};

struct bnet_RecoverPasswordSource {
    uint8_t unknown00[4];
    uint32_t field04;
};

struct bnet_RecoverPasswordResponse {
    uint8_t unknown00[0x18];
    uint64_t handle;
};

class bnet_RecoverPasswordRequest {
public:
    virtual void dummy0();
    virtual void dummy1();
    virtual void dummy2();
    virtual void dummy3();
    virtual void SendResult(bnet_RecoverPasswordResult* result, uint64_t handle);

    uint8_t unknown00[0x22648 - 8];
    bnet_RecoverPasswordResponse* response;
    bnet_RecoverPasswordResponse* owner;
};

void FUN_14260f250(bnet_RecoverPasswordRequest* self, bnet_RecoverPasswordSource* source,
                   bnet_RecoverPasswordSource* source2, void* context, int flags);
uint32_t FUN_142682670(bnet_RecoverPasswordSource* source);
uint64_t FUN_142679c70(uint32_t first, uint32_t second);
bool FUN_142682e30(bnet_RecoverPasswordSource* source);

bnet_RecoverPasswordResult* FUN_14265ed70(bnet_RecoverPasswordRequest* self,
                                          bnet_RecoverPasswordResult* result,
                                          bnet_RecoverPasswordSource* source,
                                          void* context)
{
    FUN_14260f250(self, source, source, context, 0);

    uint32_t id = source->field04;
    uint32_t value = FUN_142682670(source);
    uint64_t handle = FUN_142679c70(id, value);

    if (FUN_142682e30(source)) {
        self->SendResult(result, handle);
    } else {
        self->response->handle = handle;
        result->object = self->response;
        result->owner = self->owner;
        self->response = 0;
        self->owner = 0;
    }

    return result;
}
}   // namespace f4m_14265ed70

// @f4 0x14265ee30
namespace f4m_14265ee30 {
// src: RTTI (bnet::RecoverPasswordRequest, virtual function slot 3)

struct bnet_RecoverPasswordResult {
    void* object;
    void* owner;
};

struct bnet_RecoverPasswordSource {
    uint8_t unknown00[4];
    uint32_t field04;
};

struct bnet_RecoverPasswordResponse {
    uint8_t unknown00[0x18];
    uint64_t handle;
};

class bnet_RecoverPasswordRequest {
public:
    virtual void dummy0();
    virtual void dummy1();
    virtual void dummy2();
    virtual void dummy3();
    virtual void SendResult(bnet_RecoverPasswordResult* result, uint64_t handle);

    uint8_t unknown00[0x22648 - 8];
    bnet_RecoverPasswordResponse* response;
    bnet_RecoverPasswordResponse* owner;
};

void FUN_14260f250(bnet_RecoverPasswordRequest* self, bnet_RecoverPasswordSource* source,
                   bnet_RecoverPasswordSource* source2, void* context, int flags);
uint32_t FUN_142682670(bnet_RecoverPasswordSource* source);
uint64_t FUN_142679c70(uint32_t first, uint32_t second);
bool FUN_142682e30(bnet_RecoverPasswordSource* source);

bnet_RecoverPasswordResult* FUN_14265ee30(bnet_RecoverPasswordRequest* self,
                                          bnet_RecoverPasswordResult* result,
                                          bnet_RecoverPasswordSource* source,
                                          void* context)
{
    FUN_14260f250(self, source, source, context, 0);

    uint32_t id = source->field04;
    uint32_t value = FUN_142682670(source);
    uint64_t handle = FUN_142679c70(id, value);

    if (FUN_142682e30(source)) {
        self->SendResult(result, handle);
    } else {
        self->response->handle = handle;
        result->object = self->response;
        result->owner = self->owner;
        self->response = 0;
        self->owner = 0;
    }

    return result;
}
}   // namespace f4m_14265ee30

// @f4 0x14265efc0
namespace f4m_14265efc0 {
extern "C" {
    extern void* DAT_143050228;
    void FUN_14260c2a0(void* p);
    void FUN_14260c030(void* p);
}

struct Member_14265efc0 {
    ~Member_14265efc0() {
        FUN_14260c2a0(this);
    }
};

struct Base_14265efc0 {
    void* vftable;
    ~Base_14265efc0() {
        FUN_14260c030(this);
    }
};

struct HttpRequest_14265efc0 : public Base_14265efc0 {
    char unk08[0x215d0];
    Member_14265efc0 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    ~HttpRequest_14265efc0();
};

// src: PDB 1.10.155
HttpRequest_14265efc0::~HttpRequest_14265efc0() {
    vftable = &DAT_143050228;
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_14265efc0
