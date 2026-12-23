// src/f4staging/f4blk_142600000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x142602040
namespace f4m_142602040 {
extern void* (*DAT_1465a34b8)(size_t);   // allocator hook

// stand-in for the class constructed by FUN_14265e700
struct Obj_FUN_14265e700 {
	char data[0x22668];
	Obj_FUN_14265e700(void* a, void* b, void* c);
	static void* operator new(size_t size, void* where) { return where; }
	static void operator delete(void* p, void* where) {}
};
Obj_FUN_14265e700* FUN_142602040(void* a, void** b, void* c)
{
	return new (DAT_1465a34b8(sizeof(Obj_FUN_14265e700))) Obj_FUN_14265e700(a, *b, c);
}
}   // namespace f4m_142602040

// @f4 0x1426020b0
namespace f4m_1426020b0 {
extern void* (*DAT_1465a34b8)(size_t);

struct HeadA_142602250 { virtual ~HeadA_142602250(); };
struct HeadB_142602250 { virtual ~HeadB_142602250(); };
struct Src1_142602250 : HeadA_142602250, HeadB_142602250 {};

struct TailA_142602250 { virtual ~TailA_142602250(); void* pad; };
struct TailB_142602250 { virtual ~TailB_142602250(); };
struct Src2_142602250 : TailA_142602250, TailB_142602250 {};
struct Src2_142602250x : TailA_142602250 {};

struct Obj_FUN_142659380 {
    char data[0x5b8];
    Obj_FUN_142659380(void* a, HeadB_142602250* b, void* c, uint8_t d, uint32_t e, TailB_142602250* f, void* g, void* h);
    static void* operator new(size_t, void* p) { return p; }
};

Obj_FUN_142659380* FUN_1426020b0(void* a, Src1_142602250** b, void* c, uint8_t* d, uint32_t* e, Src2_142602250* f, void* g, void* h)
{
    return new (DAT_1465a34b8(sizeof(Obj_FUN_142659380))) Obj_FUN_142659380(a, *b, c, *d, *e, f, g, h);
}
}   // namespace f4m_1426020b0

// @f4 0x142602180
namespace f4m_142602180 {
extern void* (*DAT_1465a34b8)(size_t);
struct PrefixA { unsigned __int64 field00; };
struct InterfaceA { unsigned __int64 field00; };
struct ContextA:public PrefixA,public InterfaceA {};
struct PrefixB { unsigned __int64 field00,field08; };
struct InterfaceB { unsigned __int64 field00; };
struct ContextB:public PrefixB,public InterfaceB {};
class _FUN_142658ff0 { public: _FUN_142658ff0(void*,InterfaceA*,void*,void*,unsigned int,InterfaceB*,void*,void*); };
_FUN_142658ff0* FUN_142602180(void* first,ContextA* const& second,void* third,void* fourth,const unsigned int& fifth,ContextB* sixth,void* seventh,void* eighth) {
 return new(DAT_1465a34b8(0x5b8)) _FUN_142658ff0(first,static_cast<InterfaceA*>(second),third,fourth,fifth,static_cast<InterfaceB*>(sixth),seventh,eighth);
}
}   // namespace f4m_142602180

// @f4 0x142602250
namespace f4m_142602250 {
extern void* (*DAT_1465a34b8)(size_t);

struct HeadA_142602250 { virtual ~HeadA_142602250(); };
struct HeadB_142602250 { virtual ~HeadB_142602250(); };
struct Src1_142602250 : HeadA_142602250, HeadB_142602250 {};

struct TailA_142602250 { virtual ~TailA_142602250(); void* pad; };
struct TailB_142602250 { virtual ~TailB_142602250(); };
struct Src2_142602250 : TailA_142602250, TailB_142602250 {};
struct Src2_142602250x : TailA_142602250 {};

struct Obj_FUN_142659380 {
    char data[0x5b8];
    Obj_FUN_142659380(void* a, HeadB_142602250* b, void* c, uint8_t d, uint32_t e, TailB_142602250* f, void* g, void* h);
    static void* operator new(size_t, void* p) { return p; }
};

Obj_FUN_142659380* FUN_142602250(void* a, Src1_142602250** b, void* c, uint8_t* d, uint32_t* e, Src2_142602250* f, void* g, void* h)
{
    return new (DAT_1465a34b8(sizeof(Obj_FUN_142659380))) Obj_FUN_142659380(a, *b, c, *d, *e, f, g, h);
}
}   // namespace f4m_142602250

