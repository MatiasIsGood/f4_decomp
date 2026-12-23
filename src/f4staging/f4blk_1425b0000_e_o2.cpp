// src/f4staging/f4blk_1425b0000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <typeinfo>

// @f4 0x1425be020
namespace f4m_1425be020 {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void FUN_1425be020(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace f4m_1425be020

// @f4 0x1425be060
namespace f4m_1425be060 {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void FUN_1425be060(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace f4m_1425be060

// @f4 0x1425be0a0
namespace f4m_1425be0a0 {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void FUN_1425be0a0(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace f4m_1425be0a0

// @f4 0x1425be110
namespace f4m_1425be110 {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void FUN_1425be110(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace f4m_1425be110

// @f4 0x1425be180
namespace f4m_1425be180 {
struct RefStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Release(bool fromOther);
};

struct ObjectStub
{
    void *unk00;
    void *unk08;
    void *unk10;
    RefStub *ref;

    // src: reasoned name - releases the stored reference twice, clearing it after each release.
    void FUN_1425be180();
};

void ObjectStub::FUN_1425be180()
{
    RefStub *held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }

    held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }
}
}   // namespace f4m_1425be180

// @f4 0x1425be1d0
namespace f4m_1425be1d0 {
namespace std
{
	struct _Container_base0
	{
		__declspec(dllimport) void _Orphan_all();
	};
}
extern void (*DAT_1465a34c0)(void* apMemory);

struct Vector3P : std::_Container_base0
{
	void* pFirst;
	void* pLast;
	void* pEnd;
};

void FUN_1425be1d0(Vector3P* apThis)
{
	if (apThis->pFirst)
	{
		apThis->_Orphan_all();
		DAT_1465a34c0(apThis->pFirst);
		apThis->pFirst = 0;
		apThis->pLast = 0;
		apThis->pEnd = 0;
	}
}
}   // namespace f4m_1425be1d0

// @f4 0x1425be210
namespace f4m_1425be210 {
void FUN_1425be470();
void FUN_1429372a8(void*, int, int, void (*)());

void FUN_1425be210(void* apArg1)
{
    FUN_1429372a8(apArg1, 0x258, 5, FUN_1425be470);
}
}   // namespace f4m_1425be210

// @f4 0x1425be230
namespace f4m_1425be230 {
extern "C" {
    extern void (*DAT_1465a34c0)(void*);
}

namespace std {
struct __declspec(dllimport) _Container_base0 {
    void _Orphan_all();
};
}

namespace bnet {
namespace _impl {

template <class T>
struct BNetVector : public std::_Container_base0 {
    T* m_first;
    T* m_last;
    T* m_end;

    void clear() {
        T* first = m_first;
        if (first != m_last) {
            _Orphan_all();
            m_last = m_first;
        }
    }

    ~BNetVector() {
        if (m_first != 0) {
            _Orphan_all();
            DAT_1465a34c0(m_first);
            m_first = 0;
            m_last = 0;
            m_end = 0;
        }
    }
};

template <size_t N>
class FixedString : public BNetVector<char> {
public:
    uint8_t m_pad[N + 8];
};

template <class T, size_t N>
class FixedVector : public BNetVector<T> {
public:
    ~FixedVector() {
        this->clear();
        m_extra = 0;
    }

    uint64_t m_extra;
    T m_buf[N];
};

} // namespace _impl

class AccountQuickCreationInfo {
public:
    ~AccountQuickCreationInfo();

    _impl::FixedString<96> m_email;
    uint32_t m_country;
    uint32_t m_language;
    bool m_newsOfferOptIn;
    bool m_coppaCompliant;
    _impl::FixedString<64> m_username;
    _impl::FixedVector<int, 16> m_legalDocuments;
    bool m_emailVerificationRequired;
};

// src: PC_PDB_2019 0x1425be230
AccountQuickCreationInfo::~AccountQuickCreationInfo() {
}

} // namespace bnet
}   // namespace f4m_1425be230

// @f4 0x1425be300
namespace f4m_1425be300 {
extern char DAT_1438cc980;      // the memory manager
extern int DAT_1438cce00;       // its initialization state (2 = ready)

void FUN_141b0f450(void* manager, int* state);
void FUN_141b0f2e0(void* manager, void* block, bool aligned);

struct BSStringT
{
    ~BSStringT()
    {
        char* p = pString;
        if (p)
        {
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, p, false);
            pString = 0;
        }
    }
    char* pString;
    uint16_t sLen;
};

namespace BSPlatform {

class BSEntitlement
{
public:
    ~BSEntitlement();

    int iEntitlementId;     // 0x00
    int iMappingId;         // 0x04
    int eStatus;            // 0x08
    int pad0c;
    BSStringT sName;        // 0x10
    BSStringT sDescription; // 0x20
};

// src: PC_PDB_2019 0x1425be300
BSEntitlement::~BSEntitlement()
{
}

}
}   // namespace f4m_1425be300

// @f4 0x1425be3b0
namespace f4m_1425be3b0 {
namespace std
{
	struct _Container_base0
	{
		__declspec(dllimport) void _Orphan_all();
	};
}
extern void (*DAT_1465a34c0)(void* apMemory);

struct Vector3P : std::_Container_base0
{
	void* pFirst;
	void* pLast;
	void* pEnd;
};

void FUN_1425be3b0(Vector3P* apThis)
{
	if (apThis->pFirst)
	{
		apThis->_Orphan_all();
		DAT_1465a34c0(apThis->pFirst);
		apThis->pFirst = 0;
		apThis->pLast = 0;
		apThis->pEnd = 0;
	}
}
}   // namespace f4m_1425be3b0

// @f4 0x1425be3f0
namespace f4m_1425be3f0 {
extern const void* const DAT_143045aa8[];
extern void (*DAT_142c176f8)(void* container);
extern void (*DAT_1465a34c0)(void*);

struct Object_1425be3f0
{
    void* begin;    
    void* end;      
    void* limit;    
};

struct AuthInfo_1425be3f0
{
    const void* const* vtable;   
    uint64_t unk08;              
    Object_1425be3f0 buffer;     
};

void FUN_1425be3f0(AuthInfo_1425be3f0* object)
{
    object->vtable = DAT_143045aa8;

    Object_1425be3f0* buffer = &object->buffer;
    if (buffer->begin != 0)
    {
        DAT_142c176f8(buffer);
        DAT_1465a34c0(buffer->begin);
        buffer->begin = 0;
        buffer->end = 0;
        buffer->limit = 0;
    }
}
}   // namespace f4m_1425be3f0

// @f4 0x1425be430
namespace f4m_1425be430 {
extern void* DAT_143045aa8[]; // ??_7ExternalAuthInfo@bnet@@6B@
extern void (*DAT_1465a34c0)(void* block); // frees vector storage

struct Vector_1425be430;
extern void (*DAT_142c176f8)(Vector_1425be430* container); // import: std::_Container_base0::_Orphan_all

// A std::vector-shaped buffer.
struct Vector_1425be430
{
    void Tidy()
    {
        if (first)
        {
            DAT_142c176f8(this);
            DAT_1465a34c0(first);
            first = NULL;
            last = NULL;
            end = NULL;
        }
    }

    void* first; // 0x00
    void* last;  // 0x08
    void* end;   // 0x10
};

// src: RTTI (bnet::ExternalAuthInfo)
struct ExternalAuthInfo_1425be430
{
    void FUN_1425be430(); // destructor

    void**           vtable; // 0x00
    void*            unk08;
    Vector_1425be430 data;   // 0x10
};

void ExternalAuthInfo_1425be430::FUN_1425be430()
{
    vtable = DAT_143045aa8;
    data.Tidy();
}
}   // namespace f4m_1425be430

// @f4 0x1425be470
namespace f4m_1425be470 {
extern "C" void* DAT_142c176f8;
extern "C" void* DAT_1465a34c0;

struct Cls_1425be470 {
    uint8_t unk00[0x18];
    void* unk18;
    void* unk20;
    void* unk28;
    uint8_t unk30[0x108];
    void* unk138;
    void* unk140;
    void* unk148;
};

extern "C" void FUN_1425be470(Cls_1425be470* self)
{
    void* rbx = &self->unk138;
    void* rdi = self;
    if (*reinterpret_cast<void**>(rbx) != nullptr) {
        reinterpret_cast<void(*)(void*)>(DAT_142c176f8)(rbx);
        reinterpret_cast<void(*)(void*)>(DAT_1465a34c0)(*reinterpret_cast<void**>(rbx));
        *reinterpret_cast<void**>(rbx) = nullptr;
        *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rbx) + 8) = nullptr;
        *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rbx) + 0x10) = nullptr;
    }
    if (*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rdi) + 0x18) != nullptr) {
        reinterpret_cast<void(*)(void*)>(DAT_142c176f8)(reinterpret_cast<uint8_t*>(rdi) + 0x18);
        reinterpret_cast<void(*)(void*)>(DAT_1465a34c0)(*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rdi) + 0x18));
        *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rdi) + 0x18) = nullptr;
        *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rdi) + 0x20) = nullptr;
        *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rdi) + 0x28) = nullptr;
    }
}
}   // namespace f4m_1425be470

