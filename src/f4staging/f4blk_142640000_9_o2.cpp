// src/f4staging/f4blk_142640000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <vector>
#include <string.h>
#include <windows.h>
#include <Windows.h>
#include <memory>
#include <new>
#include <intrin.h>

// @f4 0x1426492a0
namespace f4m_1426492a0 {
extern "C" __declspec(dllimport) long __stdcall CoInitializeEx(void* reserved, uint32_t coinit);
extern "C" __declspec(dllimport) long __stdcall CoInitializeSecurity(void* secDesc, long cAuthSvc, void* asAuthSvc, void* reserved1, uint32_t authnLevel, uint32_t impLevel, void* authList, uint32_t capabilities, void* reserved3);

struct Cls_1426492a0 {
    uint8_t unk00[0x18];
    uint8_t unk18;
};

extern "C" bool FUN_1426492a0(Cls_1426492a0* self)
{
    long hr = CoInitializeEx(nullptr, 0);
    if (hr == static_cast<long>(0x80010106)) {
        hr = CoInitializeEx(nullptr, 2);
    }
    if (static_cast<uint32_t>(hr) > 1) {
        return false;
    }
    self->unk18 = 1;
    long hr2 = CoInitializeSecurity(nullptr, -1, nullptr, nullptr, 0, 3, nullptr, 0, nullptr);
    unsigned int test = static_cast<unsigned int>(hr2) + 0x80000000U;
    if ((test & 0x80000000U) == 0 && hr2 != static_cast<long>(0x80010119)) {
        return false;
    }
    return true;
}
}   // namespace f4m_1426492a0

// @f4 0x142649340
namespace f4m_142649340 {
struct IEnumWbemClassObject;
struct IWbemContext;

// Local view of the Windows WMI interface: ExecQuery is vtable slot 20.
struct IWbemServices
{
    virtual void Slot00(); virtual void Slot01(); virtual void Slot02(); virtual void Slot03(); virtual void Slot04();
    virtual void Slot05(); virtual void Slot06(); virtual void Slot07(); virtual void Slot08(); virtual void Slot09();
    virtual void Slot10(); virtual void Slot11(); virtual void Slot12(); virtual void Slot13(); virtual void Slot14();
    virtual void Slot15(); virtual void Slot16(); virtual void Slot17(); virtual void Slot18(); virtual void Slot19();
    virtual long __stdcall ExecQuery(wchar_t* language, wchar_t* query, long flags, IWbemContext* context, IEnumWbemClassObject** result);
};

extern void* (*DAT_1465a34b8)(size_t bytes);
extern void (*DAT_1465a34c0)(void* memory);

namespace bnet
{
    class Fingerprint
    {
    private:
        void* unk00;
        void* unk08;
        IWbemServices* services;

        wchar_t* FUN_142648d00(const wchar_t* source);

        static wchar_t* AllocString(const wchar_t* source)
        {
            size_t length = wcslen(source);
            unsigned short bytes = static_cast<unsigned short>(length) * 2;
            wchar_t* block = static_cast<wchar_t*>(DAT_1465a34b8(length * 2 + 6));
            block[0] = bytes;
            block[1] = bytes >> 8;
            for (size_t i = 0; i < length; ++i)
                block[i + 2] = source[i];
            block[length + 2] = 0;
            return block + 2;
        }

        static void FreeString(wchar_t* text)
        {
            DAT_1465a34c0(text - 2);
        }

        bool queryWMI(const wchar_t* query, IEnumWbemClassObject** results);
    };

    // src: symbol bnet::Fingerprint::queryWMI
    bool Fingerprint::queryWMI(const wchar_t* query, IEnumWbemClassObject** results)
    {
        wchar_t* language = AllocString(L"WQL");
        wchar_t* text = FUN_142648d00(query);
        long status = services->ExecQuery(language, text, 0x30, 0, results);
        FreeString(language);
        FreeString(text);
        if (status < 0)
            return false;
        return true;
    }
}
}   // namespace f4m_142649340

