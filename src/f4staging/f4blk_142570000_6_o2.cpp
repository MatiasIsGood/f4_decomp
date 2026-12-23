// src/f4staging/f4blk_142570000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#define _VARIADIC_MAX 10
#include <functional>
#include <utility>
#include "BSTArray.h"
#include <memory>
#include <map>
#include "BSSpinLock.h"
#include <Windows.h>
#include <type_traits>
#include <stdarg.h>
#include <stdio.h>
#include <emmintrin.h>
#include <windows.h>

// @f4 0x1425760f0
#pragma push_macro("_VARIADIC_MAX")
namespace f4m_1425760f0 {
#define _VARIADIC_MAX 10

namespace BSPlatform {

typedef std::function<void(int32_t, uint64_t)> Fn_1425760f0;

} // namespace BSPlatform

typedef BSPlatform::Fn_1425760f0 Fn_t;
extern uint64_t FUN_1425c8120(void* apMgr, const void*, Fn_t);

namespace BSPlatform {

struct SubMgr_1425760f0 {
    uint8_t dummy;
};

struct Platform_1425760f0 {
    uint8_t pad00[9];
    bool bInitialized;
    uint8_t pad0a[0xa6];
    SubMgr_1425760f0* pMgr;

    uint64_t DeleteCreationAsync(const void* apArg, Fn_t cb);
};

// Forwards DeleteCreationAsync request to the sub-manager when initialized.
// src: PC_PDB_2019 0x1425760f0
uint64_t Platform_1425760f0::DeleteCreationAsync(const void* apArg, Fn_t cb) {
    uint64_t uiRet = (uint64_t)-1;
    if (bInitialized && pMgr) {
        uiRet = FUN_1425c8120(pMgr, apArg, cb);
    }
    return uiRet;
}

} // namespace BSPlatform
}   // namespace f4m_1425760f0
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x142576200
namespace f4m_142576200 {
template <class T>
struct BSTSingletonSDMOpStaticBuffer
{
};

template <class T, template <class> class Buffer>
struct BSTSDMTraits
{
};

// Two empty bases: the Visual C++ layout gives the singleton base one byte (members start at +0x09).
template <class Traits>
struct BSTSingletonSDMBase : public Traits, public BSTSingletonSDMOpStaticBuffer<Traits>
{
};

template <class T, template <class> class Buffer>
class BSTSingletonSDM : public BSTSingletonSDMBase<BSTSDMTraits<T, Buffer> >
{
};

template <class T, class Allocator>
class BSTArray;

namespace BSPlatform
{
enum BNetResult
{
};

class BSCreation;

class BSCreationClubManager
{
public:
    unsigned __int64 GetAuthoredCreationsListAsync(std::function<void(BNetResult, unsigned __int64, const BSTArray<BSCreation, BSTArrayHeapAllocator>&)> aCallback);
};

class BSBethesdaPlatform : public BSTSingletonSDM<BSBethesdaPlatform, BSTSingletonSDMOpStaticBuffer>
{
public:
    virtual ~BSBethesdaPlatform();

    unsigned __int64 GetAuthoredCreationsListAsync(std::function<void(BNetResult, unsigned __int64, const BSTArray<BSCreation, BSTArrayHeapAllocator>&)> aCallback);

    bool bEnablePlatform;  // +0x09
    bool bInitialized;     // +0x0a
    bool bEditor;          // +0x0b
    char m_pad0c[0xb0 - 0x0c];
    BSCreationClubManager* pCreationClubManager;  // +0xb0
};

// src: PC_PDB_2019 0x142576200
unsigned __int64 BSBethesdaPlatform::GetAuthoredCreationsListAsync(std::function<void(BNetResult, unsigned __int64, const BSTArray<BSCreation, BSTArrayHeapAllocator>&)> aCallback)
{
    unsigned __int64 uiRequestID = (unsigned __int64)-1;
    if (bEnablePlatform && pCreationClubManager)
    {
        uiRequestID = pCreationClubManager->GetAuthoredCreationsListAsync(aCallback);
    }
    return uiRequestID;
}

}  // namespace BSPlatform
}   // namespace f4m_142576200

