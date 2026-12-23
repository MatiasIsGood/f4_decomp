// src/f4staging/f4blk_1425b0000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#define _VARIADIC_MAX 10
#include <stdint.h>
#include "Setting.h"
#include <string.h>
#include <functional>
#include <utility>
#include <chrono>
#include <type_traits>

// @f4 0x1425b2070
namespace f4m_1425b2070 {
extern "C" void FUN_140044040(void* self, void* str, bool flag);
extern "C" void* DAT_1438b0c20;
extern "C" void* DAT_1438b0c28;
extern "C" void* DAT_1438b0c30;
extern "C" void* DAT_1438b0c38;
extern "C" void* DAT_1438b0c48;
extern "C" void* DAT_1438b0c50;
extern "C" uint8_t DAT_1438b0c0a;
extern "C" uint8_t DAT_1438b0c0b;
extern "C" uint32_t DAT_1438b0c40;
extern "C" uint8_t DAT_1465a3261;

struct Cls_1425b2070 {
    uint32_t unk00;
    uint32_t unk04;
    uint8_t unk08[0x10];
    uint8_t unk18[0x10];
    uint32_t unk28;
    uint32_t unk2c;
    uint8_t unk30[0x10];
    uint32_t unk40;
    uint8_t unk44;
    uint8_t unk45[0x3];
    uint32_t unk48;
    uint8_t unk4c;
    uint8_t unk4d;
    uint8_t unk4e[0x2];
    uint8_t unk50[0x10];
    uint8_t unk60[0x10];
};

extern "C" void FUN_1425b2070(Cls_1425b2070* self, bool flag)
{
    self->unk00 = 2;
    void* str = DAT_1438b0c20;
    if (flag) {
        str = DAT_1438b0c28;
    }
    FUN_140044040(&self->unk08, str, false);
    FUN_140044040(&self->unk18, DAT_1438b0c30, false);
    self->unk28 = 5;
    self->unk2c = 8;
    FUN_140044040(&self->unk30, DAT_1438b0c38, false);
    self->unk40 = 0x61;
    self->unk44 = DAT_1438b0c0a;
    self->unk48 = DAT_1438b0c40;
    self->unk4c = DAT_1438b0c0b;
    self->unk4d = DAT_1465a3261;
    FUN_140044040(&self->unk50, DAT_1438b0c48, false);
    FUN_140044040(&self->unk60, DAT_1438b0c50, false);
}
}   // namespace f4m_1425b2070

// @f4 0x1425b2140
namespace f4m_1425b2140 {
uint64_t FUN_140044040(uint64_t, uint64_t, uint32_t);

extern uint64_t DAT_1438b0c58;
extern uint64_t DAT_1438b0c60;
extern uint64_t DAT_1438b0c68;
extern uint64_t DAT_1438b0c70;
extern uint8_t DAT_1438b0c44;
extern uint32_t DAT_1438b0c78;
extern uint8_t DAT_1438b0c45;
extern uint8_t DAT_1465a3262;
extern uint64_t DAT_1438b0c80;
extern uint64_t DAT_1438b0c88;

uint64_t FUN_1425b2140(uint64_t arg1, uint64_t arg2)
{
    *reinterpret_cast<uint32_t*>(arg1) = 3;
    const uint64_t value2 = DAT_1438b0c58;
    const uint64_t value3 = DAT_1438b0c60;
    FUN_140044040((arg1 + 8), (static_cast<uint8_t>(arg2) != 0) ? value3 : value2, 0);
    const uint64_t value5 = DAT_1438b0c68;
    FUN_140044040(arg1 + 0x18, value5, 0);
    *reinterpret_cast<uint32_t*>(arg1 + 0x28) = 5;
    *reinterpret_cast<uint32_t*>(arg1 + 0x2c) = 8;
    const uint64_t value9 = DAT_1438b0c70;
    FUN_140044040(arg1 + 0x30, value9, 0);
    *reinterpret_cast<uint32_t*>(arg1 + 0x40) = 0x46;
    const uint8_t value12 = DAT_1438b0c44;
    *reinterpret_cast<uint8_t*>(arg1 + 0x44) = static_cast<uint8_t>(static_cast<uint32_t>(value12));
    const uint32_t value14 = DAT_1438b0c78;
    *reinterpret_cast<uint32_t*>(arg1 + 0x48) = value14;
    const uint8_t value16 = DAT_1438b0c45;
    *reinterpret_cast<uint8_t*>(arg1 + 0x4c) = static_cast<uint8_t>(static_cast<uint32_t>(value16));
    const uint8_t value18 = DAT_1465a3262;
    *reinterpret_cast<uint8_t*>(arg1 + 0x4d) = static_cast<uint8_t>(static_cast<uint32_t>(value18));
    const uint64_t value20 = DAT_1438b0c80;
    FUN_140044040(arg1 + 0x50, value20, 0);
    const uint64_t value22 = DAT_1438b0c88;
    return FUN_140044040(arg1 + 0x60, value22, 0);
}
}   // namespace f4m_1425b2140