// @f4 0x142649420
namespace f4m_142649420 {
extern uint8_t DAT_143058730;
extern uint8_t DAT_143058750;
extern uint8_t DAT_143058768;
extern uint8_t DAT_143058780;
extern uint8_t DAT_143058790;
extern uint8_t DAT_1430587b0;
extern uint8_t DAT_1430587d0;
extern uint8_t DAT_1430587e8;
extern uint8_t DAT_143058810;
extern uint8_t DAT_143058838;
extern uint8_t DAT_143058858;
extern uint8_t DAT_143058870;
extern uint8_t DAT_143058880;
extern uint8_t DAT_1430588a0;
extern uint8_t DAT_1430588b0;
extern uint8_t DAT_1430588c8;
extern uint8_t DAT_1430588e0;
extern uint8_t DAT_143058900;
extern uint8_t DAT_143058930;
extern uint8_t DAT_143058950;
extern uint8_t DAT_143058970;
extern uint8_t DAT_143058980;
extern uint8_t DAT_143058998;

bool FUN_142649010(void* object, void* first, void* second);

struct Object_142649420
{
    void* first;                      
    void* second;                     
};

bool FUN_142649420(void* object)
{
    Object_142649420 entries[25] = {
        { &DAT_143058730, &DAT_143058750 },
        { &DAT_143058730, &DAT_143058768 },
        { &DAT_143058730, &DAT_143058780 },
        { &DAT_143058730, &DAT_143058790 },
        { &DAT_143058730, &DAT_1430587b0 },
        { &DAT_1430587d0, &DAT_143058790 },
        { &DAT_1430587d0, &DAT_1430587e8 },
        { &DAT_1430587d0, &DAT_143058810 },
        { &DAT_1430587d0, &DAT_143058838 },
        { &DAT_1430587d0, &DAT_143058858 },
        { &DAT_1430587d0, &DAT_143058870 },
        { &DAT_143058880, &DAT_1430588a0 },
        { &DAT_143058880, &DAT_143058790 },
        { &DAT_143058880, &DAT_1430588b0 },
        { &DAT_143058880, &DAT_1430588c8 },
        { &DAT_1430588e0, &DAT_1430588a0 },
        { &DAT_1430588e0, &DAT_143058790 },
        { &DAT_1430588e0, &DAT_143058780 },
        { &DAT_1430588e0, &DAT_143058838 },
        { &DAT_143058900, &DAT_143058930 },
        { &DAT_143058900, &DAT_143058780 },
        { &DAT_143058900, &DAT_143058950 },
        { &DAT_143058900, &DAT_143058970 },
        { &DAT_143058900, &DAT_143058980 },
        { &DAT_143058900, &DAT_143058998 },
    };

    for (uint32_t i = 0; i < 25; ++i)
    {
        if (!FUN_142649010(object, entries[i].first, entries[i].second))
            return false;
    }
    return true;
}
}   // namespace f4m_142649420

// @f4 0x142649610
namespace f4m_142649610 {
// bnet-style fixed wide string (same shape as bnet::_impl::_detail::FixedString, PC_PDB_2019 0x1425dc310,
// instantiated for wchar_t): std::vector<wchar_t> storage + length + 48-char inline buffer.
// Neutral stand-in name: this instantiation is not in the symbol map.
class FixedWString_142649610
{
public:
    void FUN_142649610(size_t newLength);       // Resize

private:
    void FUN_142610b40(size_t count);           // grows/reserves the heap storage

    std::vector<wchar_t> m_data;    // 0x00
    size_t m_length;                // 0x18
    wchar_t m_buffer[0x30];         // 0x20
};

void FixedWString_142649610::FUN_142649610(size_t newLength)
{
    if (m_data.capacity() > 0)
    {
        FUN_142610b40(newLength + 1);
    }
    else if (newLength > 0x30)
    {
        FUN_142610b40(newLength + 1);
        memcpy(&m_data[0], m_buffer, m_length + 1);
    }
    else if (newLength > m_length)
    {
        memset(&m_buffer[m_length], 0, newLength - m_length + 1);
    }
    else
    {
        m_buffer[newLength] = 0;
    }
    m_length = newLength;
}
}   // namespace f4m_142649610