// @f4 0x1425762d0
namespace f4m_1425762d0 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)


class BSStorage
{
public:
    virtual ~BSStorage();
};

namespace BSPlatform
{

enum BNetResult
{
};

class BSModsManager
{
public:
    BNetResult UploadBinaryData(char const* path, std::unique_ptr<BSStorage> storage);
};

class BSBethesdaPlatform
{
public:
    uint8_t unknown000[0x9];
    uint8_t unknown009;
    uint8_t unknown00a[0x9e];
    BSModsManager* modsManager;
};

}

BSPlatform::BNetResult FUN_1425762d0(BSPlatform::BSBethesdaPlatform* object, char const* path, std::unique_ptr<BSStorage> storage)
{
    BSPlatform::BNetResult result;
    if (object->unknown009 != 0)
    {
        if (object->modsManager != NULL)
        {
            result = object->modsManager->UploadBinaryData(path, std::move(storage));
        }
        else
        {
            result = (BSPlatform::BNetResult)6;
        }
    }
    else
    {
        result = (BSPlatform::BNetResult)5;
    }
    return result;
}
}   // namespace f4m_1425762d0

// @f4 0x142576350
#pragma push_macro("_VARIADIC_MAX")
namespace f4m_142576350 {
#define _VARIADIC_MAX 10

namespace BSPlatform {

struct BinData_142576350 {
    virtual ~BinData_142576350() {}
};

typedef std::function<void(int32_t, uint64_t)> Fn_142576350;
typedef std::unique_ptr<BinData_142576350> BinPtr_142576350;

} // namespace BSPlatform

extern uint64_t FUN_14257e6e0(void* apMgr, const char* apName, BSPlatform::BinPtr_142576350 apData, BSPlatform::Fn_142576350 cb);

namespace BSPlatform {

struct Platform_142576350 {
    uint8_t pad00[9];
    bool bInitialized;
    uint8_t pad0a[0x9e];
    void* pMgr;

    // Forwards UploadBinaryDataAsync request to the platform sub-manager when initialized.
    // src: PC_PDB_2019 0x142576350
    uint64_t UploadBinaryDataAsync(const char* apName, BinPtr_142576350 apData, Fn_142576350 cb);
};

uint64_t Platform_142576350::UploadBinaryDataAsync(const char* apName, BinPtr_142576350 apData, Fn_142576350 cb) {
    uint64_t uiRet = (uint64_t)-1;
    if (bInitialized && pMgr) {
        uiRet = FUN_14257e6e0(pMgr, apName, std::move(apData), cb);
    }
    return uiRet;
}

} // namespace BSPlatform
}   // namespace f4m_142576350
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x142576490
namespace f4m_142576490 {
namespace BSPlatform {

enum class BNetResult : int {};

class BSModsManager {
public:
    unsigned __int64 DownloadBinaryDataAsync(char const* contentId, int projectId, int branchId,
                                              char const* fileName, unsigned __int64 fileSize,
                                              std::function<void(BNetResult, unsigned __int64, char const*)> callback);
};

// Stand-in for the bethesda platform object; only the fields this function reads are laid out.
class BSBethesdaPlatform {
public:
    unsigned __int64 DownloadBinaryDataAsync(char const* apContentId, int aiProjectId, int aiBranchId,
                                              char const* apFileName, unsigned __int64 auiFileSize,
                                              std::function<void(BNetResult, unsigned __int64, char const*)> aCallback);

private:
    char reserved0[9];
    bool bEnablePlatform;
    char reserved1[0xa8 - 10];
    BSModsManager* pModsManager;
};

}  // namespace BSPlatform

// src: PC_PDB_2019 0x142576490
unsigned __int64 BSPlatform::BSBethesdaPlatform::DownloadBinaryDataAsync(
    char const* apContentId, int aiProjectId, int aiBranchId, char const* apFileName, unsigned __int64 auiFileSize,
    std::function<void(BNetResult, unsigned __int64, char const*)> aCallback) {
    unsigned __int64 result = static_cast<unsigned __int64>(-1);
    if (bEnablePlatform && pModsManager) {
        result = pModsManager->DownloadBinaryDataAsync(apContentId, aiProjectId, aiBranchId, apFileName, auiFileSize, aCallback);
    }
    return result;
}
}   // namespace f4m_142576490