// @f4 0x1425be4f0
namespace f4m_1425be4f0 {
struct CallbackOwnedPointer1425be4f0 {
    typedef void (*Release)(void*);

    void* object;
    Release release;
};

// src: reasoned name from moving both ownership fields and releasing the old object.
CallbackOwnedPointer1425be4f0* MoveCallbackOwnedPointer_1425be4f0(CallbackOwnedPointer1425be4f0* destination, CallbackOwnedPointer1425be4f0* source)
{
    const CallbackOwnedPointer1425be4f0::Release sourceRelease = source->release;
    const CallbackOwnedPointer1425be4f0::Release previousRelease = destination->release;
    destination->release = sourceRelease;

    void* incoming = source->object;
    source->release = previousRelease;
    void* previous = destination->object;
    destination->object = incoming;

    const CallbackOwnedPointer1425be4f0::Release release = source->release;
    source->object = previous;
    if (release) {
        release(previous);
    }
    source->object = nullptr;
    return destination;
}
}   // namespace f4m_1425be4f0

// @f4 0x1425be560
namespace f4m_1425be560 {
struct CallbackOwnedPointer1425be560 {
    typedef void (*Release)(void*);

    void* object;
    Release release;
};

// src: reasoned name from moving both ownership fields and releasing the old object.
CallbackOwnedPointer1425be560* MoveCallbackOwnedPointer_1425be560(CallbackOwnedPointer1425be560* destination, CallbackOwnedPointer1425be560* source)
{
    const CallbackOwnedPointer1425be560::Release sourceRelease = source->release;
    const CallbackOwnedPointer1425be560::Release previousRelease = destination->release;
    destination->release = sourceRelease;

    void* incoming = source->object;
    source->release = previousRelease;
    void* previous = destination->object;
    destination->object = incoming;

    const CallbackOwnedPointer1425be560::Release release = source->release;
    source->object = previous;
    if (release) {
        release(previous);
    }
    source->object = nullptr;
    return destination;
}
}   // namespace f4m_1425be560