// @f4 0x1426496c0
namespace f4m_1426496c0 {
struct Interface_1426496c0
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
};

struct Context_1426496c0
{
    uint64_t unk00;                     
    Interface_1426496c0* unk08;         
    Interface_1426496c0* unk10;         
    uint8_t unk18;                      
};

bool FUN_1426492a0(Context_1426496c0* context);
bool FUN_142648e70(Context_1426496c0* context);
bool FUN_142649420(void*);
bool FUN_142649780(Context_1426496c0* context);

bool FUN_1426496c0(Context_1426496c0* context)
{
    if (!FUN_1426492a0(context))
        return FUN_142649780(context);

    if (!FUN_142648e70(context)) {
        if (context->unk08) {
            context->unk08->unk10();
            context->unk08 = 0;
        }
        if (context->unk10) {
            context->unk10->unk10();
            context->unk10 = 0;
        }
        if (context->unk18)
            CoUninitialize();
        return FUN_142649780(context);
    }

    bool result = FUN_142649420((void*)context);
    if (context->unk08) {
        context->unk08->unk10();
        context->unk08 = 0;
    }
    if (context->unk10) {
        context->unk10->unk10();
        context->unk10 = 0;
    }
    if (context->unk18)
        CoUninitialize();
    return result;
}
}   // namespace f4m_1426496c0

// @f4 0x1426498d0
namespace f4m_1426498d0 {
// Forward declaration for the adapter structure; only the AdapterName field is used in this function.
// The original accesses AdapterName at offset 0x10, so we pad accordingly.
struct IP_ADAPTER_ADDRESSES_LH {
    char pad[0x10];
    char *AdapterName;
};

// The original code uses these as function pointers (global .data variables holding code addresses).
extern unsigned __int64 (__fastcall *DAT_1465a34b8)(unsigned __int64 size);
extern unsigned __int64 (__fastcall *DAT_1465a34c0)(struct IP_ADAPTER_ADDRESSES_LH *adapter);

// External functions as called from the disassembly.
extern int FUN_1426b96d6(int a, int b, int c, unsigned __int64 d, unsigned __int64 e);
extern int FUN_14259b740(char *a1);
extern int FUN_1425e6de0(unsigned __int64 *rcx, unsigned __int64 *rdx, int r8d);

int __fastcall FUN_1426498d0(unsigned __int64 *a1)
{
    unsigned long result;
    unsigned long SizePointer = 0;

    // First call to FUN_1426b96d6 (get adapter list size?)
    result = FUN_1426b96d6(0, 0x20u, 0, 0, (unsigned __int64)&SizePointer);

    if (result == 111) // 0x6f – the original treats this as “need to allocate”
    {
        // Obtain a pointer from the executable’s static data at address DAT_1465A34B8,
        // offset by 448 * SizePointer bytes (the game stores an array of IP_ADAPTER_ADDRESSES_LH there).
        struct IP_ADAPTER_ADDRESSES_LH *v3 = (struct IP_ADAPTER_ADDRESSES_LH *)DAT_1465a34b8(448LL * SizePointer);

        // Second call: actually query the adapter list into the allocated buffer.
        if (FUN_1426b96d6(0, 0x20u, 0, (unsigned __int64)v3, (unsigned __int64)&SizePointer) == 0)
        {
            // Process the adapter name extracted from the returned structure.
            int ret = FUN_14259b740(v3->AdapterName);
            // Pass the original argument a1, the adapter name, and the return value of the previous call.
            FUN_1425e6de0(a1, (unsigned __int64 *)v3->AdapterName, ret);
        }
        // Return the value stored at DAT_1465A34C0, indexed/translated through v3.
        return (int)DAT_1465a34c0(v3);
    }
    // If the first call did not return 0x6f, just propagate the result.
    return (int)result;
}
}   // namespace f4m_1426498d0