// @f4 0x1425b2210
namespace f4m_1425b2210 {
uint64_t FUN_140044040(uint64_t, uint64_t, uint32_t);

extern uint64_t DAT_1438b0c90;
extern uint64_t DAT_1438b0c98;
extern uint64_t DAT_1438b0ca0;
extern uint64_t DAT_1438b0ca8;
extern uint8_t DAT_1438b0c46;
extern uint32_t DAT_1438b0c7c;
extern uint8_t DAT_1438b0c47;
extern uint8_t DAT_1465a3263;
extern uint64_t DAT_1438b0cb0;
extern uint64_t DAT_1438b0cb8;

uint64_t FUN_1425b2210(uint64_t arg1, uint8_t arg2)
{
    *reinterpret_cast<uint32_t*>(arg1) = 5;
    const uint64_t value2 = DAT_1438b0c90;
    const uint64_t value3 = DAT_1438b0c98;
    FUN_140044040((arg1 + 8), (static_cast<uint8_t>(static_cast<uint32_t>(arg2)) != 0) ? value3 : value2, 0);
    const uint64_t value5 = DAT_1438b0ca0;
    FUN_140044040(arg1 + 0x18, value5, 0);
    *reinterpret_cast<uint32_t*>(arg1 + 0x28) = 5;
    *reinterpret_cast<uint32_t*>(arg1 + 0x2c) = 8;
    const uint64_t value9 = DAT_1438b0ca8;
    FUN_140044040(arg1 + 0x30, value9, 0);
    *reinterpret_cast<uint32_t*>(arg1 + 0x40) = 0x46;
    const uint8_t value12 = DAT_1438b0c46;
    *reinterpret_cast<uint8_t*>(arg1 + 0x44) = static_cast<uint8_t>(static_cast<uint32_t>(value12));
    const uint32_t value14 = DAT_1438b0c7c;
    *reinterpret_cast<uint32_t*>(arg1 + 0x48) = value14;
    const uint8_t value16 = DAT_1438b0c47;
    *reinterpret_cast<uint8_t*>(arg1 + 0x4c) = static_cast<uint8_t>(static_cast<uint32_t>(value16));
    const uint8_t value18 = DAT_1465a3263;
    *reinterpret_cast<uint8_t*>(arg1 + 0x4d) = static_cast<uint8_t>(static_cast<uint32_t>(value18));
    const uint64_t value20 = DAT_1438b0cb0;
    FUN_140044040(arg1 + 0x50, value20, 0);
    const uint64_t value22 = DAT_1438b0cb8;
    return FUN_140044040(arg1 + 0x60, value22, 0);
}
}   // namespace f4m_1425b2210

// @f4 0x1425b22e0
namespace f4m_1425b22e0 {
uint64_t FUN_140044040(uint64_t, uint64_t, uint32_t);

extern uint64_t DAT_1438b0cc0;
extern uint64_t DAT_1438b0cc8;
extern uint64_t DAT_1438b0cd0;
extern uint64_t DAT_1438b0cd8;
extern uint8_t DAT_1438b0ce0;
extern uint32_t DAT_1438b0ce4;
extern uint8_t DAT_1438b0ce1;
extern uint8_t DAT_1438b0ce2;
extern uint64_t DAT_1438b0ce8;
extern uint64_t DAT_1438b0cf0;

uint64_t FUN_1425b22e0(uint64_t arg1, uint8_t arg2)
{
    *reinterpret_cast<uint32_t*>(arg1) = 6;
    const uint64_t value2 = DAT_1438b0cc0;
    const uint64_t value3 = DAT_1438b0cc8;
    FUN_140044040((arg1 + 8), (static_cast<uint8_t>(static_cast<uint32_t>(arg2)) != 0) ? value3 : value2, 0);
    const uint64_t value5 = DAT_1438b0cd0;
    FUN_140044040(arg1 + 0x18, value5, 0);
    *reinterpret_cast<uint32_t*>(arg1 + 0x28) = 4;
    *reinterpret_cast<uint32_t*>(arg1 + 0x2c) = 6;
    const uint64_t value9 = DAT_1438b0cd8;
    FUN_140044040(arg1 + 0x30, value9, 0);
    *reinterpret_cast<uint32_t*>(arg1 + 0x40) = 0x49;
    const uint8_t value12 = DAT_1438b0ce0;
    *reinterpret_cast<uint8_t*>(arg1 + 0x44) = static_cast<uint8_t>(static_cast<uint32_t>(value12));
    const uint32_t value14 = DAT_1438b0ce4;
    *reinterpret_cast<uint32_t*>(arg1 + 0x48) = value14;
    const uint8_t value16 = DAT_1438b0ce1;
    *reinterpret_cast<uint8_t*>(arg1 + 0x4c) = static_cast<uint8_t>(static_cast<uint32_t>(value16));
    const uint8_t value18 = DAT_1438b0ce2;
    *reinterpret_cast<uint8_t*>(arg1 + 0x4d) = static_cast<uint8_t>(static_cast<uint32_t>(value18));
    const uint64_t value20 = DAT_1438b0ce8;
    FUN_140044040(arg1 + 0x50, value20, 0);
    const uint64_t value22 = DAT_1438b0cf0;
    return FUN_140044040(arg1 + 0x60, value22, 0);
}
}   // namespace f4m_1425b22e0