// @f4 0x1425be5d0
namespace f4m_1425be5d0 {
struct CallbackOwnedPointer1425be5d0 {
    typedef void (*Release)(void*);

    void* object;
    Release release;
};

// src: reasoned name from moving both ownership fields and releasing the old object.
CallbackOwnedPointer1425be5d0* MoveCallbackOwnedPointer_1425be5d0(CallbackOwnedPointer1425be5d0* destination, CallbackOwnedPointer1425be5d0* source)
{
    const CallbackOwnedPointer1425be5d0::Release sourceRelease = source->release;
    const CallbackOwnedPointer1425be5d0::Release previousRelease = destination->release;
    destination->release = sourceRelease;

    void* incoming = source->object;
    source->release = previousRelease;
    void* previous = destination->object;
    destination->object = incoming;

    const CallbackOwnedPointer1425be5d0::Release release = source->release;
    source->object = previous;
    if (release) {
        release(previous);
    }
    source->object = nullptr;
    return destination;
}
}   // namespace f4m_1425be5d0

// @f4 0x1425be640
namespace f4m_1425be640 {
struct CallbackOwnedPointer1425be640 {
    typedef void (*Release)(void*);

    void* object;
    Release release;
};

// src: reasoned name from moving both ownership fields and releasing the old object.
CallbackOwnedPointer1425be640* MoveCallbackOwnedPointer_1425be640(CallbackOwnedPointer1425be640* destination, CallbackOwnedPointer1425be640* source)
{
    const CallbackOwnedPointer1425be640::Release sourceRelease = source->release;
    const CallbackOwnedPointer1425be640::Release previousRelease = destination->release;
    destination->release = sourceRelease;

    void* incoming = source->object;
    source->release = previousRelease;
    void* previous = destination->object;
    destination->object = incoming;

    const CallbackOwnedPointer1425be640::Release release = source->release;
    source->object = previous;
    if (release) {
        release(previous);
    }
    source->object = nullptr;
    return destination;
}
}   // namespace f4m_1425be640