// @f4 0x142602320
namespace f4m_142602320 {
extern void* (*DAT_1465a34b8)(size_t);
struct Payload { unsigned __int64 low,high; };
class _FUN_142665120 { public: _FUN_142665120(void*,void*,unsigned int,Payload,void*); };
_FUN_142665120* FUN_142602320(void* first,void* const& second,const unsigned int& third,const Payload& fourth,void* fifth) {
 return new(DAT_1465a34b8(0x22668)) _FUN_142665120(first,second,third,fourth,fifth);
}
}   // namespace f4m_142602320

// @f4 0x1426023b0
namespace f4m_1426023b0 {
extern void* (*DAT_1465a34b8)(size_t);
struct PrefixA { unsigned __int64 field00; };
struct InterfaceA { unsigned __int64 field00; };
struct ContextA:public PrefixA,public InterfaceA {};
struct PrefixB { unsigned __int64 field00,field08; };
struct InterfaceB { unsigned __int64 field00; };
struct ContextB:public PrefixB,public InterfaceB {};
class _FUN_14266c650 { public: _FUN_14266c650(void*,InterfaceA*,void*,unsigned int,InterfaceB*,void*,void*); };
_FUN_14266c650* FUN_1426023b0(void* first,ContextA* const& second,void* third,const unsigned int& fourth,ContextB* fifth,void* sixth,void* seventh) {
 return new(DAT_1465a34b8(0x5b0)) _FUN_14266c650(first,static_cast<InterfaceA*>(second),third,fourth,static_cast<InterfaceB*>(fifth),sixth,seventh);
}
}   // namespace f4m_1426023b0

// @f4 0x142602470
namespace f4m_142602470 {
extern "C" {
typedef unsigned __int64 (*AllocateFn)(unsigned __int64 size);
extern AllocateFn DAT_1465a34b8;
}

inline void* operator new(size_t, void* place) { return place; }
inline void operator delete(void*, void*) {}

namespace FUN_14266a1d0 {
// bnet::GameAccountExternalLinkFlow  // src: PDB 1.10.155
struct GameAccountExternalLinkFlow {
    char storage[0x180];
    GameAccountExternalLinkFlow(void* globalInfo, void* provider, void* user,
                                void* authInfo, int platform, void* network,
                                void* completion, void* callback);
};
}

// bnet::_impl::Memory::New<bnet::GameAccountExternalLinkFlow, ...>  // src: PDB 1.10.155
void* FUN_142602470(void* globalInfo, void** providerRef, void* user,
                    void* authInfo, int* platformRef, void* network,
                    void* completion, void* callback)
{
    void* provider = nullptr;
    void* memory;
    memory = (void*)DAT_1465a34b8(0x180);
    return new (memory) FUN_14266a1d0::GameAccountExternalLinkFlow(
        globalInfo,
        *providerRef != nullptr ? (char*)*providerRef + 8 : provider,
        user, authInfo, *platformRef,
        network != nullptr ? (char*)network + 0x10 : provider,
        completion, callback);
}
}   // namespace f4m_142602470