// @f4 0x1425b23b0
namespace f4m_1425b23b0 {
uint64_t FUN_140044040(uint64_t, uint64_t, uint32_t);

extern uint64_t DAT_1438b0cf8;
extern uint64_t DAT_1438b0d00;
extern uint64_t DAT_1438b0d08;
extern uint64_t DAT_1438b0d10;
extern uint8_t DAT_1438b0ce3;
extern uint32_t DAT_1438b0d18;
extern uint8_t DAT_1438b0d1c;
extern uint8_t DAT_1438b0d1d;
extern uint64_t DAT_1438b0d20;
extern uint64_t DAT_1438b0d28;

uint64_t FUN_1425b23b0(uint64_t arg1, uint64_t arg2)
{
    *reinterpret_cast<uint32_t*>(arg1) = 7;
    const uint64_t value2 = DAT_1438b0cf8;
    const uint64_t value3 = DAT_1438b0d00;
    FUN_140044040((arg1 + 8), (static_cast<uint8_t>(arg2) != 0) ? value3 : value2, 0);
    const uint64_t value5 = DAT_1438b0d08;
    FUN_140044040(arg1 + 0x18, value5, 0);
    *reinterpret_cast<uint32_t*>(arg1 + 0x28) = 4;
    *reinterpret_cast<uint32_t*>(arg1 + 0x2c) = 6;
    const uint64_t value9 = DAT_1438b0d10;
    FUN_140044040(arg1 + 0x30, value9, 0);
    *reinterpret_cast<uint32_t*>(arg1 + 0x40) = 0x4c;
    const uint8_t value12 = DAT_1438b0ce3;
    *reinterpret_cast<uint8_t*>(arg1 + 0x44) = static_cast<uint8_t>(static_cast<uint32_t>(value12));
    const uint32_t value14 = DAT_1438b0d18;
    *reinterpret_cast<uint32_t*>(arg1 + 0x48) = value14;
    const uint8_t value16 = DAT_1438b0d1c;
    *reinterpret_cast<uint8_t*>(arg1 + 0x4c) = static_cast<uint8_t>(static_cast<uint32_t>(value16));
    const uint8_t value18 = DAT_1438b0d1d;
    *reinterpret_cast<uint8_t*>(arg1 + 0x4d) = static_cast<uint8_t>(static_cast<uint32_t>(value18));
    const uint64_t value20 = DAT_1438b0d20;
    FUN_140044040(arg1 + 0x50, value20, 0);
    const uint64_t value22 = DAT_1438b0d28;
    return FUN_140044040(arg1 + 0x60, value22, 0);
}
}   // namespace f4m_1425b23b0

// @f4 0x1425b2480
namespace f4m_1425b2480 {
extern const char DAT_142c4bb83[];
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;
class MemoryManager {
public:
    void* Allocate(size_t bytes, unsigned alignment, bool aligned);
};
extern void FUN_141b0f450(char* apInstanceBuffer, unsigned int* apuiInitFence);
extern void FUN_141b0f2e0(MemoryManager* self, void* apMem, bool abAlignmentRequired);

template<class T, int N>
class DynamicMemoryManagementPol {
protected:
    size_t Allocate(size_t count, T*& buffer) {
        if (count > static_cast<size_t>(N))
            count = static_cast<size_t>(N);
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        buffer = static_cast<T*>(reinterpret_cast<MemoryManager*>(DAT_1438cc980)->Allocate(count * sizeof(T), 0, false));
        return buffer ? count : 0;
    }
    void Deallocate(T*& buffer) {
        T* allocation = buffer;
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(reinterpret_cast<MemoryManager*>(DAT_1438cc980), allocation, false);
        buffer = 0;
    }
};

template<class T, int N, template<class, int> class Policy>
class BSStringT : public Policy<T, N> {
public:
    T* pString;
    unsigned short sLen;
    unsigned short sMaxLen;

    bool Set(const T* apString, unsigned __int64 auiMaxLen = 0) {
        size_t length = apString ? strlen(apString) : 0;
        size_t required = (auiMaxLen ? auiMaxLen : length) + 1;
        T* old = pString;
        if (required > sMaxLen) {
            size_t capacity = this->Allocate(required, pString);
            sMaxLen = static_cast<unsigned short>(capacity > 65535 ? 65535 : capacity);
            if (required > sMaxLen)
                required = sMaxLen;
        }
        if (required <= length)
            length = required - 1;
        if (pString) {
            if (apString && sMaxLen) {
                size_t bound = length > sMaxLen ? sMaxLen : length;
                if (apString + length > pString && pString + bound > apString)
                    memmove_s(pString, bound, apString, length);
                else
                    memcpy_s(pString, bound, apString, length);
                pString[length] = 0;
                sLen = static_cast<unsigned short>(length > 65535 ? 65535 : length);
            } else {
                if (!apString) {
                    if (required)
                        *pString = 0;
                    else {
                        pString = 0;
                        sMaxLen = 0;
                    }
                }
                sLen = 0;
            }
            if (old && old != pString)
                this->Deallocate(old);
        }
        return length != 0;
    }