// @f4 0x1425be6b0
namespace f4m_1425be6b0 {
struct CallbackOwnedPointer1425be6b0 {
    typedef void (*Release)(void*);

    void* object;
    Release release;
};

// src: reasoned name from moving both ownership fields and releasing the old object.
CallbackOwnedPointer1425be6b0* MoveCallbackOwnedPointer_1425be6b0(CallbackOwnedPointer1425be6b0* destination, CallbackOwnedPointer1425be6b0* source)
{
    const CallbackOwnedPointer1425be6b0::Release sourceRelease = source->release;
    const CallbackOwnedPointer1425be6b0::Release previousRelease = destination->release;
    destination->release = sourceRelease;

    void* incoming = source->object;
    source->release = previousRelease;
    void* previous = destination->object;
    destination->object = incoming;

    const CallbackOwnedPointer1425be6b0::Release release = source->release;
    source->object = previous;
    if (release) {
        release(previous);
    }
    source->object = nullptr;
    return destination;
}
}   // namespace f4m_1425be6b0

// @f4 0x1425be720
namespace f4m_1425be720 {
extern char DAT_142c4bb83[];

void FUN_140044040(void* destination, const char* source, int flags);

struct DialogueEntry_1425be720
{
    uint32_t index;          
    uint32_t unk04;          
    uint32_t unk08;          
    uint32_t unk0c;          
    const char* name;        
    void* unk18;             
    const char* text;        
};

DialogueEntry_1425be720* FUN_1425be720(DialogueEntry_1425be720* destination, const DialogueEntry_1425be720* source)
{
    destination->index = source->index;
    uint32_t* slot = (uint32_t*)&destination->name;
    slot[-3] = source->unk04;
    slot[-2] = source->unk08;

    const char* name = source->name != 0 ? source->name : DAT_142c4bb83;
    FUN_140044040(slot, name, 0);

    const char* text = source->text != 0 ? source->text : DAT_142c4bb83;
    FUN_140044040(&destination->text, text, 0);

    return destination;
}
}   // namespace f4m_1425be720

// @f4 0x1425be910
namespace f4m_1425be910 {
namespace std
{
	__declspec(dllimport) __declspec(noreturn) void _Xbad_function_call();
}
struct Virtual3
{
	virtual void F0();
	virtual void F1();
	virtual void F2(void* apA, void* apB);
};

void FUN_1425be910(char* apThis, int aiA, void* apB)
{
	Virtual3* pImpl = *reinterpret_cast<Virtual3**>(apThis + 0x18);
	if (!pImpl)
		std::_Xbad_function_call();
	pImpl->F2(&aiA, &apB);
}
}   // namespace f4m_1425be910

// @f4 0x1425be950
namespace f4m_1425be950 {
namespace std
{
	__declspec(dllimport) __declspec(noreturn) void _Xbad_function_call();
}
struct Virtual3
{
	virtual void F0();
	virtual void F1();
	virtual void F2(void* apA, void* apB);
};

void FUN_1425be950(char* apThis, int aiA, void* apB)
{
	Virtual3* pImpl = *reinterpret_cast<Virtual3**>(apThis + 0x18);
	if (!pImpl)
		std::_Xbad_function_call();
	pImpl->F2(&aiA, &apB);
}
}   // namespace f4m_1425be950

