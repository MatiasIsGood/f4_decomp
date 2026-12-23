// src/f4staging/f4blk_142640000_7_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142647d80
namespace f4m_142647d80 {
struct OptionalStorage
{
    char storage[8];
    bool hasData;

    OptionalStorage() : hasData(false) {}
    OptionalStorage(const OptionalStorage& arOther) : hasData(arOther.hasData)
    {
        if (hasData)
            *reinterpret_cast<uint64_t*>(storage) = *reinterpret_cast<const uint64_t*>(arOther.storage);
    }
    ~OptionalStorage()
    {
        if (hasData)
            hasData = false;
    }
};

struct ValueArg
{
    void* pValue;
    ~ValueArg()
    {
        if (pValue)
            pValue = 0;
    }
};

struct OwnedResult
{
    void* pObject;
    void (*pDeleter)(void*);

    OwnedResult() : pObject(0), pDeleter(0) {}
    ~OwnedResult()
    {
        if (pDeleter)
            pDeleter(pObject);
    }
};

struct GlobalContext
{
    OptionalStorage FUN_142647ee0();
};

extern GlobalContext* DAT_1466a3978;

OwnedResult FUN_142647e00(void* apSource, ValueArg aValue, const OptionalStorage& arOptional);

// src: reasoned (bnet wrapper forwarding optional context value to factory)
OwnedResult FUN_142647d80(void* apSource, ValueArg aValue)
{
    OptionalStorage kOpt = DAT_1466a3978->FUN_142647ee0();
    return FUN_142647e00(apSource, aValue, kOpt);
}
}   // namespace f4m_142647d80