    explicit BSStringT(const T* text) : pString(0), sLen(0), sMaxLen(0) {
        Set(text);
    }

    ~BSStringT() {
        if (pString)
            this->Deallocate(pString);
    }

    BSStringT& operator=(const BSStringT& rhs) {
        Set(rhs.c_str());
        return *this;
    }
    const T* c_str() const { return pString ? pString : DAT_142c4bb83; }
};

typedef BSStringT<char, -1, DynamicMemoryManagementPol> BSString;

extern SettingT<INISettingCollection> DAT_1438b0d40, DAT_1438b0d58, DAT_1438b0d70, DAT_1438b0d88;
extern SettingT<INISettingCollection> DAT_1438b0da0, DAT_1438b0db8, DAT_1438b0dd0, DAT_1438b0de8;
extern SettingT<INISettingCollection> DAT_1438b0e00, DAT_1438b0e18, DAT_1438b0e30, DAT_1438b0e48;

namespace BSPlatform {
enum EnvironmentType : int;
class BSBNetEnvironment {
    EnvironmentType eEnvironment;
    BSString sBeamKey;
    BSString sOAuthId;
    int iEntitlementsProductId;
    int iMotdProductId;
    BSString sLoggingKey;
    int iLoggingProductId;
    bool bEnableLogging;
    int iMinHttpResonseStatusToLog;
    bool bEnableEventLogging;
    bool bIsLiveEventLogging;
    BSString sAccountsURL;
    BSString sModsURL;

    void ApplyINIOverrides();
};

// src: PC_PDB_2019 0x1425b2480
void BSBNetEnvironment::ApplyINIOverrides() {
    BSString sbethesdaBeamKey(DAT_1438b0d40.uValue.str);
    if (sbethesdaBeamKey.sLen)
        sBeamKey = sbethesdaBeamKey;

    BSString sbethesdaOAuthId(DAT_1438b0d58.uValue.str);
    if (sbethesdaOAuthId.sLen)
        sOAuthId = sbethesdaOAuthId;

    if (DAT_1438b0d70.uValue.i > 0)
        iEntitlementsProductId = DAT_1438b0d70.uValue.i;
    if (DAT_1438b0d88.uValue.i > 0)
        iMotdProductId = DAT_1438b0d88.uValue.i;

    BSString sbethesdaLoggingKey(DAT_1438b0da0.uValue.str);
    if (sbethesdaLoggingKey.sLen)
        sLoggingKey = sbethesdaLoggingKey;

    if (DAT_1438b0db8.uValue.i > 0)
        iLoggingProductId = DAT_1438b0db8.uValue.i;
    if (DAT_1438b0dd0.uValue.i >= 0)
        bEnableLogging = DAT_1438b0dd0.uValue.i != 0;
    if (DAT_1438b0de8.uValue.i != 0)
        iMinHttpResonseStatusToLog = DAT_1438b0de8.uValue.i;
    if (DAT_1438b0e00.uValue.i >= 0)
        bEnableEventLogging = DAT_1438b0e00.uValue.i != 0;
    if (DAT_1438b0e18.uValue.i >= 0)
        bIsLiveEventLogging = DAT_1438b0e18.uValue.i != 0;

    BSString saccountsURL(DAT_1438b0e30.uValue.str);
    if (saccountsURL.sLen)
        sAccountsURL = saccountsURL;

    BSString smodsURL(DAT_1438b0e48.uValue.str);
    if (smodsURL.sLen)
        sModsURL = smodsURL;
}
}
}   // namespace f4m_1425b2480

// @f4 0x1425b2790
namespace f4m_1425b2790 {
// src: REASONED initializes selected object fields from the argument and defaults.
uint8_t* InitializeFieldsFromArgumentAt0And8And10And18_1425b2790(uint8_t* fields, uint64_t value) {
    *reinterpret_cast<uint64_t*>(fields + 0) = value;
    *reinterpret_cast<uint32_t*>(fields + 8) = 0;
    *reinterpret_cast<uint64_t*>(fields + 16) = 0;
    *reinterpret_cast<uint64_t*>(fields + 24) = 0;
    return fields;
}
}   // namespace f4m_1425b2790

// @f4 0x1425b27b0
namespace f4m_1425b27b0 {
namespace bnet
{
class User;

template <typename T>
class UniquePtr
{
public:
    typedef void (*Deleter)(T*);

    ~UniquePtr()
    {
        reset();
    }

    void reset()
    {
        if (m_deleter)
        {
            m_deleter(m_ptr);
        }
        m_ptr = 0;
    }

    T* m_ptr;
    Deleter m_deleter;
};
}

namespace BSPlatform
{
class BSBethesdaPlatform;

class BSBNetAccountManager
{
public:
    ~BSBNetAccountManager();

    BSBethesdaPlatform* pParent;
    int iEntitlementsProductId;
    bnet::UniquePtr<bnet::User> upUser;
};

// src: PC_PDB_2019 0x1425b27b0
BSBNetAccountManager::~BSBNetAccountManager()
{
    iEntitlementsProductId = 0;
    upUser.reset();
}
}
}   // namespace f4m_1425b27b0