// @f4 0x142649a70
namespace f4m_142649a70 {
extern "C" void* DAT_142c185c8;

struct Cls_142649a70 {
    uint8_t unk00[8];
    void* ptr08;
    void* ptr10;
    uint8_t flag18;
};

extern "C" bool FUN_142649a70(Cls_142649a70* self)
{
    void* p = self->ptr08;
    if (p != nullptr) {
        (*(void(**)(void*))(*(uint64_t*)p + 0x10))(p);
        self->ptr08 = nullptr;
    }
    void* q = self->ptr10;
    if (q != nullptr) {
        (*(void(**)(void*))(*(uint64_t*)q + 0x10))(q);
        self->ptr10 = nullptr;
    }
    if (self->flag18 != 0) {
        reinterpret_cast<void(*)()>(DAT_142c185c8)();
    }
    return true;
}
}   // namespace f4m_142649a70

// @f4 0x142649ad0
namespace f4m_142649ad0 {
// Reference: saved FNV lock-initialization wrapper. Target IAT proves InitializeSRWLock, distinct from reference critical-section initialization.
struct Lock {SRWLOCK value;Lock* FUN_142649ad0();};
Lock* Lock::FUN_142649ad0(){InitializeSRWLock(&value);return this;}
}   // namespace f4m_142649ad0

// @f4 0x142649af0
namespace f4m_142649af0 {
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(void* lock);

// src: reasoned tail-call wrapper for AcquireSRWLockExclusive
void __cdecl AcquireSrwLockThunk(void* lock)
{
    AcquireSRWLockExclusive(lock);
}
}   // namespace f4m_142649af0

// @f4 0x142649b00
namespace f4m_142649b00 {
extern void (*DAT_142c17230)(void);

void FUN_142649b00(void)
{
    DAT_142c17230();
    return;
}
}   // namespace f4m_142649b00

// @f4 0x142649b10
namespace f4m_142649b10 {
bool FUN_142649b10(void* lock)
{
    return TryAcquireSRWLockExclusive((PSRWLOCK)lock) != 0;
}
}   // namespace f4m_142649b10

// @f4 0x142649b30
namespace f4m_142649b30 {
extern "C" __declspec(dllimport) unsigned char __stdcall TryAcquireSRWLockShared(void* lock); // src: kernel32 import

// Reasoned: tries to take a shared (read) lock.
bool FUN_142649b30(void* lock)
{
    return TryAcquireSRWLockShared(lock) != 0;
}
}   // namespace f4m_142649b30

// @f4 0x142649b50
namespace f4m_142649b50 {
extern void (*DAT_142c17248)(void);

void FUN_142649b50(void)
{
    DAT_142c17248();
    return;
}
}   // namespace f4m_142649b50

// @f4 0x142649b60
namespace f4m_142649b60 {
extern void (*DAT_142c17240)(void);

void FUN_142649b60(void)
{
    DAT_142c17240();
    return;
}
}   // namespace f4m_142649b60

// @f4 0x142649b70
namespace f4m_142649b70 {
class NiObject {
public:
    bool FUN_142649b70(const NiObject* other);

    void* vtable;
};

bool NiObject::FUN_142649b70(const NiObject* other)
{
    return vtable == other->vtable;
}
}   // namespace f4m_142649b70

// @f4 0x142649b80
namespace f4m_142649b80 {
class NiObject {
public:
    bool IsSameAs(const NiObject* other);

    void* vtable;
};

bool NiObject::IsSameAs(const NiObject* other)
{
    return vtable == other->vtable;
}
}   // namespace f4m_142649b80

// @f4 0x142649b90
namespace f4m_142649b90 {
// A signed 64-bit value at +0x0.
struct Int64Value_142649b90
{
	__int64 m_value;  // 00

	bool FUN_142649b90(const Int64Value_142649b90& a_other) const;
};

// True when this value is not below the other one.
bool Int64Value_142649b90::FUN_142649b90(const Int64Value_142649b90& a_other) const
{
	return m_value >= a_other.m_value;
}
}   // namespace f4m_142649b90