// @f4 0x1425765d0
#pragma push_macro("_VARIADIC_MAX")
namespace f4m_1425765d0 {
#define _VARIADIC_MAX 10

namespace BSPlatform {

typedef std::function<void(int32_t, uint64_t)> Fn_1425765d0;

} // namespace BSPlatform

typedef BSPlatform::Fn_1425765d0 Fn_t;
extern uint64_t FUN_14257efb0(void* apMgr, const char*, void*, uint64_t, Fn_t);

namespace BSPlatform {

struct SubMgr_1425765d0 {
    uint8_t dummy;
};

struct Platform_1425765d0 {
    uint8_t pad00[9];
    bool bInitialized;
    uint8_t pad0a[0x9e];
    SubMgr_1425765d0* pMgr;

    uint64_t DownloadImageAsync(const char* apStr, void* apBuf, uint64_t uSize, Fn_t cb);
};

// Forwards DownloadImageAsync request to the sub-manager when initialized.
// src: PC_PDB_2019 0x1425765d0
uint64_t Platform_1425765d0::DownloadImageAsync(const char* apStr, void* apBuf, uint64_t uSize, Fn_t cb) {
    uint64_t uiRet = (uint64_t)-1;
    if (bInitialized && pMgr) {
        uiRet = FUN_14257efb0(pMgr, apStr, apBuf, uSize, cb);
    }
    return uiRet;
}

} // namespace BSPlatform
}   // namespace f4m_1425765d0
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x142576700
namespace f4m_142576700 {
// src: PC_PDB_2019 0x142576700
// unsigned __int64 BSPlatform::BSBethesdaPlatform::GetMOTDAsync(std::function<...> aCallback):
// hands the request to the core services manager when the platform is enabled; returns the request id, or -1.

namespace BSPlatform
{
    // src: PC_PDB_2019 (BSPlatform::BNetResult)
    enum BNetResult
    {
        kSuccess = 0
    };

    typedef std::function<void(BNetResult, unsigned __int64, const char*)> MOTDCallback;

    // src: PC_PDB_2019 (BSPlatform::BSCoreServicesManager)
    class BSCoreServicesManager
    {
    public:
        unsigned __int64 GetMOTDAsync(MOTDCallback aCallback);
    };

    // src: PC_PDB_2019 (BSPlatform::BSBethesdaPlatform, reduced)
    class BSBethesdaPlatform
    {
    public:
        virtual ~BSBethesdaPlatform();

        unsigned __int64 GetMOTDAsync(MOTDCallback aCallback);

        char unk08;                                  // 08 (BSTSingletonSDM base)
        bool bEnablePlatform;                        // 09
        bool bInitialized;                           // 0A
        bool bEditor;                                // 0B
        char unk0C[0xB8 - 0x0C];
        BSCoreServicesManager* pCoreServicesManager; // B8
    };

    unsigned __int64 BSBethesdaPlatform::GetMOTDAsync(MOTDCallback aCallback)
    {
        unsigned __int64 uiRequestID = (unsigned __int64)-1;
        if (bEnablePlatform && pCoreServicesManager)
            uiRequestID = pCoreServicesManager->GetMOTDAsync(aCallback);
        return uiRequestID;
    }
}
}   // namespace f4m_142576700