// @f4 0x1425b2810
namespace f4m_1425b2810 {
struct Holder
{
    uint8_t unknown000[8];
    uint32_t value;
    uint8_t unknown00c[4];
    void* pointer;
    void (*release)(void*);
};

void FUN_1425b2810(Holder* holder, uint32_t value)
{
    uint32_t* valueField = &holder->value;
    *valueField = value;
    void (*release)(void*) = holder->release;
    if (release != NULL)
    {
        release(holder->pointer);
        holder->pointer = NULL;
        return;
    }
    holder->pointer = NULL;
}
}   // namespace f4m_1425b2810

// @f4 0x1425b2850
namespace f4m_1425b2850 {
struct CallbackHolder_1425b2850 {
    uint64_t unk00;                 
    uint32_t unk08;                 
    uint32_t unk0C;                 
    void* context;                  
    void (*callback)(void*);        
};

void FUN_1425b2850(CallbackHolder_1425b2850* holder)
{
    uint32_t* flagSlot = &holder->unk08;
    *flagSlot = 0;
    CallbackHolder_1425b2850* self = holder;
    void (*callback)(void*) = self->callback;
    if (callback)
    {
        callback(self->context);
    }
    self->context = 0;
}
}   // namespace f4m_1425b2850

// @f4 0x1425b28a0
namespace f4m_1425b28a0 {
// Does nothing (an empty override or callback).
void FUN_1425b28a0()
{
}
}   // namespace f4m_1425b28a0

// @f4 0x1425b28b0
namespace f4m_1425b28b0 {
struct TargetObject
{
    uint64_t unk00;
    uint8_t unk08;
    uint8_t unk09;
    uint8_t unk0a;
    uint8_t unk0b;
};

extern "C" bool FUN_1425b28b0(TargetObject* self)
{
    TargetObject* target = (TargetObject*)self->unk00;
    if (target != nullptr && target->unk0a != 0)
    {
        return true;
    }
    return false;
}
}   // namespace f4m_1425b28b0

// @f4 0x1425b28d0
namespace f4m_1425b28d0 {
namespace bnet
{
    struct String
    {
        char* pData;
        uint64_t uiLength;
        char* pInlineBuffer;
        uint64_t uiCapacity;
        char cInlineData[8];

        size_t Capacity() const { return static_cast<size_t>(pInlineBuffer - pData); }
        const char* c_str() const
        {
            return (Capacity() != 0) ? pData : cInlineData;
        }
    };

    class User;

    template <class T>
    struct UniquePtr
    {
        T* pObject;
        T* get() const { return pObject; }
    };
}

const char* FUN_1425dfa30(const bnet::User* apUser);
const bnet::String* FUN_1425df890(const bnet::User* apUser);
const bnet::String* FUN_1425df8b0(const bnet::User* apUser);

namespace BSPlatform
{
    class BSBethesdaPlatform
    {
    public:
        uint64_t platformHeader;
        uint16_t platformFlags;
        bool bLoggedIn;
    };

    class BSBNetAccountManager
    {
    public:
        BSBethesdaPlatform* pParent;
        int iEntitlementsProductId;
        bnet::UniquePtr<bnet::User> upUser;

        bool IsLoggedIn(bool abValidateCDP) const;
    };
}

static inline bool IsStringEmpty(const char* apStr)
{
    return (!apStr || !*apStr) ? 1 : 0;
}

// src: PC_PDB_2019 0x1425b28d0
bool BSPlatform::BSBNetAccountManager::IsLoggedIn(bool abValidateCDP) const
{
    bool bResult = false;
    if (pParent && pParent->bLoggedIn && upUser.get())
    {
        const char* pAccount = FUN_1425dfa30(upUser.get());
        const char* pName = FUN_1425df890(upUser.get())->c_str();
        const char* pCDP = FUN_1425df8b0(upUser.get())->c_str();
        if (!IsStringEmpty(pAccount))
        {
            if (!IsStringEmpty(pName))
            {
                if (abValidateCDP)
                    bResult = !IsStringEmpty(pCDP);
                else
                    bResult = true;
            }
        }
    }
    return bResult;
}
}   // namespace f4m_1425b28d0

