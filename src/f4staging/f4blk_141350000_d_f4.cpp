// src/f4staging/f4blk_141350000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include <string.h>

// @f4 0x14135d050
namespace f4m_14135d050 {
namespace BSStringPool { class Entry; }

class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();
    BSFixedString& operator=(const BSFixedString& other);
    BSFixedString& operator=(const char* text);
    const char* QString() const;

private:
    BSStringPool::Entry* pData;
};

class FixedLengthMemoryManagementPol {};

template <class T, unsigned int N, class Policy>
class BSStringT
{
public:
    int SPrintF(const char* format, ...);

    T storage[N];
    const T* data;
    uint16_t length;
    uint16_t capacity;
};

namespace BSScript
{
struct IObjectHandlePolicy
{
    virtual ~IObjectHandlePolicy();
    virtual bool HandleIsType(unsigned int type, uint64_t handle) const;
    virtual bool GetHandleType(uint64_t handle, unsigned int& type) const;
    virtual bool IsHandleLoaded(uint64_t handle) const;
    virtual bool IsHandleObjectAvailable(uint64_t handle) const;
    virtual void Unk28();
    virtual uint64_t EmptyHandle() const;
    virtual uint64_t GetHandleForObject(unsigned int type, const void* object) const;
    virtual bool HasParent(uint64_t handle) const;
    virtual uint64_t GetParentHandle(uint64_t handle) const;
    virtual uint64_t GetSaveRemappedHandle(uint64_t handle) const;
    virtual void Unk58();
    virtual void* GetObjectForHandle(unsigned int type, uint64_t handle) const;
    virtual void PersistHandle(uint64_t handle);
    virtual void ReleaseHandle(uint64_t handle);
    virtual void ConvertHandleToString(uint64_t handle, BSFixedString& text) const;
};

class IVirtualMachine
{
public:
    virtual void unk000() = 0;
    virtual void unk008() = 0;
    virtual void unk010() = 0;
    virtual void unk018() = 0;
    virtual void unk020() = 0;
    virtual void unk028() = 0;
    virtual void unk030() = 0;
    virtual void unk038() = 0;
    virtual void unk040() = 0;
    virtual void unk048() = 0;
    virtual void unk050() = 0;
    virtual void unk058() = 0;
    virtual void unk060() = 0;
    virtual void unk068() = 0;
    virtual void unk070() = 0;
    virtual void unk078() = 0;
    virtual void unk080() = 0;
    virtual void unk088() = 0;
    virtual void unk090() = 0;
    virtual void unk098() = 0;
    virtual void unk0a0() = 0;
    virtual void unk0a8() = 0;
    virtual void unk0b0() = 0;
    virtual void unk0b8() = 0;
    virtual void unk0c0() = 0;
    virtual void unk0c8() = 0;
    virtual void unk0d0() = 0;
    virtual void unk0d8() = 0;
    virtual void unk0e0() = 0;
    virtual void unk0e8() = 0;
    virtual void unk0f0() = 0;
    virtual void unk0f8() = 0;
    virtual void unk100() = 0;
    virtual void unk108() = 0;
    virtual void unk110() = 0;
    virtual void unk118() = 0;
    virtual void unk120() = 0;
    virtual void unk128() = 0;
    virtual void unk130() = 0;
    virtual void unk138() = 0;
    virtual void unk140() = 0;
    virtual void unk148() = 0;
    virtual void unk150() = 0;
    virtual void unk158() = 0;
    virtual void unk160() = 0;
    virtual void unk168() = 0;
    virtual void unk170() = 0;
    virtual void unk178() = 0;
    virtual void unk180() = 0;
    virtual void unk188() = 0;
    virtual void unk190() = 0;
    virtual const IObjectHandlePolicy* GetObjectHandlePolicy() = 0;
};
}

struct ScriptMessageContext
{
    TESForm* object;
    BSScript::IVirtualMachine* vm;
};

struct lambda_6a687ddff64d23766f697065ce3dd808
{
    const ScriptMessageContext* context;
    const char* message;
    void operator()(BSFixedString& arMessage) const;
};

extern "C" __declspec(thread) unsigned int DAT_146a8c9c0;

class MemoryContextScope
{
public:
    explicit MemoryContextScope(unsigned int context)
        : previous(DAT_146a8c9c0)
    {
        DAT_146a8c9c0 = context;
    }

    ~MemoryContextScope() { DAT_146a8c9c0 = previous; }

private:
    unsigned int previous;
};

extern const BSFixedString DAT_145add160;
extern const char DAT_142c4bb83[];
extern const char DAT_142d919f8[];

// src: PC_PDB_2019 0x14135d050
void lambda_6a687ddff64d23766f697065ce3dd808::operator()(BSFixedString& arMessage) const
{
    BSFixedString objectName;
    const ScriptMessageContext* script = context;
    {
        MemoryContextScope scope(0x12);
        const BSScript::IObjectHandlePolicy* policy = script->vm->GetObjectHandlePolicy();
        const TESForm* object = script->object;

        if (object)
        {
            const uint64_t handle = policy->GetHandleForObject(object->cFormType, object);
            policy->ConvertHandleToString(handle, objectName);
        }
        else
        {
            objectName = DAT_145add160;
        }
    }

    char messageBuffer[260];
    strncpy_s(messageBuffer, sizeof(messageBuffer), message, sizeof(messageBuffer) - 1);
    messageBuffer[sizeof(messageBuffer) - 1] = '\0';

    BSStringT<char, 520, FixedLengthMemoryManagementPol> errorBuffer;
    errorBuffer.data = 0;
    errorBuffer.length = 0;
    errorBuffer.capacity = 0;
    errorBuffer.SPrintF(DAT_142d919f8, objectName.QString(), messageBuffer);
    arMessage = errorBuffer.data ? errorBuffer.data : DAT_142c4bb83;
    errorBuffer.data = 0;
}
}   // namespace f4m_14135d050

