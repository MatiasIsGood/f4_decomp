#include "f4_common.h"

class TESForm
{
public:
    static TESForm* GetFormByNumericID(uint32_t aFormID);
};

struct InventoryErrorFunctor;

namespace BSScript
{
    class ICachedErrorMessage;

    class ErrorLogger
    {
    public:
        enum Severity
        {
            kInfo = 0
        };

    private:
        void PostCachedError(const ICachedErrorMessage& aMessage, Severity aSeverity);
        friend struct ::InventoryErrorFunctor;
    };
}

extern const void* const DAT_142d90188[];
void FUN_14270a120(void* message);
void FUN_141b41ca0(void* str);
void FUN_141b41e60(void* str);
void FUN_14270a140(void* message);

struct InnerCapture
{
    void* owner;
    TESForm* form;
};

struct CachedErrorMessageImpl
{
    const void* const* vtable;
    InnerCapture* capture;
    const char* cachedText;

    CachedErrorMessageImpl(InnerCapture* aCapture)
    {
        FUN_14270a120(this);
        vtable = DAT_142d90188;
        capture = aCapture;
        FUN_141b41ca0(&cachedText);
    }

    ~CachedErrorMessageImpl()
    {
        FUN_141b41e60(&cachedText);
        FUN_14270a140(this);
    }
};

struct InventoryErrorFunctor
{
    BSScript::ErrorLogger* logger;
    void** holder;

    int FUN_141329930(uint32_t aFormID) const;
};

int InventoryErrorFunctor::FUN_141329930(uint32_t aFormID) const
{
    TESForm* form = TESForm::GetFormByNumericID(aFormID);
    void* owner = *holder;
    BSScript::ErrorLogger* log = logger;

    InnerCapture capture;
    capture.form = form;
    capture.owner = owner;

    CachedErrorMessageImpl message(&capture);
    log->PostCachedError(*reinterpret_cast<const BSScript::ICachedErrorMessage*>(&message), BSScript::ErrorLogger::kInfo);
    return 1;
}