// @f4 0x142602540
namespace f4m_142602540 {
extern "C" {
typedef unsigned __int64 (*AllocateFn)(unsigned __int64 size);
extern AllocateFn DAT_1465a34b8;
}

inline void* operator new(size_t, void* place) { return place; }
inline void operator delete(void*, void*) {}

namespace FUN_14266d5e0 {
// bnet::GameAccountExternalLinkFlow  // src: PDB 1.10.155
struct GameAccountExternalLinkFlow {
    char storage[0x180];
    GameAccountExternalLinkFlow(void* globalInfo, void* provider, void* user,
                                void* authInfo, int platform, void* network,
                                void* completion, void* callback);
};
}

// bnet::_impl::Memory::New<bnet::GameAccountExternalLinkFlow, ...>  // src: PDB 1.10.155
void* FUN_142602540(void* globalInfo, void** providerRef, void* user,
                    void* authInfo, int* platformRef, void* network,
                    void* completion, void* callback)
{
    void* provider = nullptr;
    void* memory;
    memory = (void*)DAT_1465a34b8(0x180);
    return new (memory) FUN_14266d5e0::GameAccountExternalLinkFlow(
        globalInfo,
        *providerRef != nullptr ? (char*)*providerRef + 8 : provider,
        user, authInfo, *platformRef,
        network != nullptr ? (char*)network + 0x10 : provider,
        completion, callback);
}
}   // namespace f4m_142602540

// @f4 0x142602610
namespace f4m_142602610 {
typedef void* (*AllocateFunction)(size_t size);
extern AllocateFunction DAT_1465a34b8;   // the library's allocation hook

struct Context_FUN_142602610;
struct Handle_FUN_142602610;

struct HeadA_FUN_142602610 { uint64_t head; };
struct InterfaceA_FUN_142602610 { void* p; };
struct OwnerA_FUN_142602610 : HeadA_FUN_142602610, InterfaceA_FUN_142602610 {};

struct HeadB_FUN_142602610 { uint64_t head[2]; };
struct InterfaceB_FUN_142602610 { void* p; };
struct OwnerB_FUN_142602610 : HeadB_FUN_142602610, InterfaceB_FUN_142602610 {};

// A library object built through the library's allocation hook.
class Instance_FUN_14266e0a0 {
public:
	Instance_FUN_14266e0a0(Context_FUN_142602610* context, InterfaceA_FUN_142602610* a, Handle_FUN_142602610* handle, int id,
		InterfaceB_FUN_142602610* b, void* user0, void* user1);

	uint8_t data[0x180];
};

// Creates an instance; null when the allocation fails.
Instance_FUN_14266e0a0* FUN_142602610(Context_FUN_142602610* context, OwnerA_FUN_142602610* const& owner, Handle_FUN_142602610* const& handle,
	const int& id, OwnerB_FUN_142602610* other, void* user0, void* user1)
{
	return new (DAT_1465a34b8(sizeof(Instance_FUN_14266e0a0))) Instance_FUN_14266e0a0(context, owner, handle, id, other, user0, user1);
}
}   // namespace f4m_142602610

// @f4 0x1426026d0
namespace f4m_1426026d0 {
extern "C" void* (*DAT_1465a34b8)(unsigned long long);

// src: reasoned from f4blk_142600000_o2 staging obj (sibling 0x142602e50)
namespace FUN_142669760 {
struct Obj {
    Obj(void* a1, void* p2, void* p3, void* p4, unsigned int p5, void* p6, void* p7, void* p8);
};
}

void* FUN_1426026d0(void* a1, void** a2, void* a3, void* a4,
                    unsigned int* a5, void* a6, void* a7, void* a8)
{
    return new (DAT_1465a34b8(0x180)) FUN_142669760::Obj(
        a1,
        *a2 ? (char*)*a2 + 8 : 0,
        a3,
        a4,
        *a5,
        a6 ? (char*)a6 + 0x10 : 0,
        a7,
        a8);
}
}   // namespace f4m_1426026d0

// @f4 0x1426027a0
namespace f4m_1426027a0 {
extern void* (*DAT_1465a34b8)(size_t);
struct PrefixA { unsigned __int64 field00; };
struct InterfaceA { unsigned __int64 field00; };
struct ContextA:public PrefixA,public InterfaceA {};
struct PrefixB { unsigned __int64 field00,field08; };
struct InterfaceB { unsigned __int64 field00; };
struct ContextB:public PrefixB,public InterfaceB {};
class _FUN_142668cb0 { public: _FUN_142668cb0(void*,InterfaceA*,void*,void*,void*,unsigned int,InterfaceB*,void*,void*); };
_FUN_142668cb0* FUN_1426027a0(void* first,ContextA* const& second,void* third,void* fourth,void* const& fifth,const unsigned int& sixth,ContextB* seventh,void* eighth,void* ninth) {
 return new(DAT_1465a34b8(0x180)) _FUN_142668cb0(first,static_cast<InterfaceA*>(second),third,fourth,fifth,sixth,static_cast<InterfaceB*>(seventh),eighth,ninth);
}
}   // namespace f4m_1426027a0

