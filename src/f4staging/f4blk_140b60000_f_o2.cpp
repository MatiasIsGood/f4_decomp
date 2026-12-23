// src/f4staging/f4blk_140b60000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <functional>
#include <stdlib.h>

// @f4 0x140b6f670
namespace f4m_140b6f670 {
struct CCManager
{
    uint8_t pad0[0x8];
    void* movie;
};

struct BSString
{
    void* m0;
    uint32_t m8;
};

struct GFxValue
{
    void* m0;
    uint32_t m8;
    uint8_t padc[0x4];
    void* m10;
};

extern CCManager* volatile DAT_145a67a40;
extern int DAT_145a67a48;
extern void* DAT_145a67a50;
extern unsigned char DAT_142c4bb83[];
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];

void FUN_140044040(void* str, const char* src, int len);
void FUN_1412c1230(void* movie, void* value, const char* str);
void FUN_1420b1d20(void* self, void* a, void* b, const char* name, void* value, int64_t count, uint8_t flag);
void FUN_141b0f2e0(void* mgr, void* ptr, int flag);
void FUN_141b0f450(void* mgr, void* ptr);
void FUN_1420b9c80(void* obj, void* value, void* data);

void FUN_140b6f670(const char* astrErrorText, int aErrorType, int aErrorResult)
{
    BSString errorText;
    GFxValue errorTextVal;
    errorTextVal.m0 = 0;
    (&errorTextVal.m8)[0] = 0;
    errorText.m0 = 0;
    errorText.m8 = 0;
    FUN_140044040(&errorText, astrErrorText, 0);

    const char* text = (const char*)errorText.m0;
    FUN_1412c1230(DAT_145a67a40->movie, &errorTextVal,
                  text ? text : (const char*)DAT_142c4bb83);

    uint8_t flag = (uint8_t)((DAT_145a67a48 & 0x8f) == 0xa);
    FUN_1420b1d20(DAT_145a67a40, DAT_145a67a50, 0, "ShowDetailsPageError", &errorTextVal, 1, flag);

    if (text != 0)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, (void*)text, 0);
    }
    if ((uint8_t)(errorTextVal.m8 >> 6) & 1)
    {
        FUN_1420b9c80(errorTextVal.m0, &errorTextVal, (&errorTextVal.m10)[0]);
    }
}
}   // namespace f4m_140b6f670

// @f4 0x140b6f770
namespace f4m_140b6f770 {
extern "C" void* DAT_145a679f0;
extern "C" void FUN_142572dd0(void* self);
extern "C" void FUN_140b65330(const char* text);
extern "C" void* FUN_1414813f0();
extern "C" void FUN_140b6f350();
extern "C" void FUN_14292c700(void* self);

extern "C" void FUN_140b6f770()
{
    FUN_142572dd0(DAT_145a679f0);
    FUN_140b65330("$Logging you in...");
    void* obj = FUN_1414813f0();
    *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(obj) + 0xA8) = reinterpret_cast<void*>(&FUN_140b6f350);
    void* obj2 = FUN_1414813f0();
    FUN_14292c700(obj2);
}
}   // namespace f4m_140b6f770

// @f4 0x140b6f7e0
namespace f4m_140b6f7e0 {
namespace Scaleform { namespace GFx {
class Value
{
public:
    class ObjectInterface
    {
    public:
        bool GetMember(void* data, const char* name, Value* value, bool isDisplayObject) const;
        void ObjectRelease(Value* value, void* data);
    };

    enum ValueType
    {
        VT_Undefined = 0,
        VT_DisplayObject = 0x0a,
        VTC_ManagedBit = 0x40,
        VTC_TypeMask = 0x8f
    };

    Value() : pObjectInterface(0), type(VT_Undefined) {}
    ~Value()
    {
        if (static_cast<bool>((type >> 6) & 1))
            pObjectInterface->ObjectRelease(this, pData);
    }

    bool GetMember(const char* name, Value* value) const
    {
        return pObjectInterface->GetMember(pData, name, value, (type & VTC_TypeMask) == VT_DisplayObject);
    }

private:
    ObjectInterface* pObjectInterface;
    unsigned int type;
    void* pData;
    void* pNext;
};
} }

namespace BSPlatform {
enum BNetResult : int;

class BSUserContent
{
public:
    BSUserContent();
    ~BSUserContent();

private:
    uint64_t contentData[0x158 / sizeof(uint64_t)];
};

class BSBethesdaPlatform
{
public:
    uint64_t GetUGCAsync(const char* name, std::function<void(BNetResult, uint64_t, const BSUserContent&)> callback);
};
}

void* AllocateDefaultAlignedBytes(size_t size);

namespace ModManager {
struct __declspec(novtable) AsyncModRequest
{
    AsyncModRequest(uint64_t requestID, unsigned int requestType, unsigned int requestFlags)
        : requestID(requestID), requestType(requestType), requestFlags(requestFlags), context(0) {}