// @f4 0x1425b2ac0
#pragma push_macro("_VARIADIC_MAX")
namespace f4m_1425b2ac0 {
#define _VARIADIC_MAX 10

extern "C" {
__declspec(dllimport) int64_t __cdecl _Xtime_get_ticks();
extern void* DAT_143038348[];
extern void* DAT_14303b1d0[];
extern void* DAT_143045b20[];
extern void* DAT_14303b1e0[];
extern const char DAT_143045b50[];
extern void* DAT_143045ae8[];
}
extern bool FUN_1425b28d0(const void* acctMgr, bool flag);
extern void FUN_1425b65d0();
extern void* FUN_1400030d0(size_t size);
extern bool FUN_1425b64d0(const void* acctMgr, const char* s);
extern bool FUN_1425b6570(const void* acctMgr, const char* s);
extern void FUN_1425bd620(void* elem);
extern void FUN_1425be470(void* elem);
extern void FUN_142937244(void* ptr, size_t sz, int count, void (*ctor)(void*), void (*dtor)(void*));
extern void FUN_1429372a8(void* ptr, size_t sz, int count, void (*dtor)(void*));
extern void FUN_1425ada40(void* dstOp, void* srcOp);
extern void FUN_141b41ca0(void* str);
extern bool FUN_142576fb0(void* platform, uint64_t reqId, void* req);
extern void FUN_1425c31e0(uint64_t reqId, const char* name);
extern void FUN_142597100(void* op);

class DynamicMemoryManagementPol;
template <class T, int N, class Alloc> class BSStringT;
class BSTArrayHeapAllocator;
template <class T, class Alloc> class BSTArray;

namespace BSPlatform {

enum BNetResult { kBNetResult_OK = 0 };
class BSUserContent;
class BSEntitlement;
struct BSExternalServerStatusInfo;

typedef std::function<void(BNetResult, uint64_t)> Fn_1425b2ac0;

struct AsyncOp_1425b2ac0 {
    uint64_t raw[3];
    uint64_t uiRequestId;
    AsyncOp_1425b2ac0() {}
    AsyncOp_1425b2ac0(const AsyncOp_1425b2ac0& o) { FUN_1425ada40(this, (void*)&o); }
    ~AsyncOp_1425b2ac0() { FUN_142597100(this); }
};

struct BaseCallback_1425b2ac0 {
    void* volatile vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    void* m18;
    void (*m20)(void*);
    void* m28;
    BaseCallback_1425b2ac0() : vtbl(DAT_143045ae8), m08((uint64_t)-1), m10(0), m18(0), m20(0), m28(0) {}
    ~BaseCallback_1425b2ac0() {
        if (m20) {
            m20(m18);
        }
        m18 = 0;
        vtbl = DAT_143038348;
    }
};

struct MidCallback_1425b2ac0 : public BaseCallback_1425b2ac0 {
    uint8_t elems[5 * 0x258];
    MidCallback_1425b2ac0() : BaseCallback_1425b2ac0() {
        FUN_142937244(elems, 0x258, 5, FUN_1425bd620, FUN_1425be470);
    }
    ~MidCallback_1425b2ac0() {
        vtbl = DAT_143045ae8;
        FUN_1429372a8(elems, 0x258, 5, FUN_1425be470);
    }
};

struct CallbackBind_1425b2ac0 : public MidCallback_1425b2ac0 {
    void* pObj;
    void (*pHandler)();
    CallbackBind_1425b2ac0(void* obj, void (*handler)()) : MidCallback_1425b2ac0() {
        vtbl = DAT_143045b20;
        pObj = obj;
        pHandler = handler;
    }
};

struct BSFixedString_1425b2ac0 {
    const char* pData;
    BSFixedString_1425b2ac0() { FUN_141b41ca0(this); }
};

struct BSAsyncRequestBase_1425b2ac0 {
    void* vtbl;
    AsyncOp_1425b2ac0 kOp;
    int64_t iTimestamp;
    BSFixedString_1425b2ac0 kName;
    uint32_t uiFlags;
    uint32_t pad3c;
    BSAsyncRequestBase_1425b2ac0(const AsyncOp_1425b2ac0& arOp)
        : vtbl(DAT_14303b1d0), kOp(arOp), iTimestamp(0), kName(), uiFlags(0) {
        iTimestamp = _Xtime_get_ticks() / 10000;
    }
    ~BSAsyncRequestBase_1425b2ac0() {}
};

struct BSAsyncRequest_1425b2ac0 : public BSAsyncRequestBase_1425b2ac0 {
    Fn_1425b2ac0 kCallback;
    __forceinline void* operator new(size_t sz) { return FUN_1400030d0(sz); }
    void operator delete(void* p);
    Fn_1425b2ac0&& SetVtbl(Fn_1425b2ac0&& arCb) { vtbl = DAT_14303b1e0; return std::move(arCb); }
    BSAsyncRequest_1425b2ac0(const AsyncOp_1425b2ac0& arOp, Fn_1425b2ac0&& arCb)
        : BSAsyncRequestBase_1425b2ac0(arOp), kCallback(SetVtbl(std::move(arCb))) {}
};

struct Platform_1425b2ac0 { uint8_t pad00[0x0a]; uint8_t bInitialized; };

} // namespace BSPlatform

typedef BSPlatform::CallbackBind_1425b2ac0 CallbackBind_t;
typedef BSPlatform::Fn_1425b2ac0 Fn_t;
extern BSPlatform::AsyncOp_1425b2ac0 FUN_142603cc0(const char* user, const char* pass, const BSPlatform::BaseCallback_1425b2ac0& cb);

namespace BSPlatform {

struct BSBNetAccountManager {
    Platform_1425b2ac0* pPlatform;
    int32_t iEnv;
    uint32_t pad0c;
    void* pSession;
    void (*pSessionDestroy)(void*);
    uint64_t LoginAsync(const char* apUser, const char* apPass, Fn_t aCallback);
};

// Submits LoginAsync request and registers its completion callback.
// src: PC_PDB_2019 0x1425b2ac0
uint64_t BSBNetAccountManager::LoginAsync(const char* apUser, const char* apPass, Fn_t aCallback) {
    uint64_t uiReqId = (uint64_t)-1;
    if (pSessionDestroy) {
        pSessionDestroy(pSession);
    }
    pSession = 0;
    if (pPlatform && pPlatform->bInitialized) {
        if (FUN_1425b64d0(this, apUser) && FUN_1425b6570(this, apPass)) {
            AsyncOp_1425b2ac0 op = FUN_142603cc0(apUser, apPass, CallbackBind_t(this, (void(*)())FUN_1425b65d0));
            uiReqId = op.uiRequestId;
            if (uiReqId != (uint64_t)-1) {
                BSAsyncRequest_1425b2ac0* pReq = new BSAsyncRequest_1425b2ac0(op, std::move(aCallback));
                FUN_142576fb0(pPlatform, uiReqId, pReq);
                FUN_1425c31e0(uiReqId, DAT_143045b50);
            }
        } else if (aCallback) {
            aCallback(static_cast<BNetResult>(0x6a), uiReqId);
        }
    }
    return uiReqId;
}

} // namespace BSPlatform
}   // namespace f4m_1425b2ac0
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x1425b2e70
namespace f4m_1425b2e70 {
extern "C" {
__declspec(dllimport) void DAT_1465a34c0(void*) throw();
__declspec(dllimport) void DAT_142c176f8(void*) throw();
}

class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();

private:
    const char* data;
};