// @f4 0x142602880
namespace f4m_142602880 {
extern void* (*DAT_1465a34b8)(size_t);
struct PrefixA { unsigned __int64 field00; };
struct InterfaceA { unsigned __int64 field00; };
struct ContextA:public PrefixA,public InterfaceA {};
struct PrefixB { unsigned __int64 field00,field08; };
struct InterfaceB { unsigned __int64 field00; };
struct ContextB:public PrefixB,public InterfaceB {};
class _FUN_14266b190 { public: _FUN_14266b190(void*,InterfaceA*,void*,void*,unsigned int,InterfaceB*,void*,void*); };
_FUN_14266b190* FUN_142602880(void* first,ContextA* const& second,void* const& third,void* const& fourth,const unsigned int& fifth,ContextB* sixth,void* seventh,void* eighth) {
 return new(DAT_1465a34b8(0x180)) _FUN_14266b190(first,static_cast<InterfaceA*>(second),third,fourth,fifth,static_cast<InterfaceB*>(sixth),seventh,eighth);
}
}   // namespace f4m_142602880

// @f4 0x142602950
namespace f4m_142602950 {
typedef void* (*AllocateFunction)(size_t size);
extern AllocateFunction DAT_1465a34b8;   // the library's allocation hook

struct Context_FUN_142602950;
struct Handle_FUN_142602950;

struct HeadA_FUN_142602950 { uint64_t head; };
struct InterfaceA_FUN_142602950 { void* p; };
struct OwnerA_FUN_142602950 : HeadA_FUN_142602950, InterfaceA_FUN_142602950 {};

struct HeadB_FUN_142602950 { uint64_t head[2]; };
struct InterfaceB_FUN_142602950 { void* p; };
struct OwnerB_FUN_142602950 : HeadB_FUN_142602950, InterfaceB_FUN_142602950 {};

// A library object built through the library's allocation hook.
class Instance_FUN_14265a790 {
public:
	Instance_FUN_14265a790(Context_FUN_142602950* context, InterfaceA_FUN_142602950* a, Handle_FUN_142602950* handle, int id,
		InterfaceB_FUN_142602950* b, void* user0, void* user1);

	uint8_t data[0x180];
};

// Creates an instance; null when the allocation fails.
Instance_FUN_14265a790* FUN_142602950(Context_FUN_142602950* context, OwnerA_FUN_142602950* const& owner, Handle_FUN_142602950* const& handle,
	const int& id, OwnerB_FUN_142602950* other, void* user0, void* user1)
{
	return new (DAT_1465a34b8(sizeof(Instance_FUN_14265a790))) Instance_FUN_14265a790(context, owner, handle, id, other, user0, user1);
}
}   // namespace f4m_142602950

// @f4 0x142602a10
namespace f4m_142602a10 {
extern void* (*DAT_1465a34b8)(size_t);
// Opaque request type; the caller supplies the full allocation extent.
class _FUN_142656110 { public: _FUN_142656110(void*,void*,int,int,void*); };
_FUN_142656110* FUN_142602a10(void* first,void* second,const int& third,const int& fourth,void* fifth) {
 return new(DAT_1465a34b8(0x22668)) _FUN_142656110(first,second,third,fourth,fifth);
}
}   // namespace f4m_142602a10

// @f4 0x142602aa0
namespace f4m_142602aa0 {
extern void* (*DAT_1465a34b8)(size_t);
class _FUN_14266f5f0 { public: _FUN_14266f5f0(void*,void*,void*,void*); };
_FUN_14266f5f0* FUN_142602aa0(void* first,void* const& second,void* third,void* fourth) {
 return new(DAT_1465a34b8(0x168)) _FUN_14266f5f0(first,second,third,fourth);
}
}   // namespace f4m_142602aa0