    virtual ~AsyncModRequest();

    uint64_t requestID;
    unsigned int requestType;
    unsigned int requestFlags;
    void* context;
};

struct GetDetailsRequest : AsyncModRequest
{
    static void* operator new(size_t size) throw() { return AllocateDefaultAlignedBytes(size); }
    static void operator delete(void* memory);

    __forceinline GetDetailsRequest(uint64_t requestID) : AsyncModRequest(requestID, 0x10, 0x145) {}
    virtual ~GetDetailsRequest();

    BSPlatform::BSUserContent userContent;
    int manifestVersion;
};

void AddAsyncRequest_NoCreate(AsyncModRequest* request);
void GetUGCCallbackFn(BSPlatform::BNetResult result, uint64_t requestID, const BSPlatform::BSUserContent& content);
}

extern "C" BSPlatform::BSBethesdaPlatform* DAT_145a679f0;
extern "C" Scaleform::GFx::Value DAT_145a67ac0;
extern "C" Scaleform::GFx::Value DAT_145a67ae0;
extern "C" const char DAT_142d1f8a8[];

inline void CopyManifestPart(char* destination, const char* source, const size_t& length)
{
    strncpy_s(destination, length + 1, source, length);
}

struct ManifestVisitor
{
    char (&nameBuffer)[260];
    bool& foundManifest;
};

// src: PC_PDB_2019 0x140b6f7e0
extern "C" int FUN_140b6f7e0(const ManifestVisitor* captures, const char* apFilePath)
{
    Scaleform::GFx::Value modDataObj;
    const char* name = strrchr(apFilePath, '/') + 1;
    const char* dash = strchr(apFilePath, '-');
    const char* extension = strrchr(apFilePath, '.');
    memset(captures->nameBuffer, 0, sizeof(captures->nameBuffer));

    if (dash && extension && _stricmp(extension, DAT_142d1f8a8) == 0)
    {
        const size_t nameLength = dash - name;
        CopyManifestPart(captures->nameBuffer, name, nameLength);
        if (!DAT_145a67ac0.GetMember(captures->nameBuffer, &modDataObj) &&
            !DAT_145a67ae0.GetMember(captures->nameBuffer, &modDataObj))
        {
            const uint64_t requestID = DAT_145a679f0->GetUGCAsync(captures->nameBuffer, ModManager::GetUGCCallbackFn);
            if (requestID != UINT64_MAX)
            {
                ModManager::GetDetailsRequest* request = new ModManager::GetDetailsRequest(requestID);
                ModManager::AddAsyncRequest_NoCreate(request);
                if (request != 0)
                {
                    memset(captures->nameBuffer, 0, sizeof(captures->nameBuffer));
                    CopyManifestPart(captures->nameBuffer, 1 + dash, (extension - (dash + 1)));
                    request->manifestVersion = atoi(captures->nameBuffer);
                }
            }
            captures->foundManifest = true;
        }
    }
    return 1;
}
}   // namespace f4m_140b6f7e0

// @f4 0x140b6fa20
namespace f4m_140b6fa20 {
// Deletes a Creation Kit module file when the given path ends in ".ckm".
void FUN_141b474c0(const char* path);

int FUN_140b6fa20(void* owner, const char* path) {
    const char* extension = strrchr(path, '.');
    if (extension != nullptr && _stricmp(extension, ".ckm") == 0) {
        FUN_141b474c0(path);
    }
    return 1;
}
}   // namespace f4m_140b6fa20

// @f4 0x140b6fa70
namespace f4m_140b6fa70 {
void FUN_141b474c0(char*);
extern void* DAT_142c17920;
extern void* DAT_142c18038;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t FUN_140b6fa70(char* arg0)
{
    char* result1 = reinterpret_cast<char* (*)(char*, uint32_t)>(DAT_142c17920)(arg0, 0x2E);
    if (result1 != 0) {
        uint32_t result2 = reinterpret_cast<uint32_t (*)(char*, const char*)>(DAT_142c18038)(result1, ".ckm");
        if (result2 == 0) {
            FUN_141b474c0(arg0);
        }
    }
    return 1;
}
}   // namespace f4m_140b6fa70
