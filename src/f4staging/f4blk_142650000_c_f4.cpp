// src/f4staging/f4blk_142650000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14265cd20
namespace f4m_14265cd20 {
namespace bnet
{
    typedef uint64_t ErrorCode;

    struct HttpResponse
    {
        int transportStatus;
        int statusCode;
    };

    class JsonObject;
    class RequestContext;

    struct UsernameValidationResult
    {
        void* pCallbackContext;
        void* pCallbackInvoker;

        struct Validation
        {
            bool hasResult;
            bool valid;
        } validation;

        ErrorCode error;
    };

    struct RequestContinuation
    {
        ~RequestContinuation();

        UsernameValidationResult* pResult;
        void (*pInvoke)(UsernameValidationResult*);
    };

    class UsernameValidationRequest
    {
    public:
        virtual ~UsernameValidationRequest();
        virtual void Start();
        virtual void Cancel();
        virtual RequestContinuation OnResponse(HttpResponse& response, RequestContext* context);
        virtual RequestContinuation OnResponseError(ErrorCode error);
        virtual const char* GetErrorMessage(int statusCode, int serviceCode);
        virtual void LogError(const char* message);

    private:
        unsigned char HttpRequestStorage[0x22640];
        UsernameValidationResult* pResult;
    };
}

void FUN_14264ce70(bnet::UsernameValidationRequest* request, bnet::HttpResponse& response,
    bnet::HttpResponse& source, bnet::RequestContext* context, unsigned int flags);
int FUN_142682670(bnet::HttpResponse& response);
bnet::ErrorCode FUN_142679c70(int httpStatus, int serviceStatus);
bool FUN_142682e30(const bnet::HttpResponse& response);
bnet::JsonObject& FUN_142682760(bnet::HttpResponse& response);
int FUN_14269f780(bnet::JsonObject& object, const char* key, bool& value);
bnet::RequestContinuation FUN_14264c720(bnet::UsernameValidationResult*& result);

// src: RTTI (class), response handling (method)
bnet::RequestContinuation bnet::UsernameValidationRequest::OnResponse(HttpResponse& response, RequestContext* context)
{
    FUN_14264ce70(this, response, response, context, 0);

    const int httpStatus = response.statusCode;
    const ErrorCode error = FUN_142679c70(httpStatus, FUN_142682670(response));
    bool valid = false;
    if (FUN_142682e30(response))
    {
        UsernameValidationResult* const callback = pResult;
        callback->validation.hasResult = true;
        callback->validation.valid = false;
        return OnResponseError(error);
    }

    JsonObject& json = FUN_142682760(response);
    if (FUN_14269f780(json, "valid", valid) != 0)
    {
        UsernameValidationResult* const callback = pResult;
        callback->validation.hasResult = true;
        callback->validation.valid = false;
        LogError("\"valid\" not found in Json");
        const ErrorCode missingField = 0x2000000000005ULL;
        return OnResponseError(missingField);
    }

    UsernameValidationResult*& result = pResult;
    result->error = error;
    UsernameValidationResult* const callback = result;
    callback->validation.hasResult = true;
    callback->validation.valid = valid;
    return FUN_14264c720(result);
}
}   // namespace f4m_14265cd20