// @f4 0x14135d310
namespace f4m_14135d310 {
// src: PC_PDB_2019 0x14135d310

class BSFixedString {
public:
    const char* m_data;

    BSFixedString();
    ~BSFixedString();
    BSFixedString& operator=(const BSFixedString& rhs);
    BSFixedString& operator=(const char* rhs);
    const char* QString() const;
};

class FixedLengthMemoryManagementPol {
};

template <typename CharT, uint32_t Size, typename MemPol>
class BSStringT {
public:
    CharT m_buffer[Size];
    CharT* m_data;
    uint16_t m_size;
    uint16_t m_capacity;

    BSStringT() : m_data(nullptr), m_size(0), m_capacity(0) {}
    ~BSStringT() { m_data = nullptr; }

    int SPrintF(const char* fmt, ...);

    const char* Get() const {
        return m_data ? m_data : "";
    }
};

struct IObjectHandlePolicy {
    virtual ~IObjectHandlePolicy();
    virtual void vfn01();
    virtual void vfn02();
    virtual void vfn03();
    virtual void vfn04();
    virtual void vfn05();
    virtual void vfn06();
    virtual uint64_t GetHandleForObject(uint32_t typeID, const void* obj);
    virtual void vfn08();
    virtual void vfn09();
    virtual void vfn0a();
    virtual void vfn0b();
    virtual void vfn0c();
    virtual void vfn0d();
    virtual void vfn0e();
    virtual void ConvertHandleToString(uint64_t handle, BSFixedString& out);
};

struct IVirtualMachine {
    virtual void vfn00();
    virtual void vfn01();
    virtual void vfn02();
    virtual void vfn03();
    virtual void vfn04();
    virtual void vfn05();
    virtual void vfn06();
    virtual void vfn07();
    virtual void vfn08();
    virtual void vfn09();
    virtual void vfn0a();
    virtual void vfn0b();
    virtual void vfn0c();
    virtual void vfn0d();
    virtual void vfn0e();
    virtual void vfn0f();
    virtual void vfn10();
    virtual void vfn11();
    virtual void vfn12();
    virtual void vfn13();
    virtual void vfn14();
    virtual void vfn15();
    virtual void vfn16();
    virtual void vfn17();
    virtual void vfn18();
    virtual void vfn19();
    virtual void vfn1a();
    virtual void vfn1b();
    virtual void vfn1c();
    virtual void vfn1d();
    virtual void vfn1e();
    virtual void vfn1f();
    virtual void vfn20();
    virtual void vfn21();
    virtual void vfn22();
    virtual void vfn23();
    virtual void vfn24();
    virtual void vfn25();
    virtual void vfn26();
    virtual void vfn27();
    virtual void vfn28();
    virtual void vfn29();
    virtual void vfn2a();
    virtual void vfn2b();
    virtual void vfn2c();
    virtual void vfn2d();
    virtual void vfn2e();
    virtual void vfn2f();
    virtual void vfn30();
    virtual void vfn31();
    virtual void vfn32();
    virtual IObjectHandlePolicy* GetHandlePolicy();
};

struct ScriptObjectContext {
    void* obj;
    IVirtualMachine* vm;
};

struct FormatScriptMessageLambda {
    ScriptObjectContext* context;
    const char* message;
};

extern BSFixedString DAT_145add160;
extern __declspec(thread) int32_t DAT_146a8c9c0;

struct ScopedAllocContext {
    int32_t previous;

    explicit ScopedAllocContext(int32_t next) {
        previous = DAT_146a8c9c0;
        DAT_146a8c9c0 = next;
    }

    ~ScopedAllocContext() {
        DAT_146a8c9c0 = previous;
    }
};

void FUN_14135d310(FormatScriptMessageLambda* self, BSFixedString& arMessage) {
    BSFixedString objectName;
    {
        ScriptObjectContext* ctx = self->context;
        ScopedAllocContext allocScope(18);
        IObjectHandlePolicy* policy = ctx->vm->GetHandlePolicy();
        if (ctx->obj) {
            uint64_t handle = policy->GetHandleForObject(160, ctx->obj);
            policy->ConvertHandleToString(handle, objectName);
        } else {
            objectName = DAT_145add160;
        }
    }

    char messageBuffer[260];
    strncpy_s(messageBuffer, sizeof(messageBuffer), self->message, 259);
    messageBuffer[259] = '\0';

    BSStringT<char, 520, FixedLengthMemoryManagementPol> errorBuffer;
    errorBuffer.SPrintF("%s: %s.", objectName.QString(), messageBuffer);
    arMessage = errorBuffer.Get();
}
}   // namespace f4m_14135d310