// @f4 0x142602b20
namespace f4m_142602b20 {
namespace bnet { class RecoverPasswordRequest {
public:
    RecoverPasswordRequest(char const *, char const *, char const *);
}; }
extern void* (*DAT_1465a34b8)(size_t);

// src: reasoned from the allocation and RecoverPasswordRequest constructor
bnet::RecoverPasswordRequest* CreateRecoverPasswordRequest(char const * first, char const * const& second, char const * third) {
    void* storage = DAT_1465a34b8(140904);
    return new (storage) bnet::RecoverPasswordRequest(first, second, third);
}
}   // namespace f4m_142602b20

// @f4 0x142602b90
namespace f4m_142602b90 {
extern void* (*DAT_1465a34b8)(size_t);   // allocator hook

// stand-in for the class constructed by FUN_14265eb00
struct Obj_FUN_14265eb00 {
	char data[0x22668];
	Obj_FUN_14265eb00(void* a, void* b, void* c);
	static void* operator new(size_t size, void* where) { return where; }
	static void operator delete(void* p, void* where) {}
};
Obj_FUN_14265eb00* FUN_142602b90(void* a, void** b, void* c)
{
	return new (DAT_1465a34b8(sizeof(Obj_FUN_14265eb00))) Obj_FUN_14265eb00(a, *b, c);
}
}   // namespace f4m_142602b90

// @f4 0x142602c00
namespace f4m_142602c00 {
extern void* (*DAT_1465a34b8)(unsigned __int64 size);   // bnet allocation hook

namespace bnet
{
    class Session;
    class ResendVerificationCallback;

    // src: symbol map (bnet::ResendVerificationRequest constructor)
    class ResendVerificationRequest
    {
    public:
        ResendVerificationRequest(const Session* apSession, const char* apEmail, const ResendVerificationCallback& arCallback);

        char data[0x22668];
    };
}

// src: reasoned name, twin of CreateRecoverPasswordRequest (0x142602b20): allocates a Bethesda.net
// "resend verification e-mail" request through the bnet allocation hook.
bnet::ResendVerificationRequest* CreateResendVerificationRequest(const bnet::Session* apSession, const char* const& arEmail,
    const bnet::ResendVerificationCallback& arCallback)
{
    return new (DAT_1465a34b8(sizeof(bnet::ResendVerificationRequest)))
        bnet::ResendVerificationRequest(apSession, arEmail, arCallback);
}
}   // namespace f4m_142602c00

// @f4 0x142602c70
namespace f4m_142602c70 {
extern void* (*DAT_1465a34b8)(size_t);

class Obj_FUN_1426619e0
{
public:
    Obj_FUN_1426619e0(void* a, void* b, void* c, void* d);
    static void* operator new(size_t, void* p) throw() { return p; }
    static void operator delete(void*, void*) throw() {}
    char pad[0x1c0];
};

Obj_FUN_1426619e0* FUN_142602c70(void* a, void* b, void* c, void* d)
{
    return new (DAT_1465a34b8(sizeof(Obj_FUN_1426619e0))) Obj_FUN_1426619e0(a, b, c, d);
}
}   // namespace f4m_142602c70

// @f4 0x142602cf0
namespace f4m_142602cf0 {
extern void* (*DAT_1465a34b8)(size_t);
struct PrefixA { unsigned __int64 field00; };
struct InterfaceA { unsigned __int64 field00; };
struct ContextA:public PrefixA,public InterfaceA {};
struct PrefixB { unsigned __int64 field00,field08; };
struct InterfaceB { unsigned __int64 field00; };
struct ContextB:public PrefixB,public InterfaceB {};
class _FUN_142654c40 { public: _FUN_142654c40(void*,InterfaceA*,InterfaceB*,void*,void*); };
_FUN_142654c40* FUN_142602cf0(void* first,ContextA* const& second,ContextB* third,void* fourth,void* fifth) {
 return new(DAT_1465a34b8(0x180)) _FUN_142654c40(first,static_cast<InterfaceA*>(second),static_cast<InterfaceB*>(third),fourth,fifth);
}
}   // namespace f4m_142602cf0