namespace bnet
{
class User;
class AccountResult;
enum BNetError : int;

template <class T>
class UniquePtr
{
public:
    UniquePtr() : ptr(nullptr), deleter(nullptr) {}
    ~UniquePtr() { Reset(); }

    void Reset()
    {
        if (deleter)
            deleter(ptr);
        ptr = nullptr;
    }

private:
    T* ptr;
    void (*deleter)(T*);
};

class AccountAuthenticationStatus
{
public:
    struct System
    {
        System();
        ~System();

    private:
        // src: reasoned ABI storage for the opaque authentication system record
        std::aligned_storage<600, 8>::type record;
    };

private:
    System systems[5];
};

class BaseCallback
{
public:
    virtual ~BaseCallback() {}
    virtual void Call() = 0;
    virtual UniquePtr<BaseCallback> BaseClone() const = 0;

};

template <class Result, class Status>
class Callback : public BaseCallback
{
public:
    Callback() : requestID(uint64_t(-1)), completed(false), error(0) {}
    virtual ~Callback() {}
    virtual UniquePtr<BaseCallback> BaseClone() const;
    virtual UniquePtr<Callback> Clone() const = 0;
    virtual UniquePtr<Callback> MakePtr() = 0;

protected:
    uint64_t requestID;
    bool completed;
    Result result;
    uint64_t error;
    Status status;
};

template <class CallbackType, class Receiver>
class CallbackBind;

template <class Result, class Status, class Receiver>
class CallbackBind<Callback<Result, Status>, Receiver> : public Callback<Result, Status>
{
    typedef Callback<Result, Status> CallbackType;
    typedef void (Receiver::*Handler)(uint64_t, Result&&, BNetError, const Status&);

public:
    CallbackBind(Receiver* receiver, Handler handler) : receiver(receiver), handler(handler) {}
    virtual void Call();
    virtual UniquePtr<CallbackType> Clone() const;
    virtual UniquePtr<CallbackType> MakePtr();

private:
    Receiver* receiver;
    Handler handler;
};

namespace _impl
{
class AsyncOperation;

template <class Subject>
class Observer;

template <class T, class Error>
class Observable;

typedef Observer<Observable<AsyncOperation, BNetError>> AsyncObserver;
void FUN_1425ada40(AsyncObserver*, AsyncObserver&&);

template <class Subject>
class Observer
{
public:
    Observer(Observer&& other) { FUN_1425ada40(this, static_cast<Observer&&>(other)); }
    void Release();
    ~Observer() { Release(); }
    uint64_t GetRequestID() const { return requestID; }

private:
    Subject* subject;
    Observer* next;
    Observer* previous;
    uint64_t requestID;
};

template <class T>
class StdAllocator
{
public:
    static void Deallocate(T* ptr) throw() { DAT_1465a34c0(ptr); }
};

namespace _detail
{
template <class Char, int Capacity, bool Overflow, bool NullTerminate, class Allocator>
class FixedString
{
public:
    FixedString(FixedString&&);
    ~FixedString() throw() { Tidy(); }

private:
    void Tidy() throw()
    {
        if (first) {
            DAT_142c176f8(this);
            Allocator::Deallocate(first);
            first = nullptr;
            last = nullptr;
            capacity = nullptr;
        }
    }

private:
    Char* first;
    Char* last;
    Char* capacity;
    Char inlineText[Capacity + NullTerminate];
};
}

template <int Capacity, bool Overflow, bool NullTerminate, class Allocator>
class FixedString : public _detail::FixedString<char, Capacity, Overflow, NullTerminate, Allocator>
{
};
}

class AsyncOperationProxy
{
public:
    AsyncOperationProxy(AsyncOperationProxy&& other) : observer(std::move(other.observer)) {}