// @f4 0x142576830
#pragma push_macro("_VARIADIC_MAX")
namespace f4m_142576830 {
enum BNetResult {};
#define _VARIADIC_MAX 10

namespace BSPlatform {

typedef std::function<void(BNetResult, uint64_t)> Fn_142576830;

} // namespace BSPlatform

typedef BSPlatform::Fn_142576830 Fn_t;
extern uint64_t FUN_1425da620(void* apMgr, Fn_t);

namespace BSPlatform {

struct SubMgr_142576830 {
    uint8_t dummy;
};

struct Platform_142576830 {
    uint8_t pad00[9];
    bool bInitialized;
    uint8_t pad0a[0xae];
    SubMgr_142576830* pMgr;

    uint64_t GetExternalServerStatusAsync(Fn_t cb);
};

// Forwards GetExternalServerStatusAsync request to the sub-manager when initialized.
// src: PC_PDB_2019 0x142576830
uint64_t Platform_142576830::GetExternalServerStatusAsync(Fn_t cb) {
    uint64_t uiRet = (uint64_t)-1;
    if (bInitialized && pMgr) {
        uiRet = FUN_1425da620(pMgr, cb);
    }
    return uiRet;
}

} // namespace BSPlatform
}   // namespace f4m_142576830
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x142576a50
namespace f4m_142576a50 {
extern "C" {
    extern char DAT_143038618[];
    __declspec(dllimport) void __stdcall EnterCriticalSection(void* cs);
    __declspec(dllimport) void __stdcall LeaveCriticalSection(void* cs);
}
extern void FUN_1425c3610(uint64_t reqId, uint32_t code, const char* msg);
extern void FUN_1425adc40(void* obj);

struct CSLock_142576a50 {
    void* cs;
    __forceinline CSLock_142576a50(void* c) : cs(c) {
        EnterCriticalSection(cs);
    }
    __forceinline ~CSLock_142576a50() {
        if (cs) {
            LeaveCriticalSection(cs);
        }
    }
};

struct Plat_142576a50 {
    uint8_t pad00[9];
    bool bInitialized;
    uint8_t pad0a[0x13e];
    std::map<uint64_t, uint8_t*> reqMap;
    uint8_t csBuf[0x28];

    // Cancels an active platform request by ID under the request map critical section.
    // src: PC_PDB_2019 0x142576a50
    void CancelRequest(uint64_t reqId);
};

void Plat_142576a50::CancelRequest(uint64_t reqId) {
    if (bInitialized) {
        FUN_1425c3610(reqId, 0xf, DAT_143038618);
        CSLock_142576a50 lock(csBuf);
        std::map<uint64_t, uint8_t*>::iterator it = reqMap.find(reqId);
        if (it != reqMap.end() && it->second) {
            FUN_1425adc40(it->second + 8);
        }
    }
}
}   // namespace f4m_142576a50