// @f4 0x1425be990
namespace f4m_1425be990 {
namespace std { __declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_function_call(); }
struct Impl { virtual void v0(); virtual void v1(); virtual void call(int* a, unsigned long long* b, const char** c, const char** d); };
struct FuncClass
{
    char unk00[0x18];
    Impl* _Impl;
    void FUN_1425be990(int r, unsigned long long v1, const char* v2, const char* v3) const;
};
// src: PC_PDB_2019 0x1425be990
void FuncClass::FUN_1425be990(int r, unsigned long long v1, const char* v2, const char* v3) const
{
    if (_Impl == 0)
        std::_Xbad_function_call();
    _Impl->call(&r, &v1, &v2, &v3);
}
}   // namespace f4m_1425be990

// @f4 0x1425be9e0
namespace f4m_1425be9e0 {
extern "C" void FUN_1425be9e0(void* self, void* a2, uint32_t a3, void* a4, void* a5, void* a6, void* a7)
{
    typedef void (*Fn)(void*, uint32_t, void*, void*, void*, void*);
    Fn fn = *reinterpret_cast<Fn*>(self);
    fn(a2, a3, a4, a5, a6, a7);
}
}   // namespace f4m_1425be9e0

// @f4 0x1425bea30
namespace f4m_1425bea30 {
extern "C" void FUN_1425bea30(void* self, void* a2, uint32_t a3, void* a4, void* a5, void* a6, void* a7)
{
    typedef void (*Fn)(void*, uint32_t, void*, void*, void*, void*);
    Fn fn = *reinterpret_cast<Fn*>(self);
    fn(a2, a3, a4, a5, a6, a7);
}
}   // namespace f4m_1425bea30

// @f4 0x1425bea80
namespace f4m_1425bea80 {
struct Dispatcher
{
    void (*invoke)(void* context, uint32_t value, void* data, void* extra);
};

void FUN_1425bea80(Dispatcher* object, void* context, uint32_t value, void* data, void* extra)
{
    object->invoke(context, value, data, extra);
}
}   // namespace f4m_1425bea80

// @f4 0x1425beab0
namespace f4m_1425beab0 {
void FUN_1425bf9a0(void* apThis);

void* FUN_1425beab0(void* apThis)
{
	FUN_1425bf9a0(apThis);
	return apThis;
}
}   // namespace f4m_1425beab0

// @f4 0x1425bead0
namespace f4m_1425bead0 {
class AsyncRequest;
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00; // 2 once the memory manager is initialised

void FUN_1425bd6d0(AsyncRequest* model);
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, uint32_t options);

inline void ReleaseMemory(void* memory)
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(&DAT_1438cc980, memory, 0);
}

class AsyncRequest
{
public:
    // Releases the base-class state and, when the delete flag is set, the object's memory. Returns this.
    AsyncRequest* FUN_1425bead0(uint32_t deleteFlags);
};

AsyncRequest* AsyncRequest::FUN_1425bead0(uint32_t deleteFlags)
{
    FUN_1425bd6d0(this);
    if (deleteFlags & 1)
    {
        ReleaseMemory(this);
    }
    return this;
}
}   // namespace f4m_1425bead0

// @f4 0x1425beb30
namespace f4m_1425beb30 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_1425bd750(void*, int);

void* FUN_1425beb30(void* apArg1, int apArg2)
{
    FUN_1425bd750(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1425beb30

// @f4 0x1425beb90
namespace f4m_1425beb90 {
extern "C" {
    extern void* DAT_143045de8;
    extern void* DAT_143038348;
    extern int DAT_1438cce00;
    extern void* DAT_1438cc980;
    void FUN_141b0f450(void* mgr, int* state);
    void FUN_141b0f2e0(void* mgr, void* p, int zero);
}

struct CallbackBase_1425beb90 {
    void* vftable;
    char unk08[0x10];
    void* m_ctx;
    void (*m_fn)(void*);

    ~CallbackBase_1425beb90() {
        vftable = &DAT_143038348;
    }
};

struct Callback_1425beb90 : public CallbackBase_1425beb90 {
    ~Callback_1425beb90() {
        vftable = &DAT_143045de8;
        if (m_fn) {
            m_fn(m_ctx);
        }
        m_ctx = 0;
    }
};

// src: PC_PDB_2019 0x1425beb90
void* scalar_dtor_1425beb90(Callback_1425beb90* p, unsigned int flags) {
    p->~Callback_1425beb90();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, p, 0);
    }
    return p;
}
}   // namespace f4m_1425beb90