    uint64_t GetRequestID() const { return observer.GetRequestID(); }

private:
    _impl::AsyncObserver observer;
};

struct ExternalAuthInfo
{
    typedef _impl::FixedString<1024, true, true, _impl::StdAllocator<char>> Payload;

    virtual ~ExternalAuthInfo() {}
    virtual UniquePtr<ExternalAuthInfo> Clone() const;

protected:
    enum AuthType
    {
        Steam = 2
    };

    ExternalAuthInfo(AuthType type, Payload&& source) : type(type), payload(std::move(source)) {}

private:
    AuthType type;
    _impl::_detail::FixedString<char, 1024, true, true, _impl::StdAllocator<char>> payload;
};

struct SteamExternalAuthInfo : public ExternalAuthInfo
{
    __forceinline SteamExternalAuthInfo(const unsigned char* ticket, uint64_t size)
        : ExternalAuthInfo(Steam, SetPayload(ticket, size))
    {
    }

    virtual UniquePtr<ExternalAuthInfo> Clone() const;

private:
    static Payload SetPayload(const unsigned char* ticket, uint64_t size);
};

AsyncOperationProxy FUN_142603f90(const ExternalAuthInfo&, const BaseCallback&);
}

namespace BSPlatform
{
enum BNetResult : int;
typedef std::function<void(BNetResult, uint64_t)> LoginCallback;

class BSAsyncRequestBase
{
public:
    BSAsyncRequestBase(bnet::AsyncOperationProxy&& proxy)
        : asyncProxy(std::move(proxy)), startTime(0), requestType(0)
    {
        startTime = std::chrono::duration_cast<std::chrono::milliseconds>(
                        std::chrono::system_clock::now().time_since_epoch())
                        .count();
    }

    virtual ~BSAsyncRequestBase();

private:
    bnet::AsyncOperationProxy asyncProxy;
    int64_t startTime;
    BSFixedString name;
    int requestType;
};

void FUN_142599090(void* storage, LoginCallback&& callback);

template <class Callback>
class RequestCallback
{
public:
    explicit RequestCallback(Callback&& source)
    {
        FUN_142599090(&storage.raw, std::move(source));
    }

private:
    struct Storage
    {
        ~Storage() { reinterpret_cast<Callback*>(&raw)->~Callback(); }

        typename std::aligned_storage<sizeof(Callback), std::alignment_of<Callback>::value>::type raw;
    };

    Storage storage;
};

template <class Callback>
class BSAsyncRequest : public BSAsyncRequestBase
{
public:
    BSAsyncRequest(bnet::AsyncOperationProxy&& proxy, Callback&& completion)
        : BSAsyncRequestBase(std::move(proxy)), callback(std::move(completion))
    {
    }

private:
    RequestCallback<Callback> callback;
};

class BSBNetAccountManager;

class BSBethesdaPlatform
{
    friend class BSBNetAccountManager;

private:
    bool AddRequest(uint64_t requestID, BSAsyncRequestBase* request);

    void* platform;
    bool initialized;
    bool shuttingDown;
    bool online;
};

class BSBNetLogger
{
public:
    static void SubmitRequestForLogging(uint64_t requestID, const char* operation);
};

class BSBNetAccountManager
{
public:
    uint64_t LoginSteamAsync(unsigned char* apAppTicket, uint64_t auiTicketSize, LoginCallback aCallback);

private:
    void OnAuthenticate(uint64_t requestID, bnet::UniquePtr<bnet::AccountResult>&& result,
                        bnet::BNetError error, const bnet::AccountAuthenticationStatus& status);

    BSBethesdaPlatform* pParent;
    int iEntitlementsProductId;
    bnet::UniquePtr<bnet::User> upUser;
};

// src: PC_PDB_2019 0x1425b2e70
uint64_t BSBNetAccountManager::LoginSteamAsync(unsigned char* apAppTicket, uint64_t auiTicketSize,
                                              LoginCallback aCallback)
{
    uint64_t requestID = uint64_t(-1);
    upUser.Reset();

    if (pParent && pParent->online && apAppTicket && auiTicketSize) {
        typedef bnet::Callback<bnet::UniquePtr<bnet::AccountResult>, bnet::AccountAuthenticationStatus>
            AuthenticateCallback;
        bnet::AsyncOperationProxy asyncProxy =
            bnet::FUN_142603f90(bnet::SteamExternalAuthInfo(apAppTicket, auiTicketSize),
                               bnet::CallbackBind<AuthenticateCallback, BSBNetAccountManager>(
                                   this, &BSBNetAccountManager::OnAuthenticate));

        requestID = asyncProxy.GetRequestID();
        if (requestID != uint64_t(-1)) {
            BSAsyncRequestBase* request =
                new BSAsyncRequest<LoginCallback>(std::move(asyncProxy), std::move(aCallback));
            pParent->AddRequest(requestID, request);
            BSBNetLogger::SubmitRequestForLogging(requestID, "bnet::Account::ExternalAuthenticate");
        }
    }

    return requestID;
}
}
}   // namespace f4m_1425b2e70