// @f4 0x142576b30
namespace f4m_142576b30 {
// src: PC_PDB_2019, platform singleton base in the class layout.
struct BSTSingletonSDMOpStaticBuffer;

template <class T, class Storage>
class BSTSingletonSDM
{
};

// src: PC_PDB_2019, AsyncRequestsCS in the platform class layout.
class BSCriticalSection
{
public:
    void Lock() { EnterCriticalSection(&section); }
    void Unlock() { LeaveCriticalSection(&section); }

private:
    CRITICAL_SECTION section; // src: reasoned from the critical section API.
};

namespace BSPlatform
{
// src: PC_PDB_2019, AsyncRequests mapped type.
class BSAsyncRequestBase
{
public:
    virtual ~BSAsyncRequestBase();
};

// src: PC_PDB_2019, platform class layout.
class BSBNetAccountManager;
class BSModsManager;
class BSCreationClubManager;
class BSCoreServicesManager;
class BSTerminatedCallback;

class BSBethesdaPlatform
    : public BSTSingletonSDM<BSBethesdaPlatform, BSTSingletonSDMOpStaticBuffer>
{
public:
    virtual ~BSBethesdaPlatform();
    bool DeleteRequest(unsigned __int64 auiRequestId);

private:
    bool bEnablePlatform;
    bool bInitialized;
    bool bEditor;
    std::aligned_storage<112, 8>::type Environment;
    std::aligned_storage<16, 8>::type sCountryCode;
    std::aligned_storage<16, 8>::type sLanguageCode;
    BSBNetAccountManager* pAccountManager;
    BSModsManager* pModsManager;
    BSCreationClubManager* pCreationClubManager;
    BSCoreServicesManager* pCoreServicesManager;
    std::aligned_storage<136, 8>::type BizIntEventManager;
    std::map<unsigned __int64, BSAsyncRequestBase*> AsyncRequests;
    BSCriticalSection AsyncRequestsCS;
    BSTerminatedCallback* pTerminatedCallback;
};
}

// src: PC_PDB_2019 0x142576b30
bool BSPlatform::BSBethesdaPlatform::DeleteRequest(unsigned __int64 auiRequestId)
{
    BSAutoLock<BSCriticalSection> lock(AsyncRequestsCS);
    bool deleted = false;
    std::map<unsigned __int64, BSAsyncRequestBase*>::iterator request =
        AsyncRequests.find(auiRequestId);
    if (request != AsyncRequests.end()) {
        delete request->second;
        AsyncRequests.erase(request);
        deleted = true;
    }
    return deleted;
}
}   // namespace f4m_142576b30

// @f4 0x142576c10
namespace f4m_142576c10 {
extern uint8_t DAT_143038630;
void* FUN_1425c3c50(void*);

void* FUN_142576c10(void) {
    return FUN_1425c3c50(&DAT_143038630);
}
}   // namespace f4m_142576c10

// @f4 0x142576c30
namespace f4m_142576c30 {
extern uint8_t DAT_143038680;
void* FUN_1425c3c50(void*);

void* FUN_142576c30(void) {
    return FUN_1425c3c50(&DAT_143038680);
}
}   // namespace f4m_142576c30

// @f4 0x142576c50
namespace f4m_142576c50 {
extern "C" void FUN_1425c3c50(void* self);
extern "C" void FUN_1425b1190(void* self, uint8_t flag);
extern "C" void* DAT_1430386c8;

extern "C" void FUN_142576c50(void* self, uint8_t flag)
{
    uint8_t saved = flag;
    FUN_1425c3c50(&DAT_1430386c8);
    FUN_1425b1190(reinterpret_cast<uint8_t*>(self) + 0xC0, saved);
}
}   // namespace f4m_142576c50

// @f4 0x142576c90
namespace f4m_142576c90 {
struct Object;

struct Object
{
    uint8_t pad0[0xc0];
    unsigned char mc0; // +0xc0
};

void FUN_1425b1070(void*);

void FUN_142576c90(Object* apArg1)
{
    FUN_1425b1070(&apArg1->mc0);
}
}   // namespace f4m_142576c90

// @f4 0x142576cb0
namespace f4m_142576cb0 {
namespace BSPlatform
{
    struct Pair50 { Pair50() throw() : v(_mm_setzero_si128()) {} __m128i v; };
    struct BSErrorLogInfo
    {
        BSErrorLogInfo(uint32_t k, uint32_t m, int64_t p0, int64_t p1) throw()
            : kind(k), module(m), a10(0), a18(0), a20(0), a28(0), a30(0), a38(0), param0(p0), param1(p1), a60(0)
        {
        }
        uint32_t kind;          // 0x00
        uint64_t module;         // 0x08
        uint32_t a10;           // 0x10
        uint64_t a18;
        uint64_t a20;
        uint64_t a28;
        uint32_t a30;           // 0x30
        uint64_t a38;
        int64_t param0;         // 0x40
        int64_t param1;         // 0x48
        Pair50 a50;        // 0x50
        uint64_t a60;           // 0x60
    };