// @f4 0x1425bec20
namespace f4m_1425bec20 {
extern "C" {
    extern void* DAT_143045ee8;
    extern void* DAT_143038348;
    extern int DAT_1438cce00;
    extern void* DAT_1438cc980;
    void FUN_141b0f450(void* mgr, int* state);
    void FUN_141b0f2e0(void* mgr, void* p, int zero);
}

struct CallbackBase_1425bec20 {
    void* vftable;
    char unk08[0x10];
    void* m_ctx;
    void (*m_fn)(void*);

    ~CallbackBase_1425bec20() {
        vftable = &DAT_143038348;
    }
};

struct Callback_1425bec20 : public CallbackBase_1425bec20 {
    ~Callback_1425bec20() {
        vftable = &DAT_143045ee8;
        if (m_fn) {
            m_fn(m_ctx);
        }
        m_ctx = 0;
    }
};

// src: PC_PDB_2019 0x1425bec20
void* scalar_dtor_1425bec20(Callback_1425bec20* p, unsigned int flags) {
    p->~Callback_1425bec20();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, p, 0);
    }
    return p;
}
}   // namespace f4m_1425bec20

// @f4 0x1425becb0
namespace f4m_1425becb0 {
extern "C" {
    extern void* DAT_143045c98;
    extern void* DAT_143038348;
    extern int DAT_1438cce00;
    extern void* DAT_1438cc980;
    void FUN_141b0f450(void* mgr, int* state);
    void FUN_141b0f2e0(void* mgr, void* p, int zero);
}

struct CallbackBase_1425becb0 {
    void* vftable;
    char unk08[0x10];
    void* m_ctx;
    void (*m_fn)(void*);

    ~CallbackBase_1425becb0() {
        vftable = &DAT_143038348;
    }
};

struct Callback_1425becb0 : public CallbackBase_1425becb0 {
    ~Callback_1425becb0() {
        vftable = &DAT_143045c98;
        if (m_fn) {
            m_fn(m_ctx);
        }
        m_ctx = 0;
    }
};

// src: PC_PDB_2019 0x1425becb0
void* scalar_dtor_1425becb0(Callback_1425becb0* p, unsigned int flags) {
    p->~Callback_1425becb0();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, p, 0);
    }
    return p;
}
}   // namespace f4m_1425becb0

// @f4 0x1425bed40
namespace f4m_1425bed40 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(void* manager, int* state);
void FUN_141b0f2e0(void* manager, void* memory, bool aligned);

namespace bnet {

enum BNetError { BNetError_None };

class AccountResult;

template <class T>
class UniquePtr
{
public:
    ~UniquePtr()
    {
        if (deleter)
            deleter(ptr);
        ptr = 0;
    }

    T* ptr;                 // 0x00
    void (*deleter)(T*);    // 0x08
};

class AccountAuthenticationStatus
{
public:
    class System
    {
    public:
        ~System();
        uint64_t data[0x258 / 8];
    };

    System systems[5];
};

class BaseCallback
{
public:
    virtual ~BaseCallback() {}

    static void operator delete(void* memory)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, memory, false);
    }

    uint64_t m_operationId;     // 0x08
    bool m_dataSet;             // 0x10
};

template <class R, class A>
class Callback : public BaseCallback
{
public:
    virtual ~Callback() {}

    void* FUN_1425bed40(uint32_t flags);

    R m_data;                   // 0x18
    BNetError m_error;          // 0x28
    A m_status;                 // 0x30
};

