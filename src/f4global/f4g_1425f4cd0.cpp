#include "f4_common.h"
#include <intrin.h>
#include <new>
#include <memory>
#include <utility>
#include <windows.h>
#define SECURITY_WIN32
#include <sspi.h>

size_t FUN_14259b740(const char* text);
void FUN_1425f8000(void* log, void* error);
void FUN_1425ddfd0(void* mutex);
void FUN_1425ddfe0(void* mutex);

extern void* (*DAT_1465a34b8)(size_t size);
extern char DAT_14304cdd8[];

namespace bnet { namespace _impl {

template <class T>
class StdAllocator {
public:
    typedef T value_type;
    typedef T* pointer;
    typedef size_t size_type;
    template <class U> struct rebind { typedef StdAllocator<U> other; };

    template <class U> operator StdAllocator<U>() const { StdAllocator<U> other = {}; return other; }
    T* allocate(size_t count);
    void deallocate(T* block, size_t count);
    template <class U> void destroy(U* object) { object->~U(); }
    template <class U, class V> void construct(U* object, V&& value) { new (object) U(value); }
    size_t max_size() const;
};

namespace _detail {

template <class C, int N, int A, int B, class Alloc>
class FixedString {
public:
    explicit FixedString(const C* text) : m_size(0)
    {
        m_buffer[0] = 0;
        Append(text, FUN_14259b740(text));
    }

private:
    void Append(const C* text, size_t length);

    C* m_data;
    size_t m_size;
    C m_buffer[N];
};

} // namespace _detail
}} // namespace bnet::_impl

typedef bnet::_impl::_detail::FixedString<char, 256, 0, 0, bnet::_impl::StdAllocator<char> > ErrorText;

struct ErrorInfo {
    uint64_t code;
    ErrorText text;

    ErrorInfo(uint64_t errorCode, const char* message) : code(errorCode), text(message) {}
};

struct MutexLock {
    void* mutex;
    explicit MutexLock(void* object) : mutex(object) { if (mutex) FUN_1425ddfd0(mutex); }
    ~MutexLock() { if (mutex) FUN_1425ddfe0(mutex); }
};

struct ModuleFree {
    void operator()(HMODULE* module) const;
};

// A shared module handle: VS2012's std::shared_ptr<HMODULE> (a _Ptr_base that releases its reference when destroyed), with the
// two _Resetp instances this unit calls under their addresses.
class ModuleHandle : public std::_Ptr_base<HMODULE> {
public:
    explicit ModuleHandle(HMODULE* apModule) { FUN_1425ef530(apModule); }
    ModuleHandle(HMODULE* apModule, ModuleFree akFree, bnet::_impl::StdAllocator<HMODULE> akAllocator) { FUN_1425ef610(apModule, akFree, akAllocator); }
    ModuleHandle(ModuleHandle&& arOther) throw() : std::_Ptr_base<HMODULE>(std::move(arOther)) {}
    ~ModuleHandle() throw() { this->_Decref(); }

private:
    void FUN_1425ef530(HMODULE* apModule);   // _Resetp
    void FUN_1425ef610(HMODULE* apModule, ModuleFree akFree, bnet::_impl::StdAllocator<HMODULE> akAllocator);   // _Resetp with deleter and allocator
};

// Takes ownership of the module with a control block that holds the deleter and the allocator.
void ModuleHandle::FUN_1425ef610(HMODULE* apModule, ModuleFree akFree, bnet::_impl::StdAllocator<HMODULE> akAllocator)
{
    typedef std::_Ref_count_del_alloc<HMODULE, ModuleFree, bnet::_impl::StdAllocator<HMODULE> > Refd;
    bnet::_impl::StdAllocator<Refd> kAllocator = akAllocator;
    try {
        Refd* pRep = kAllocator.allocate(1);
        ::new (pRep) Refd(apModule, akFree, kAllocator);
        this->_Reset0(apModule, pRep);
        std::_Enable_shared(apModule, pRep);
    } catch (...) {
        akFree(apModule);
        throw;
    }
}

struct SecurityContext {
    uint8_t unk00[0x18];
    uint8_t errorLog[0x368];
    uint8_t errorMutex[0x1a4b0];
    SecurityFunctionTableA functionTable;

    ModuleHandle LoadSecurityModule();
};

// src: reasoned from the strings "Security.dll", "Secur32.dll not found" and "InitSecurityInterfaceA"
ModuleHandle SecurityContext::LoadSecurityModule()
{
    HMODULE module = LoadLibraryA("Security.dll");
    if (!module) {
        ErrorInfo error(0x17000000000003, "Secur32.dll not found");
        {
            MutexLock lock(errorMutex);
            FUN_1425f8000(errorLog, &error);
        }
        return ModuleHandle(static_cast<HMODULE*>(0));
    }

    ModuleHandle handle(new (DAT_1465a34b8(sizeof(HMODULE))) HMODULE(module), ModuleFree(),
                        bnet::_impl::StdAllocator<HMODULE>());

    INIT_SECURITY_INTERFACE_A init =
        reinterpret_cast<INIT_SECURITY_INTERFACE_A>(GetProcAddress(module, "InitSecurityInterfaceA"));
    if (!init) {
        ErrorInfo error(0x17000000000003, "Secur32.dll InitSecurityInterface not found");
        {
            MutexLock lock(errorMutex);
            FUN_1425f8000(errorLog, &error);
        }
        return ModuleHandle(static_cast<HMODULE*>(0));
    }

    PSecurityFunctionTableA table = init();
    if (!table) {
        ErrorInfo error(0x17000000000003, DAT_14304cdd8);
        {
            MutexLock lock(errorMutex);
            FUN_1425f8000(errorLog, &error);
        }
        return ModuleHandle(static_cast<HMODULE*>(0));
    }

    functionTable = *table;
    return static_cast<ModuleHandle&&>(handle);
}