    void LogErrorToBNet(const BSErrorLogInfo& info, const char* message);

    namespace Logger
    {
        enum ClientModule { ClientModule_None };
    }

    class BSBethesdaPlatform
    {
    public:
        static void LogClientErrorToBNet(Logger::ClientModule aeClientModule, __int64 aParam0, __int64 aParam1, const char* apFormat, ...);
    };
}

// src: PC_PDB_2019 0x142576cb0
void BSPlatform::BSBethesdaPlatform::LogClientErrorToBNet(Logger::ClientModule aeClientModule, __int64 aParam0, __int64 aParam1, const char* apFormat, ...)
{
    char szBuffer[0x400] = { 0 };
    va_list args;
    va_start(args, apFormat);
    vsprintf_s(szBuffer, sizeof(szBuffer), apFormat, args);
    va_end(args);

    BSErrorLogInfo logErrorInfo(0x63, aeClientModule, aParam0, aParam1);
    LogErrorToBNet(logErrorInfo, szBuffer);
}
}   // namespace f4m_142576cb0

// @f4 0x142576d70
namespace f4m_142576d70 {
void FUN_14259f5a0();

void FUN_142576d70(void)
{
    FUN_14259f5a0();
    return;
}
}   // namespace f4m_142576d70

// @f4 0x142576d80
namespace f4m_142576d80 {
void FUN_1425a2290();

void FUN_142576d80(void)
{
    FUN_1425a2290();
    return;
}
}   // namespace f4m_142576d80

// @f4 0x142576d90
namespace f4m_142576d90 {
extern "C" {
__declspec(dllimport) long __stdcall GetUserGeoID(unsigned long GeoClass);
__declspec(dllimport) int __stdcall GetGeoInfoW(long Location, unsigned long GeoType, wchar_t* lpGeoData, int cchData, unsigned short LangId);
__declspec(dllimport) int __stdcall WideCharToMultiByte(unsigned int CodePage, unsigned long dwFlags, const wchar_t* lpWideCharStr, int cchWideChar, char* lpMultiByteStr, int cbMultiByte, const char* lpDefaultChar, int* lpUsedDefaultChar);
__declspec(dllimport) int __cdecl _strupr_s(char* str, size_t numberOfElements);
}

struct FixedString_142576d90;
void FUN_140044040(FixedString_142576d90* target, const char* value, int mode);

struct FixedString_142576d90 {
    char* data;
    uint16_t length;

    void SetUppercase(const char* value)
    {
        FUN_140044040(this, value, 2);
        if (data != 0)
            _strupr_s(data, length + 1);
    }
};

struct Target_142576d90 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    FixedString_142576d90 name;
};

extern const char DAT_142c4bb83[];

char* FUN_1425abaa0(uint32_t id);

void FUN_142576d90(Target_142576d90* object, const char* suppliedName)
{
    FixedString_142576d90* name = &object->name;
    FUN_140044040(name, DAT_142c4bb83, 0);

    if (suppliedName != 0 && *suppliedName != 0) {
        name->SetUppercase(suppliedName);
    } else {
        wchar_t wide[16] = { 0 };
        long geoId = GetUserGeoID(16);
        GetGeoInfoW(geoId, 4, wide, 32, 0);
        if (wide[0] != 0) {
            char narrow[16] = { 0 };
            WideCharToMultiByte(65001, 0, wide, -1, narrow, 16, 0, 0);
            name->SetUppercase(narrow);
        }
    }

    if (object->name.length == 0) {
        const char* fallback = FUN_1425abaa0(0xe2);
        name->SetUppercase(fallback);
    }
}
}   // namespace f4m_142576d90

