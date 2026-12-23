// src/f4staging/f4blk_1426c0000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1426c4060
namespace f4m_1426c4060 {
extern "C" void FUN_1426501b0(void* self, void* src);

struct Obj_1426c4060 {
    uint8_t unk000[0x470];
    uint32_t unk470;
    uint8_t unk474[4];
    uint8_t unk478;
};

extern "C" Obj_1426c4060* FUN_1426c4060(Obj_1426c4060* self, Obj_1426c4060* src, uint8_t* flag)
{
    FUN_1426501b0(self, src);
    self->unk470 = src->unk470;
    self->unk478 = *flag;
    return self;
}
}   // namespace f4m_1426c4060

// @f4 0x1426c40b0
namespace f4m_1426c40b0 {
extern "C" {
    extern void* DAT_143071078;
    void FUN_14260c2a0(void* p);
    void FUN_14260c030(void* p);
}

struct Member_1426c40b0 {
    ~Member_1426c40b0() {
        FUN_14260c2a0(this);
    }
};

struct Base_1426c40b0 {
    void* vftable;
    ~Base_1426c40b0() {
        FUN_14260c030(this);
    }
};

struct HttpRequest_1426c40b0 : public Base_1426c40b0 {
    char unk08[0x215d0];
    Member_1426c40b0 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    ~HttpRequest_1426c40b0();
};

// src: PDB 1.10.155
HttpRequest_1426c40b0::~HttpRequest_1426c40b0() {
    vftable = &DAT_143071078;
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_1426c40b0

// @f4 0x1426c4110
namespace f4m_1426c4110 {
extern "C" {
    extern void* DAT_143071078;
    void FUN_14260c2a0(void* p);
    void FUN_14260c030(void* p);
}

struct Member_1426c4110 {
    ~Member_1426c4110() {
        FUN_14260c2a0(this);
    }
};

struct Base_1426c4110 {
    void* vftable;
    ~Base_1426c4110() {
        FUN_14260c030(this);
    }
};

struct HttpRequest_1426c4110 : public Base_1426c4110 {
    char unk08[0x215d0];
    Member_1426c4110 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    ~HttpRequest_1426c4110();
};

// src: PDB 1.10.155
HttpRequest_1426c4110::~HttpRequest_1426c4110() {
    vftable = &DAT_143071078;
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_1426c4110

// @f4 0x1426c4170
namespace f4m_1426c4170 {
extern "C" __declspec(dllimport) void __stdcall FUN_1465a34c0(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void FUN_1426c4170(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        FUN_1465a34c0(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace f4m_1426c4170

// @f4 0x1426c41c0
namespace f4m_1426c41c0 {
extern "C" {
    extern void* DAT_143071078;
    void FUN_14260c2a0(void* p);
    void FUN_14260c030(void* p);
    void FUN_140003110(void* p);
}

struct Member_1426c41c0 {
    ~Member_1426c41c0() {
        FUN_14260c2a0(this);
    }
};

struct Base_1426c41c0 {
    void* vftable;
    ~Base_1426c41c0() {
        FUN_14260c030(this);
    }
};

struct HttpRequest_1426c41c0 : public Base_1426c41c0 {
    char unk08[0x215d0];
    Member_1426c41c0 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    ~HttpRequest_1426c41c0() {
        vftable = &DAT_143071078;
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor_1426c41c0(HttpRequest_1426c41c0* p, unsigned int flags) {
    p->~HttpRequest_1426c41c0();
    if (flags & 1) {
        FUN_140003110(p);
    }
    return p;
}
}   // namespace f4m_1426c41c0

// @f4 0x1426c4240
namespace f4m_1426c4240 {
extern "C" {
    extern void* DAT_143071078;
    void FUN_14260c2a0(void* p);
    void FUN_14260c030(void* p);
    void FUN_140003110(void* p);
}

struct Member_1426c4240 {
    ~Member_1426c4240() {
        FUN_14260c2a0(this);
    }
};

struct Base_1426c4240 {
    void* vftable;
    ~Base_1426c4240() {
        FUN_14260c030(this);
    }
};

struct HttpRequest_1426c4240 : public Base_1426c4240 {
    char unk08[0x215d0];
    Member_1426c4240 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    ~HttpRequest_1426c4240() {
        vftable = &DAT_143071078;
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor_1426c4240(HttpRequest_1426c4240* p, unsigned int flags) {
    p->~HttpRequest_1426c4240();
    if (flags & 1) {
        FUN_140003110(p);
    }
    return p;
}
}   // namespace f4m_1426c4240

// @f4 0x1426c42c0
namespace f4m_1426c42c0 {
extern "C" void FUN_140003110(void* ptr);
extern "C" void* DAT_1465a34c0;

struct FUN_142622ef0_Struct
{
    void* unk00;
    void* unk08;
    void* unk10;
};

extern "C" FUN_142622ef0_Struct* FUN_1426c42c0(FUN_142622ef0_Struct* self, uint32_t flags)
{
    void* ptr = self->unk00;
    if (ptr != nullptr)
    {
        typedef void (*FreeFunc)(void*);
        FreeFunc freeFunc = reinterpret_cast<FreeFunc>(DAT_1465a34c0);
        freeFunc(ptr);
        self->unk00 = nullptr;
        self->unk08 = nullptr;
        self->unk10 = nullptr;
    }
    if ((flags & 1) != 0)
    {
        FUN_140003110(self);
    }
    return self;
}
}   // namespace f4m_1426c42c0

// @f4 0x1426c46e0
namespace f4m_1426c46e0 {
extern void* FUN_14267f480(void* a1);

class DataContainer {
public:
    void* FUN_1426c46e0();
};

void* DataContainer::FUN_1426c46e0()
{
    void* data = *reinterpret_cast<void**>(reinterpret_cast<uintptr_t>(this) + 0x22648);
    if (data != nullptr) {
        return reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(data) + 0x258);
    }
    return FUN_14267f480(this);
}
}   // namespace f4m_1426c46e0

// @f4 0x1426c4700
namespace f4m_1426c4700 {
const char* FUN_14267f480(void*, int, void*);

const void* FUN_1426c4700(void* apArg1, int apArg2, void* apArg3)
{
    bool is409 = false;
    switch (apArg2)
    {
    case 203:
        return "Possible causes:\012    - This login is valid but further actions are required from the client\012";
    case 400:
        return "Possible causes:\012    - Empty or malformed JSON request body\012    - Invalid security question/answer or password if requesting secure token\012";
    case 401:
        return "Possible causes:\012    - Invalid or missing X-Client-API-key header\012    - Invalid X-Access-Token header\012";
    case 404:
        return "Possible causes:\012    - No account found matching account ID\012    - Multiple accounts found matching account ID\012";
    case 409:
        is409 = true;
        break;
    }
    if (is409)
    {
        return "Possible causes:\012    - Error in credential parameters\012";
    }
    uint8_t* field = *(uint8_t**)((uint8_t*)apArg1 + 0x22648);
    if (field != 0)
    {
        return field + 0x258;
    }
    return FUN_14267f480(apArg1, apArg2, apArg3);
}
}   // namespace f4m_1426c4700

// @f4 0x1426c4770
namespace f4m_1426c4770 {
struct StandInStruct {
    uint8_t pad0[0x215d8];
    void* field215d8;
    uint8_t pad215e0[0x8];
    void* field215e8;
    uint8_t pad215f0[0x8];
    void* field215f8;
};

void* FUN_1426c4770(StandInStruct* obj)
{
    void* rax = obj->field215d8;
    if (obj->field215e8 != rax) {
        return rax;
    }
    return &obj->field215f8;
}
}   // namespace f4m_1426c4770

// @f4 0x1426c4790
namespace f4m_1426c4790 {
struct StandInStruct {
    uint8_t pad0[0x215f0];
    void* field;
};

void* FUN_1426c4790(StandInStruct* obj)
{
    return obj->field;
}
}   // namespace f4m_1426c4790

// @f4 0x1426c47a0
namespace f4m_1426c47a0 {
struct Object {
    uint8_t pad0[0x22648];
    void** ptrArray;
};

void* FUN_1426c47a0(Object* obj)
{
    return obj->ptrArray[1];
}
}   // namespace f4m_1426c47a0

// @f4 0x1426c47b0
namespace f4m_1426c47b0 {
struct Object {
    uint8_t pad0[0x22660];
    void* field;
};

void* FUN_1426c47b0(Object* obj)
{
    return obj->field;
}
}   // namespace f4m_1426c47b0

// @f4 0x1426c47c0
namespace f4m_1426c47c0 {
extern const char DAT_14305c518[];
extern const char DAT_142c4bb83[];

const char* FUN_1426c47c0(int32_t securityType)
{
    switch (securityType)
    {
    case 0: return "basic";
    case 1: return "high-security";
    case 2: return "security-questions";
    case 3: return "grace-period";
    case 4: return "legal-document";
    case 5: return DAT_14305c518;
    case 6: return "undefined";
    default: return DAT_142c4bb83;
    }
}
}   // namespace f4m_1426c47c0

// @f4 0x1426c4840
namespace f4m_1426c4840 {
struct Object;

struct Object
{
    uint8_t pad0[0x22658];
    unsigned char m22658; // +0x22658
};

void FUN_14264bd50(void*);

void FUN_1426c4840(Object* apArg1)
{
    FUN_14264bd50(&apArg1->m22658);
}
}   // namespace f4m_1426c4840

// @f4 0x1426c4850
namespace f4m_1426c4850 {
void FUN_14260caf0(void* apArg1);

void FUN_1426c4850(void* apArg1)
{
    apArg1 = *(void**)((char*)apArg1 + 0x22648);
    if (*(void**)((char*)apArg1 + 0x250) != nullptr)
        return;

    apArg1 = (char*)apArg1 + 0x248;
    *(void**)((char*)apArg1 + 8) = nullptr;
    *((char*)apArg1 + 0x10) = 0;
    FUN_14260caf0(apArg1);
}
}   // namespace f4m_1426c4850

// @f4 0x1426c4880
namespace f4m_1426c4880 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void* unk28;
};

void FUN_1426c4880(UnkObject* self, void* value) {
    self->unk28 = value;
}
}   // namespace f4m_1426c4880

// @f4 0x1426c4890
namespace f4m_1426c4890 {
struct Nested {
    uint8_t unknown000[0x28];
    void* unknown028;
};

struct Object {
    uint8_t unknown000[0x22648];
    Nested* unknown22648;
};

void FUN_1426c3db0(void* target, Nested** field, void* value, void* context, int flags);

void* FUN_1426c4890(Object* object, void* target, void* value, void* context)
{
    object->unknown22648->unknown028 = value;
    FUN_1426c3db0(target, &object->unknown22648, value, context, 0);
    return target;
}
}   // namespace f4m_1426c4890

// @f4 0x1426c48d0
namespace f4m_1426c48d0 {
struct Object
{
    uint8_t pad0[0x22648];
    void** vtable;
};

void FUN_1426c48d0(Object* obj, void* value)
{
    obj->vtable[1] = value;
}
}   // namespace f4m_1426c48d0

// @f4 0x1426c4a30
namespace f4m_1426c4a30 {
void FUN_1426c4a30(void* rcx, void* rdx)
{
    *(void**)((uintptr_t)rcx + 0x22660) = rdx;
}
}   // namespace f4m_1426c4a30

// @f4 0x1426c4a40
namespace f4m_1426c4a40 {
struct Object;

struct Object
{
    uint8_t pad0[0x30];
    unsigned char m30; // +0x30
};

void FUN_1425fc200(void*);

void FUN_1426c4a40(Object* apArg1)
{
    FUN_1425fc200(&apArg1->m30);
}
}   // namespace f4m_1426c4a40

// @f4 0x1426c4a50
namespace f4m_1426c4a50 {
struct Object_1426c4a50
{
    uint64_t value; // 0x00
};

// Returns the 64-bit field at offset 0x0.
uint64_t FUN_1426c4a50(const Object_1426c4a50* object)
{
    return object->value;
}
}   // namespace f4m_1426c4a50

// @f4 0x1426c4b70
namespace f4m_1426c4b70 {
extern "C" {
    extern void* DAT_143050228;
    void FUN_14260c2a0(void* p);
    void FUN_14260c030(void* p);
}

struct Member_1426c4b70 {
    ~Member_1426c4b70() {
        FUN_14260c2a0(this);
    }
};

struct Base_1426c4b70 {
    void* vftable;
    ~Base_1426c4b70() {
        FUN_14260c030(this);
    }
};

struct HttpRequest_1426c4b70 : public Base_1426c4b70 {
    char unk08[0x215d0];
    Member_1426c4b70 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    ~HttpRequest_1426c4b70();
};

// src: PDB 1.10.155
HttpRequest_1426c4b70::~HttpRequest_1426c4b70() {
    vftable = &DAT_143050228;
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_1426c4b70

// @f4 0x1426c4bd0
namespace f4m_1426c4bd0 {
extern "C" {
    extern void* DAT_143050228;
    void FUN_14260c2a0(void* p);
    void FUN_14260c030(void* p);
    void FUN_140003110(void* p);
}

struct Member_1426c4bd0 {
    ~Member_1426c4bd0() {
        FUN_14260c2a0(this);
    }
};

struct Base_1426c4bd0 {
    void* vftable;
    ~Base_1426c4bd0() {
        FUN_14260c030(this);
    }
};

struct HttpRequest_1426c4bd0 : public Base_1426c4bd0 {
    char unk08[0x215d0];
    Member_1426c4bd0 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    ~HttpRequest_1426c4bd0() {
        vftable = &DAT_143050228;
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor_1426c4bd0(HttpRequest_1426c4bd0* p, unsigned int flags) {
    p->~HttpRequest_1426c4bd0();
    if (flags & 1) {
        FUN_140003110(p);
    }
    return p;
}
}   // namespace f4m_1426c4bd0

// @f4 0x1426c4c50
namespace f4m_1426c4c50 {
namespace bnet
{
struct HttpResponse;
struct ErrorInfo;

struct RequestResultData {
    char unknown00[0x18];
    ErrorInfo* error;
};

struct RequestResult;
void FUN_1425fbba0(RequestResult* out, const RequestResult* source);

struct RequestResult {
    RequestResultData* data;

    RequestResult(const RequestResult& other) { FUN_1425fbba0(this, &other); }
};

struct AccountUnlinkingRequest;

void FUN_14260f250(AccountUnlinkingRequest* request, HttpResponse* response, HttpResponse* responseAgain, void* extra, int flags);
int FUN_142682670(HttpResponse* response);
ErrorInfo* FUN_142679c70(int status, int code);
bool FUN_142682e30(HttpResponse* response);

struct AccountUnlinkingRequest {
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual RequestResult HandleSuccess(ErrorInfo* error);

    RequestResult OnResponse(HttpResponse* response, void* extra);

    char unknown08[0x22640];
    RequestResult result;
};

struct HttpResponse {
    uint32_t unknown00;
    int status;
};

// src: RTTI bnet::AccountUnlinkingRequest (vtable slot 3), reasoned name: handles the HTTP response
RequestResult AccountUnlinkingRequest::OnResponse(HttpResponse* response, void* extra)
{
    FUN_14260f250(this, response, response, extra, 0);
    int status = response->status;
    int code = FUN_142682670(response);
    ErrorInfo* error = FUN_142679c70(status, code);
    if (FUN_142682e30(response))
        return HandleSuccess(error);
    result.data->error = error;
    return result;
}
}
}   // namespace f4m_1426c4c50

// @f4 0x1426c4cf0
namespace f4m_1426c4cf0 {
struct Object_6c4cf0;
struct Object2_6c4cf0;

struct Object_6c4cf0
{
    uint8_t pad0[0x22648];
    Object2_6c4cf0* m22648;
};

struct Object2_6c4cf0
{
    uint8_t pad0[0x248];
    unsigned char m248;
};

const char* FUN_14267f480(Object_6c4cf0*, int, void*);

const void* FUN_1426c4cf0(Object_6c4cf0* apArg1, int apArg2, void* apArg3)
{
    bool is194 = false;
    switch (apArg2)
    {
    case 0x191:
        return "Possible causes:\012    - Invalid or missing X-Client-API-key header\012    - Invalid X-Access-Token header\012";
    case 0x194:
        is194 = true;
        break;
    }
    if (is194)
    {
        return "Possible causes:\012    - External Authentication scheme not linked\012";
    }
    if (apArg1->m22648 != 0)
    {
        return &apArg1->m22648->m248;
    }
    return FUN_14267f480(apArg1, apArg2, apArg3);
}
}   // namespace f4m_1426c4cf0

// @f4 0x1426c4d30
namespace f4m_1426c4d30 {
typedef uint64_t code_t(...);


extern code_t *DAT_1465a34b8;

static __forceinline void Help_1(uint64_t * pu1)
{
    pu1[2] = 0;
    pu1[3] = 0;
}

static __forceinline void Help_2(uint64_t * pu1)
{
    *(uint8_t *)(pu1 + 0xd) = 0;
    pu1[10] = pu1[9];
}

static __forceinline void Help_3(uint64_t *& pu1)
{
    pu1[0x16] = 0;
    *(0x17 + pu1) = 0;
}

uint64_t * FUN_1426c4d30(void)
{
  
  uint64_t *pu1;
  
  pu1 = (uint64_t *)(*DAT_1465a34b8)(0x130);
  uint64_t * ret_p2;
  if (pu1 != (uint64_t *)0x0) {
    *pu1 = 0;
    pu1[1] = 0;
    {
        uint64_t * pu1_in1 = pu1;
        pu1_in1[2] = 0;
        pu1_in1[3u] = 0;
    }
    *(bool *)(pu1 + 4) = 0;
    pu1[1] = *pu1;
    pu1[9] = 0;
    *(10 + pu1) = 0;
    pu1[0xb] = 0;
    pu1[0xc] = 0;
    {
        uint64_t * pu1_in1 = pu1;
        *(uint8_t *)(pu1_in1 + 0xd) = 0;
        pu1_in1[10] = pu1_in1[9];
    }
    *(pu1 + 0x15) = 0;
    {
        uint64_t *& pu1_in1 = pu1;
        pu1_in1[0x16] = 0;
        *(0x17 + pu1_in1) = 0;
    }
    pu1[0x18] = 0;
    *(uint8_t *)(0x19 + pu1) = 0;
    pu1[0x16] = pu1[0x15];
    { ret_p2 = pu1; goto exit_p2; }
  }
  ret_p2 = (uint64_t *)0x0;
  exit_p2:
  return ret_p2;
}
}   // namespace f4m_1426c4d30

// @f4 0x1426c4e50
namespace f4m_1426c4e50 {
namespace bnet {
class ElementNode;
enum BNetError : unsigned __int64 {
    BNET_OK = 0
};
}

struct JsonStringView {
    const char* data;
    size_t length;
};

struct AccountData {
    uint64_t f00; uint64_t f08; uint64_t f10; uint64_t f18;
    uint64_t f20; uint64_t f28; uint64_t f30; uint64_t f38;
    uint64_t f40;
    JsonStringView username;
    uint64_t f58; uint64_t f60; uint64_t f68; uint64_t f70;
    uint64_t f78; uint64_t f80; uint64_t f88; uint64_t f90;
    uint64_t f98; uint64_t fa0;
    JsonStringView email;
    uint64_t fb8; uint64_t fc0; uint64_t fc8; uint64_t fd0;
    uint64_t fd8; uint64_t fe0; uint64_t fe8; uint64_t ff0;
    uint64_t ff8; uint64_t f100; uint64_t f108; uint64_t f110;
    uint64_t f118; uint64_t f120;
    bool hasTwitch;
};

struct ErrorMessage {
    uint64_t capacity;
    size_t length;
    char firstChar;
};

extern int FUN_14269fb10(const bnet::ElementNode* json, const char* key, const bnet::ElementNode** out);
extern AccountData* FUN_1426c4d30();
extern int FUN_1426a0030(const bnet::ElementNode* json, const char* key, JsonStringView* out);
extern void FUN_1426629d0(const JsonStringView* value, AccountData* account);
extern void FUN_142624c00(const JsonStringView* value, JsonStringView* dest);
extern void FUN_142699720(const JsonStringView* value, JsonStringView* dest);
extern size_t FUN_14259b740(const char* text);
extern void FUN_1425fc510(ErrorMessage* error, const char* text, size_t length);

struct AccountHandle {
    AccountData* account;
    void (*deleter)(AccountData*);

    AccountHandle() : account(0), deleter(0) {}
    AccountHandle(AccountData* ptr, void (*del)(AccountData*)) : account(ptr), deleter(del) {}

    ~AccountHandle() {
        if (account && deleter) {
            deleter(account);
        }
    }
};

extern AccountHandle FUN_14265d7b0(AccountData* ptr);

// bnet::UniquePtr<bnet::TwitchAccountInfoResult>, named after its destructor.
class FUN_14265dd30 {
public:
    FUN_14265dd30() : account(0), deleter(0) {}
    FUN_14265dd30(AccountData* ptr, void (*del)(AccountData*)) : account(ptr), deleter(del) {}
    ~FUN_14265dd30();

    AccountData* account;
    void (*deleter)(AccountData*);
};
typedef FUN_14265dd30 TwitchAccountPtr;

namespace bnet {
class TwitchConverter {
public:
    static TwitchAccountPtr CreateTwitchAccountData(const ElementNode& json, BNetError& errorCode, ErrorMessage& error);
};
}

// src: PDB 1.10.155 0x1426c4e50
TwitchAccountPtr bnet::TwitchConverter::CreateTwitchAccountData(const ElementNode& json, BNetError& errorCode, ErrorMessage& error) {
    errorCode = BNET_OK;

    const ElementNode* accountJson;
    if (FUN_14269fb10(&json, "account", &accountJson) != 0) {
        errorCode = static_cast<BNetError>(0x2000000000005ULL);
        error.length = 0;
        error.firstChar = 0;
        size_t len = FUN_14259b740("\"account\" not found in Json");
        FUN_1425fc510(&error, "\"account\" not found in Json", len);
        return TwitchAccountPtr();
    }

    AccountHandle handle = FUN_14265d7b0(FUN_1426c4d30());
    AccountData* account = handle.account;
    account->hasTwitch = true;

    const ElementNode* authJson;
    if (FUN_14269fb10(accountJson, "authentications", &authJson) != 0) {
        account->hasTwitch = false;
        handle.account = 0;
        return TwitchAccountPtr(account, handle.deleter);
    }

    const ElementNode* twitchJson;
    if (FUN_14269fb10(authJson, "twitch", &twitchJson) != 0) {
        account->hasTwitch = false;
        handle.account = 0;
        return TwitchAccountPtr(account, handle.deleter);
    }

    JsonStringView accountId = { 0, 0 };
    if (FUN_1426a0030(twitchJson, "service_account_id", &accountId) != 0) {
        account->hasTwitch = false;
        handle.account = 0;
        return TwitchAccountPtr(account, handle.deleter);
    }

    JsonStringView username = { 0, 0 };
    if (FUN_1426a0030(twitchJson, "service_username", &username) != 0) {
        account->hasTwitch = false;
        handle.account = 0;
        return TwitchAccountPtr(account, handle.deleter);
    }

    JsonStringView email = { 0, 0 };
    if (FUN_1426a0030(twitchJson, "service_email", &email) != 0) {
        account->hasTwitch = false;
        handle.account = 0;
        return TwitchAccountPtr(account, handle.deleter);
    }

    FUN_1426629d0(&accountId, account);
    FUN_142624c00(&username, &account->username);
    FUN_142699720(&email, &account->email);

    handle.account = 0;
    return TwitchAccountPtr(account, handle.deleter);
}
}   // namespace f4m_1426c4e50