template class Callback<UniquePtr<AccountResult>, AccountAuthenticationStatus>;

}

// src: PC_PDB_2019 0x1425bed40
template <class R, class A>
void* bnet::Callback<R, A>::FUN_1425bed40(uint32_t flags)
{
    this->Callback<R, A>::~Callback();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_1425bed40

// @f4 0x1425bedf0
namespace f4m_1425bedf0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_143038348[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_1425bedf0(void** self, uint32_t flags) {
    *self = DAT_143038348;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1425bedf0

// @f4 0x1425bee40
namespace f4m_1425bee40 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_143038348[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_1425bee40(void** self, uint32_t flags) {
    *self = DAT_143038348;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1425bee40

// @f4 0x1425bee90
namespace f4m_1425bee90 {
extern "C" {
    extern void* DAT_143045de8;
    extern void* DAT_143038348;
    extern int DAT_1438cce00;
    extern void* DAT_1438cc980;
    void FUN_141b0f450(void* mgr, int* state);
    void FUN_141b0f2e0(void* mgr, void* p, int zero);
}

struct CallbackBase_1425bee90 {
    void* vftable;
    char unk08[0x10];
    void* m_ctx;
    void (*m_fn)(void*);

    ~CallbackBase_1425bee90() {
        vftable = &DAT_143038348;
    }
};

struct Callback_1425bee90 : public CallbackBase_1425bee90 {
    ~Callback_1425bee90() {
        vftable = &DAT_143045de8;
        if (m_fn) {
            m_fn(m_ctx);
        }
        m_ctx = 0;
    }
};

// src: PC_PDB_2019 0x1425bee90
void* scalar_dtor_1425bee90(Callback_1425bee90* p, unsigned int flags) {
    p->~Callback_1425bee90();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, p, 0);
    }
    return p;
}
}   // namespace f4m_1425bee90

// @f4 0x1425bef20
namespace f4m_1425bef20 {
extern "C" {
    extern void* DAT_143045ee8;
    extern void* DAT_143038348;
    extern int DAT_1438cce00;
    extern void* DAT_1438cc980;
    void FUN_141b0f450(void* mgr, int* state);
    void FUN_141b0f2e0(void* mgr, void* p, int zero);
}

struct CallbackBase_1425bef20 {
    void* vftable;
    char unk08[0x10];
    void* m_ctx;
    void (*m_fn)(void*);

    ~CallbackBase_1425bef20() {
        vftable = &DAT_143038348;
    }
};

struct Callback_1425bef20 : public CallbackBase_1425bef20 {
    ~Callback_1425bef20() {
        vftable = &DAT_143045ee8;
        if (m_fn) {
            m_fn(m_ctx);
        }
        m_ctx = 0;
    }
};

// src: PC_PDB_2019 0x1425bef20
void* scalar_dtor_1425bef20(Callback_1425bef20* p, unsigned int flags) {
    p->~Callback_1425bef20();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, p, 0);
    }
    return p;
}
}   // namespace f4m_1425bef20

// @f4 0x1425befb0
namespace f4m_1425befb0 {
extern "C" {
    extern void* DAT_143045c98;
    extern void* DAT_143038348;
    extern int DAT_1438cce00;
    extern void* DAT_1438cc980;
    void FUN_141b0f450(void* mgr, int* state);
    void FUN_141b0f2e0(void* mgr, void* p, int zero);
}

struct CallbackBase_1425befb0 {
    void* vftable;
    char unk08[0x10];
    void* m_ctx;
    void (*m_fn)(void*);

    ~CallbackBase_1425befb0() {
        vftable = &DAT_143038348;
    }
};

struct Callback_1425befb0 : public CallbackBase_1425befb0 {
    ~Callback_1425befb0() {
        vftable = &DAT_143045c98;
        if (m_fn) {
            m_fn(m_ctx);
        }
        m_ctx = 0;
    }
};

// src: PC_PDB_2019 0x1425befb0
void* scalar_dtor_1425befb0(Callback_1425befb0* p, unsigned int flags) {
    p->~Callback_1425befb0();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, p, 0);
    }
    return p;
}
}   // namespace f4m_1425befb0