// @f4 0x142576ef0
namespace f4m_142576ef0 {
class DynamicMemoryManagementPol;  // src: symbol registry

template <class T, int32_t N, class Policy>
class BSStringT  // src: symbol registry
{
public:
	bool Set(const T* a_string, uint64_t a_length);

	void MakeLower()
	{
		if (data)
			_strlwr_s(data, length + 1);
	}

	T*       data;     // 00
	uint16_t length;   // 08
	uint16_t maxSize;  // 0A
};

typedef BSStringT<char, -1, DynamicMemoryManagementPol> BSString;

namespace BSPlatform
{
	const char* GetBDKLanguageFromBGSLanguage(const char* a_language);
}

int32_t FUN_1425acda0(const char* a_language);  // language id
const char* FUN_1425acaf0(int32_t a_id);  // language code

extern const char DAT_142c4bb83[];  // ""

class LanguageSettings
{
public:
	void FUN_142576ef0(const char* a_language);

	uint8_t  unk00[0x90];
	BSString language;  // 90
};

void LanguageSettings::FUN_142576ef0(const char* a_language)
{
	language.Set(DAT_142c4bb83, 0);
	if (a_language && *a_language)
		language.Set(FUN_1425acaf0(FUN_1425acda0(BSPlatform::GetBDKLanguageFromBGSLanguage(a_language))), 0);
	if (language.length == 0)
		language.Set(FUN_1425acaf0(2), 2);
	language.MakeLower();
}
}   // namespace f4m_142576ef0

// @f4 0x142576fb0
namespace f4m_142576fb0 {
struct BSCriticalSection {
    CRITICAL_SECTION cs;
    void Lock() { EnterCriticalSection(&cs); }
    void Unlock() { LeaveCriticalSection(&cs); }
};

struct BSCriticalSectionLock {
    BSCriticalSection* pLock;
    explicit BSCriticalSectionLock(BSCriticalSection& lock) : pLock(&lock) {
        pLock->Lock();
    }
    ~BSCriticalSectionLock() {
        if (pLock) {
            pLock->Unlock();
        }
    }
};

template <class T, class Op>
class BSTSingletonSDM {
    uint8_t pad[1];
};

struct BSTSingletonSDMOpStaticBuffer {};

namespace BSPlatform {

class BSAsyncRequestBase {
public:
    virtual ~BSAsyncRequestBase();
    uint8_t asyncProxy[32];
    __int64 iCreateTime;
    uint64_t sName;
    unsigned int uNameCrc32;
};

class BSBethesdaPlatform : public BSTSingletonSDM<BSBethesdaPlatform, BSTSingletonSDMOpStaticBuffer> {
public:
    virtual ~BSBethesdaPlatform();

    bool bEnablePlatform;
    bool bInitialized;
    bool bEditor;
    uint8_t Environment[112];
    uint8_t sCountryCode[16];
    uint8_t sLanguageCode[16];
    void* pAccountManager;
    void* pModsManager;
    void* pCreationClubManager;
    void* pCoreServicesManager;
    uint8_t BizIntEventManager[136];
    std::map<unsigned __int64, BSAsyncRequestBase*> AsyncRequests;
    BSCriticalSection AsyncRequestsCS;
    void* pTerminatedCallback;

private:
    bool AddRequest(unsigned __int64 auiRequestId, BSAsyncRequestBase* apRequest);
};

// src: PC_PDB_2019 0x142576fb0
bool BSBethesdaPlatform::AddRequest(unsigned __int64 auiRequestId, BSAsyncRequestBase* apRequest) {
    if (auiRequestId == static_cast<unsigned __int64>(-1) || !apRequest) {
        return false;
    }

    BSCriticalSectionLock lock(AsyncRequestsCS);
    return AsyncRequests.insert(std::make_pair(auiRequestId, apRequest)).second;
}

}
}   // namespace f4m_142576fb0