// @f4 0x142649ba0
namespace f4m_142649ba0 {
// FUN_142649ba0: calls the function the global DAT_1465a34b8 points to with 0xe88.
// src: reasoned (name unknown)
extern void (*DAT_1465a34b8)(uint32_t a_value);

void FUN_142649ba0()
{
    DAT_1465a34b8(0xe88);
}
}   // namespace f4m_142649ba0

// @f4 0x142649bb0
namespace f4m_142649bb0 {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void FUN_142649d30(Object* object);

std::unique_ptr<Object, void (*)(Object*)> FUN_142649bb0(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, FUN_142649d30);
}
}   // namespace f4m_142649bb0

// @f4 0x142649be0
namespace f4m_142649be0 {
// A bnet callback wrapper (a Callback with its handler), as far as used here.
struct CallbackWrapper_142649be0
{
	void* m_vtable;
};

typedef void* (*AllocateHook_142649be0)(unsigned long long a_size);
extern AllocateHook_142649be0 DAT_1465a34b8;

typedef std::unique_ptr<CallbackWrapper_142649be0, void (*)(CallbackWrapper_142649be0*)> CallbackPtr_142649be0;

CallbackWrapper_142649be0* FUN_14264a100(void* a_memory, const CallbackWrapper_142649be0& a_other);
CallbackPtr_142649be0 FUN_142649bb0(CallbackWrapper_142649be0* a_wrapper);

// Copies the callback wrapper into a block from the allocation hook and hands it back owned by a unique_ptr
// whose deleter destroys it and frees the block.
CallbackPtr_142649be0 FUN_142649be0(const CallbackWrapper_142649be0& a_other)
{
	void* memory = DAT_1465a34b8(0xe88);
	return FUN_142649bb0(memory ? FUN_14264a100(memory, a_other) : 0);
}
}   // namespace f4m_142649be0

// @f4 0x142649c40
namespace f4m_142649c40 {
// bnet::CallbackFactory::Create<CallbackWrapper<Callback<SessionAuthResult, HttpResponseInfo>, lambda>,
// const CallbackWrapper&>: copies the wrapper into memory from the bnet allocator and hands it to a UniquePtr.
// The lambda's type cannot be named in C++, so the copy is spelled out and the wrapper's vtable is data.

namespace bnet
{
	extern void* (*DAT_1465a34b8)(unsigned __int64 size);   // bnet allocator
	extern const void* const DAT_143058d18;                  // vtable of CallbackWrapper<Callback<SessionAuthResult, HttpResponseInfo>, lambda>

	// src: RTTI (bnet::SessionAuthResult)
	class SessionAuthResult
	{
	public:
		char m_data[0xa28];
	};

	// src: RTTI (bnet::HttpResponseInfo)
	class HttpResponseInfo
	{
	public:
		__int64 m_statusCode;
		__int64 m_contentLength;
		__int64 m_bytesReceived;
		unsigned __int64 m_headersLength;
		char m_headers[0x208];
		unsigned __int64 m_bodyLength;
		char m_body[0x200];
	};

	template <class T>
	class UniquePtr
	{
	public:
		~UniquePtr()
		{
			if (m_ptr)
				m_deleter(m_ptr);
		}

		T* m_ptr;
		void (*m_deleter)(T*);
	};

	// src: RTTI (bnet::Callback<SessionAuthResult, HttpResponseInfo>)
	class SessionAuthCallback
	{
	public:
		const void* m_vftable;        // 000
		void* m_context;              // 008
		bool m_dataSet;               // 010
		SessionAuthResult m_result;   // 018
		HttpResponseInfo m_info;      // A40
	};

	class SessionAuthCallbackWrapper;
	void FUN_1425fdff0(SessionAuthCallbackWrapper* self, const SessionAuthCallbackWrapper* other);   // Callback copy constructor
	UniquePtr<SessionAuthCallbackWrapper> FUN_142649bb0(SessionAuthCallbackWrapper* ptr);           // _impl::UniquePtrFactory::Create