// @f4 0x142602d90
namespace f4m_142602d90 {
extern void* (*DAT_1465a34b8)(size_t);
struct PrefixA { unsigned __int64 field00; };
struct InterfaceA { unsigned __int64 field00; };
struct ContextA:public PrefixA,public InterfaceA {};
struct PrefixB { unsigned __int64 field00,field08; };
struct InterfaceB { unsigned __int64 field00; };
struct ContextB:public PrefixB,public InterfaceB {};
class _FUN_142655650 { public: _FUN_142655650(void*,InterfaceA*,void*,unsigned int,InterfaceB*,void*,void*); };
_FUN_142655650* FUN_142602d90(void* first,ContextA* const& second,void* third,const unsigned int& fourth,ContextB* fifth,void* sixth,void* seventh) {
 return new(DAT_1465a34b8(0x180)) _FUN_142655650(first,static_cast<InterfaceA*>(second),third,fourth,static_cast<InterfaceB*>(fifth),sixth,seventh);
}
}   // namespace f4m_142602d90

// @f4 0x142602e50
namespace f4m_142602e50 {
extern "C" void* (*DAT_1465a34b8)(unsigned long long);

// src: reasoned from f4blk_142600000_o2 staging obj
namespace FUN_14266eb20 {
struct Obj {
    Obj(void* a1, void* p2, void* p3, unsigned int v4, void* p5, void* a6, void* a7);
};
}

void* FUN_142602e50(void* a1, void** a2, void** a3, unsigned int* a4, void* a5, void* a6, void* a7)
{
    return new (DAT_1465a34b8(0x180)) FUN_14266eb20::Obj(
        a1,
        *a2 ? (char*)*a2 + 8 : 0,
        *a3,
        *a4,
        a5 ? (char*)a5 + 0x10 : 0,
        a6,
        a7);
}
}   // namespace f4m_142602e50

// @f4 0x142602f10
namespace f4m_142602f10 {
extern void* (*DAT_1465a34b8)(size_t);
// Opaque request type; the caller supplies the full allocation extent.
class _FUN_14265f520 { public: _FUN_14265f520(void*,void*,void*); };
_FUN_14265f520* FUN_142602f10(void* const& first,void* second,void* third) {
 return new(DAT_1465a34b8(0x22668)) _FUN_14265f520(first,second,third);
}
}   // namespace f4m_142602f10

// @f4 0x142602f80
namespace f4m_142602f80 {
extern void* (*DAT_1465a34b8)(size_t);   // allocator hook

// stand-in for the class constructed by FUN_14265db00
struct Obj_FUN_14265db00 {
	char data[0x22668];
	Obj_FUN_14265db00(void* a, void* b, void* c);
	static void* operator new(size_t size, void* where) { return where; }
	static void operator delete(void* p, void* where) {}
};
Obj_FUN_14265db00* FUN_142602f80(void* a, void* b, void* c)
{
	return new (DAT_1465a34b8(sizeof(Obj_FUN_14265db00))) Obj_FUN_14265db00(a, b, c);
}
}   // namespace f4m_142602f80

// @f4 0x142602ff0
namespace f4m_142602ff0 {
extern void* (*DAT_1465a34b8)(size_t);

class Object_FUN_14265b980
{
public:
    Object_FUN_14265b980(void* a, void* b, void* c, void* d, void* e, void* f);
    static void* operator new(size_t, void* p) { return p; }
    char data[0x170];
};

Object_FUN_14265b980* FUN_142602ff0(void* a, void* b, void* c, void** d, void* e, void* f)
{
    return new (DAT_1465a34b8(sizeof(Object_FUN_14265b980))) Object_FUN_14265b980(a, b, c, *d, e, f);
}
}   // namespace f4m_142602ff0