	// src: RTTI (bnet::CallbackWrapper<Callback<SessionAuthResult, HttpResponseInfo>, lambda>)
	class SessionAuthCallbackWrapper : public SessionAuthCallback
	{
	public:
		SessionAuthCallbackWrapper(const SessionAuthCallbackWrapper& other)
		{
			FUN_1425fdff0(this, &other);
			m_vftable = &DAT_143058d18;
			m_owner = other.m_owner;
			m_listener = other.m_listener;
			m_function = other.m_function;
		}

		// the lambda's captures
		void* m_owner;      // E70
		void* m_listener;   // E78
		void* m_function;   // E80
	};

	UniquePtr<SessionAuthCallbackWrapper> FUN_142649c40(const SessionAuthCallbackWrapper& arg1)
	{
		return FUN_142649bb0(new (DAT_1465a34b8(sizeof(SessionAuthCallbackWrapper))) SessionAuthCallbackWrapper(arg1));
	}
}
}   // namespace f4m_142649c40

// @f4 0x142649d00
namespace f4m_142649d00 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_142649d00(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_142649d00

// @f4 0x142649d30
namespace f4m_142649d30 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_142649d30(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_142649d30

// @f4 0x142649d60
namespace f4m_142649d60 {
void FUN_14264a060(unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned int);

unsigned __int64 FUN_142649d60(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3)
{
	FUN_14264a060(auiArg0, auiArg1, auiArg2, auiArg3, 0);
	return auiArg0;
}
}   // namespace f4m_142649d60

// @f4 0x142649d80
namespace f4m_142649d80 {
extern "C" __declspec(dllimport) void* __stdcall FUN_1465a34b8(int);

void FUN_14264a100(void*, void*);

void FUN_142649d80(void* apArg1)
{
    void* result = FUN_1465a34b8(0xe88);
    if (result != 0)
    {
        FUN_14264a100(result, apArg1);
    }
}
}   // namespace f4m_142649d80

// @f4 0x142649db0
namespace f4m_142649db0 {
// src: PC_PDB_2019 0x142649db0
// bnet CallbackWrapper<Callback<SessionAuthResult,HttpResponseInfo>,lambda_588386b9>::Clone

extern "C" {
    extern void* (*const DAT_1465a34b8)(size_t);
    void FUN_1425fdff0(void* self, void const* src) throw(...);
    char DAT_143058d18[]; // CallbackWrapper vftable, from RTTI
}

namespace bnet {

struct CW {
    char m_pad[0xe70];
    void* f_e70;
    void* f_e78;
    void* f_e80;
    CW(const CW& src) throw(...)
    {
        FUN_1425fdff0(this, &src);
        *(void**)this = DAT_143058d18;
        f_e70 = src.f_e70;
        f_e78 = src.f_e78;
        f_e80 = src.f_e80;
    }
};

namespace _impl {

class Memory {
public:
    template <class T, class Arg>
    static T* New(const Arg& arg1) {
        void* ptr = DAT_1465a34b8(sizeof(T));
        return new (ptr) T(arg1);
    }
};

} // namespace _impl
} // namespace bnet

template bnet::CW* bnet::_impl::Memory::New<bnet::CW, bnet::CW const&>(bnet::CW const& arg1);
}   // namespace f4m_142649db0

// @f4 0x142649e40
namespace f4m_142649e40 {
// bnet-style fixed string (same shape as bnet::_impl::_detail::FixedString, PC_PDB_2019 0x1425dc310):
// std::vector<char> storage + length + 2000-char inline buffer. Neutral stand-in name: this
// instantiation's Append (FUN_1425ffab0) is not in the symbol map.
class FixedString_142649e40
{
public:
    FixedString_142649e40& operator=(const FixedString_142649e40& that)
    {
        m_length = 0;
        m_buffer[0] = 0;
        m_data.clear();
        FUN_1425ffab0(that.c_str(), that.length());
        return *this;
    }

private:
    void FUN_1425ffab0(const char* ptr, size_t len);     // Append
    const char* c_str() const { return m_data.capacity() ? &m_data[0] : m_buffer; }
    size_t length() const { return m_length; }

    std::vector<char> m_data;       // 0x00
    size_t m_length;                // 0x18
    char m_buffer[0x7d0];           // 0x20
};

struct Entry_142649e40
{
    FixedString_142649e40 name;     // 0x000
    uint64_t value0;                // 0x7f0
    uint64_t value1;                // 0x7f8
};

struct Owner_142649e40
{
    void FUN_142649e40(const Entry_142649e40& entry);

    char pad[0x578];
    Entry_142649e40 m_entry;        // 0x578
};

void Owner_142649e40::FUN_142649e40(const Entry_142649e40& entry)
{
    m_entry = entry;
}
}   // namespace f4m_142649e40

// @f4 0x142649eb0
namespace f4m_142649eb0 {
namespace bnet {

class BaseTarget_142649eb0 {};
class DerivedSource_142649eb0 : public BaseTarget_142649eb0 {};

template <class T>
class UniquePtr {
public:
    typedef void (*DeleterFn)(T*);
    UniquePtr(T* apPtr, DeleterFn apDeleter) : m_ptr(apPtr), m_deleter(apDeleter) {}
    UniquePtr(UniquePtr&& arOther) : m_ptr(arOther.m_ptr), m_deleter(arOther.m_deleter) { arOther.m_ptr = 0; }
    ~UniquePtr() {
        if (m_deleter) {
            m_deleter(m_ptr);
        }
        m_ptr = 0;
    }
    T* Release() {
        T* p = m_ptr;
        m_ptr = 0;
        m_deleter = 0;
        return p;
    }

protected:
    template <class TargetT, class SourceT>
    static UniquePtr<TargetT> StaticCast(UniquePtr<SourceT>&& ptr, void (*newDeleter)(TargetT*));

public:
    T* m_ptr;
    DeleterFn m_deleter;
};

} // namespace bnet

// Moves ownership from a derived bnet::UniquePtr to a base bnet::UniquePtr with a new deleter.
bnet::UniquePtr<bnet::BaseTarget_142649eb0> FUN_142649eb0(
    bnet::UniquePtr<bnet::DerivedSource_142649eb0>&& ptr,
    void (*newDeleter)(bnet::BaseTarget_142649eb0*))
{
    bnet::UniquePtr<bnet::DerivedSource_142649eb0> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource_142649eb0>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget_142649eb0>(static_cast<bnet::BaseTarget_142649eb0*>(tmp.Release()), newDeleter);
}
}   // namespace f4m_142649eb0

// @f4 0x142649ee0
namespace f4m_142649ee0 {
struct Request142649ee0;
// The completion callback.
void FUN_1425fd830(void* result);
// Base constructor: (request, name, callback, context, flags).
void FUN_142649eb0(Request142649ee0* request, void* name, void (*callback)(void*), void* context, uint32_t flags);

struct Request142649ee0 {
    Request142649ee0* FUN_142649ee0(void* name, void* unused, void* context);
};

// Constructor: the base request with FUN_1425fd830 as its callback.
Request142649ee0* Request142649ee0::FUN_142649ee0(void* name, void* unused, void* context)
{
    FUN_142649eb0(this, name, FUN_1425fd830, context, 0);
    return this;
}
}   // namespace f4m_142649ee0

// @f4 0x142649f10
namespace f4m_142649f10 {
struct RefCounted_142649f10 {
    virtual void FUN_00000000();
    virtual void FUN_00000008();
    uint32_t unk08;
    volatile long refCount;
};

struct Holder_142649f10 {
    void* ptr;
    RefCounted_142649f10* ref;
};

extern "C" void FUN_142649f10(Holder_142649f10* self, void* ptr, RefCounted_142649f10* ref)
{
    if (ref != nullptr) {
        _InterlockedIncrement(&ref->refCount);
    }
    RefCounted_142649f10* old = self->ref;
    if (old != nullptr) {
        if (_InterlockedDecrement(&old->refCount) == 0) {
            old->FUN_00000008();
        }
    }
    self->ref = ref;
    self->ptr = ptr;
}
}   // namespace f4m_142649f10
