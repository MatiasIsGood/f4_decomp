// src/f4staging/f4blk_141b60000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include <winsock2.h>
#include <ws2tcpip.h>
#include <stdint.h>
#include <stdlib.h>

// @f4 0x141b67020
namespace f4m_141b67020 {
struct IGCQueue;  // IGCQueue

// BSTArray<IGCQueue*, BSTArrayHeapAllocator>
struct IGCQueuePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void IGCQueuePtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(IGCQueue*));
}
}   // namespace f4m_141b67020

// @f4 0x141b67050
namespace f4m_141b67050 {
void FUN_141b67050(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_141b67050

// @f4 0x141b670b0
namespace f4m_141b670b0 {
extern "C" __declspec(dllimport) int __stdcall WSAStartup(unsigned short version, void* data);

// src: reasoned; the 408-byte WSADATA block
struct WSAData_141b670b0 {
    char data[0x198];
};

// src: Windows import (WSAStartup); starts Winsock 2.2. Name unknown.
int FUN_141b670b0()
{
    WSAData_141b670b0 data;
    return WSAStartup(0x202, &data);
}
}   // namespace f4m_141b670b0

// @f4 0x141b670e0
namespace f4m_141b670e0 {
extern void (*DAT_142c18368)(void);

void FUN_141b670e0(void)
{
    DAT_142c18368();
    return;
}
}   // namespace f4m_141b670e0

// @f4 0x141b670f0
namespace f4m_141b670f0 {
// src: REASONED compares an unsigned field with the requested or fixed value.
bool QwordAt8DiffersWithFFFFFFFFFFFFFFFF(const uint64_t* fields) {
    return fields[1] != 0xffffffffffffffff;
}
}   // namespace f4m_141b670f0

// @f4 0x141b67100
namespace f4m_141b67100 {
extern "C" __declspec(dllimport) int __stdcall shutdown(unsigned long long socket, int how);
extern "C" __declspec(dllimport) int __stdcall WSAGetLastError();

class Socket_141b67100 {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    unsigned long long socket;  // 08
};

// src: Windows import (shutdown with SD_BOTH, WSAGetLastError); shuts the socket down, then vtable slot 2. Name unknown.
void FUN_141b67100(Socket_141b67100* s)
{
    shutdown(s->socket, 2);
    WSAGetLastError();
    s->Slot02();
}
}   // namespace f4m_141b67100

// @f4 0x141b67140
namespace f4m_141b67140 {
extern "C" __declspec(dllimport) int __stdcall closesocket(unsigned long long socket);

class Socket_141b67140 {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    unsigned long long socket;  // 08
};

// src: Windows import (closesocket); closes the socket, marks it invalid and runs vtable slot 3. Name unknown.
void FUN_141b67140(Socket_141b67140* s)
{
    closesocket(s->socket);
    s->socket = (unsigned long long)-1;
    s->Slot03();
}
}   // namespace f4m_141b67140

// @f4 0x141b67170
namespace f4m_141b67170 {
extern "C" __declspec(dllimport) int __stdcall send(void* s, const char* buf, int len, int flags);
extern "C" void FUN_141b676e0(void* self, int result);

extern "C" void* FUN_141b67170(void* self, void* a2, const char* buf, uint64_t len)
{
    void* s = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 8);
    int result = send(s, buf, static_cast<int>(len), 0);
    FUN_141b676e0(a2, result);
    return a2;
}
}   // namespace f4m_141b67170

// @f4 0x141b671b0
namespace f4m_141b671b0 {
// Socket handle of the connection.  src: reasoned name
extern "C" uint32_t DAT_145c05e64;

// Receives data on a socket.  src: reasoned name
extern "C" __declspec(dllimport) int __stdcall recv(uint64_t socket, char* buffer, int length, int flags);

// Records the receive result.  src: reasoned name
void FUN_141b676e0(int* result, int value);

// Connection object handled here.  src: reasoned name
struct Connection {
    char pad000[8];
    uint64_t socket;    // +8
};

// Receives a packet and reports the received length.  src: reasoned name
int* FUN_141b671b0(Connection* self, int* result, char* buffer, size_t length, int64_t* received)
{
    int count = recv(self->socket, buffer, (int)length, 0);
    FUN_141b676e0(result, count);

    *received = ((int32_t)DAT_145c05e64 == *result) ? count : 0;
    return result;
}
}   // namespace f4m_141b671b0

// @f4 0x141b67210
namespace f4m_141b67210 {
extern "C" __declspec(dllimport) int __stdcall shutdown(unsigned long long socket, int how);
extern "C" __declspec(dllimport) int __stdcall WSAGetLastError();

// src: Windows import (shutdown with SD_BOTH, then WSAGetLastError); shuts the socket down both ways. Name unknown.
int FUN_141b67210(unsigned long long socket)
{
    shutdown(socket, 2);
    return WSAGetLastError();
}
}   // namespace f4m_141b67210

// @f4 0x141b67230
namespace f4m_141b67230 {
struct Object
{
	void** pVtable;
	unsigned __int64 u8;
};
extern void* DAT_142e105b8[];

Object* FUN_141b67230(Object* apThis)
{
	apThis->u8 = 0xffffffffffffffff;
	apThis->pVtable = DAT_142e105b8;
	return apThis;
}
}   // namespace f4m_141b67230

// @f4 0x141b67250
namespace f4m_141b67250 {
extern "C" __declspec(dllimport) int __cdecl strcpy_s(char* destination, unsigned long long size, const char* source);

struct Lookup_141b67250 {
    void* unk00;          // 00
    int found;            // 08
    char name[0x104];     // 0c
};

// src: CRT import (strcpy_s); hands out the found name once; false when it was already taken. Name unknown.
bool FUN_141b67250(Lookup_141b67250* lookup, char* destination)
{
    if (lookup->found != 0) {
        return false;
    }
    strcpy_s(destination, 0x104, lookup->name);
    ++lookup->found;
    return true;
}
}   // namespace f4m_141b67250

// @f4 0x141b67290
namespace f4m_141b67290 {
class BSSearchPath;

bool FUN_141b67290(const BSSearchPath*)
{
    return true;
}
}   // namespace f4m_141b67290

// @f4 0x141b672a0
namespace f4m_141b672a0 {
struct MemoryManager;

struct SearchPath
{
    const void* vtable;
    uint32_t flags;
    char directory[260];
    char filename[260];
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
extern const void* DAT_142e105e0;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);
SearchPath* FUN_141b3fd70(SearchPath* path);

SearchPath* FUN_141b672a0()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    SearchPath* path = static_cast<SearchPath*>(
        FUN_141b0efd0(&DAT_1438cc980, sizeof(SearchPath), 0, false));
    if (path)
    {
        FUN_141b3fd70(path);
        path->vtable = &DAT_142e105e0;
        return path;
    }
    return 0;
}
}   // namespace f4m_141b672a0

// @f4 0x141b67310
namespace f4m_141b67310 {
// The object under construction: its vtable pointer comes first.
struct ConstructedObject
{
    const void* vtable;  // 0x00
};

// Base constructor of the object.
void FUN_141b3fd70(ConstructedObject* object);

extern const char DAT_142e105e0;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* FUN_141b67310(ConstructedObject* object)
{
    FUN_141b3fd70(object);
    object->vtable = &DAT_142e105e0;
    return object;
}
}   // namespace f4m_141b67310

// @f4 0x141b67350
namespace f4m_141b67350 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class BSSearchPath;

void FUN_141b3fda0(BSSearchPath* object);  // BSSearchPath's destructor

// src: RTTI (slot 0 of BSSearchPath's vtable, .?AVBSSearchPath@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSSearchPath* object, unsigned int flags)
{
    FUN_141b3fda0(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141b67350

// @f4 0x141b673b0
namespace f4m_141b673b0 {
extern int DAT_145c05e60;
extern unsigned char DAT_145c053b0[];
void FUN_141b6bb10(void*, int);
void FUN_142936bcc(void (*)());
void FUN_142bfdef0();

void* FUN_141b673b0()
{
    if ((DAT_145c05e60 & 1) == 0)
    {
        DAT_145c05e60 = DAT_145c05e60 | 1;
        FUN_141b6bb10(DAT_145c053b0, 6);
        FUN_142936bcc(FUN_142bfdef0);
    }
    return DAT_145c053b0;
}
}   // namespace f4m_141b673b0

// @f4 0x141b67400
namespace f4m_141b67400 {
extern "C" __declspec(dllimport) uintptr_t __stdcall socket(int af, int type, int protocol);
extern "C" void FUN_141b67580(void* self);
extern "C" void FUN_141b67630(void* self);

struct Cls_141b67400 {
    uintptr_t sock;
};

extern "C" Cls_141b67400* FUN_141b67400(Cls_141b67400* self)
{
    self->sock = socket(2, 2, 17);
    FUN_141b67580(self);
    FUN_141b67630(self);
    return self;
}
}   // namespace f4m_141b67400

// @f4 0x141b67440
namespace f4m_141b67440 {
extern "C" __declspec(dllimport) int __stdcall recvfrom(uintptr_t s, char* buf, int len, int flags, void* from, int* fromlen);

extern int DAT_145c05e64;

struct Socket_141b67440
{
    uintptr_t handle;
};

int* FUN_141b676e0(int* result, int socketResult);

int* FUN_141b67440(Socket_141b67440* socket, int* result, char* buffer, int length, int64_t* received, void* from)
{
    int fromLength = 0x10;
    int count = recvfrom(socket->handle, buffer, length, 0, from, &fromLength);
    FUN_141b676e0(result, count);
    int value = 0;
    if (DAT_145c05e64 == *result)
        value = count;
    *received = value;
    return result;
}
}   // namespace f4m_141b67440

// @f4 0x141b674c0
namespace f4m_141b674c0 {
extern "C" __declspec(dllimport) int __stdcall sendto(uintptr_t s, const char* buf, int len, int flags, const void* to, int tolen);

// The send result.
struct Result_141b674c0
{
    Result_141b674c0() {}
    int32_t value;
};

void FUN_141b676e0(Result_141b674c0* result, int sent); // build from sendto's return

struct Socket_141b674c0
{
    Result_141b674c0 FUN_141b674c0(const char* buffer, int length, const void* address); // send to

    uintptr_t socket; // 0x00
};

Result_141b674c0 Socket_141b674c0::FUN_141b674c0(const char* buffer, int length, const void* address)
{
    Result_141b674c0 result;
    FUN_141b676e0(&result, sendto(socket, buffer, length, 0, address, 16));
    return result;
}
}   // namespace f4m_141b674c0

// @f4 0x141b67510
namespace f4m_141b67510 {
extern "C" void FUN_141b67580(void* self);
extern "C" void FUN_141b67630(void* self);
extern "C" __declspec(dllimport) uintptr_t __stdcall socket(int af, int type, int protocol);
extern "C" void* DAT_142c18398;

struct Socket_141b67510 {
    uintptr_t handle;
};

extern "C" void FUN_141b67510(Socket_141b67510* self)
{
    self->handle = socket(2, 2, 17);
    FUN_141b67580(self);
    FUN_141b67630(self);
}
}   // namespace f4m_141b67510

// @f4 0x141b67550
namespace f4m_141b67550 {
// FUN_141b67550
//
// Makes an internet socket and hands the handle back through the caller's
// storage.  Whatever the call gives back is stored as it is: nothing here
// compares it against the value that marks a failed socket, so deciding whether
// the socket came out usable is left to the caller.

// Winsock's socket(), reached through the import table.  Its handle is a
// pointer-sized value, which is how wide the caller's storage for it is.
extern "C" __declspec(dllimport) uintptr_t __stdcall socket(int family, int type,
                                                            int protocol);

// The socket asked for: an IPv4 internet socket, of stream type, for the UDP
// protocol.
enum
{
    internetFamily = 2,  // an IPv4 internet address
    streamType     = 2,  // a connected byte stream
    udpProtocol    = 17  // the user datagram protocol
};

void FUN_141b67550(uintptr_t* handle)
{
    *handle = socket(internetFamily, streamType, udpProtocol);
}
}   // namespace f4m_141b67550

// @f4 0x141b67580
namespace f4m_141b67580 {
class BSUDPSocket
{
private:
    unsigned __int64 Socket;

    void SetOptions() const;
};

// src: PC_PDB_2019 0x141b67580
void BSUDPSocket::SetOptions() const
{
    int iv6only = 0;
    setsockopt((SOCKET)Socket, IPPROTO_IPV6, IPV6_V6ONLY, (const char*)&iv6only, sizeof(iv6only));

    int ioptVal = 1;
    setsockopt((SOCKET)Socket, SOL_SOCKET, SO_REUSEADDR, (const char*)&ioptVal, sizeof(ioptVal));

    ioptVal = 0;
    setsockopt((SOCKET)Socket, SOL_SOCKET, 0x1006, (const char*)&ioptVal, sizeof(ioptVal));
    setsockopt((SOCKET)Socket, SOL_SOCKET, 0x1005, (const char*)&ioptVal, sizeof(ioptVal));
}
}   // namespace f4m_141b67580

// @f4 0x141b67630
namespace f4m_141b67630 {
// FUN_141b67630: binds the socket handle stored at this+0x00 to UDP port 28000 on the
// wildcard address. The port is formatted as wide text with _itow_s, resolved to a
// passive IPv4 datagram endpoint with GetAddrInfoW, passed to bind, and the result list
// is released with FreeAddrInfoW. All failures are ignored by the caller.

struct sockaddr; // opaque here; only its pointer crosses the interface

struct SockUser {
    unsigned __int64 socket; // 0x00: the handle to bind
    void FUN_141b67630();
};

struct ADDRINFOW {               // stand-in for the Windows SDK type (Q5 debt)
    int ai_flags;                // 0x00: AI_PASSIVE
    int ai_family;               // 0x04: AF_INET
    int ai_socktype;             // 0x08: SOCK_DGRAM
    int ai_protocol;             // 0x0C: IPPROTO_UDP
    unsigned __int64 ai_addrlen; // 0x10: length of the resolved address
    wchar_t* ai_canonname;       // 0x18
    sockaddr* ai_addr;           // 0x20
    ADDRINFOW* ai_next;          // 0x28
};

extern "C" {
    __declspec(dllimport) int __cdecl GetAddrInfoW(const wchar_t* node, const wchar_t* service, const ADDRINFOW* hints, ADDRINFOW** result);
    __declspec(dllimport) void __cdecl FreeAddrInfoW(ADDRINFOW* info);
    __declspec(dllimport) int __cdecl bind(unsigned __int64 s, const sockaddr* name, int namelen);
    __declspec(dllimport) int __cdecl _itow_s(int value, wchar_t* str, unsigned __int64 sizeInCharacters, int radix);
}

void SockUser::FUN_141b67630()
{
    wchar_t portStr[10];
    ADDRINFOW hints;
    ADDRINFOW* result;
    memset(&hints, 0, sizeof(hints));
    hints.ai_family = 2;      // AF_INET
    hints.ai_socktype = 2;    // SOCK_DGRAM
    hints.ai_protocol = 0x11; // IPPROTO_UDP
    hints.ai_flags = 1;       // AI_PASSIVE
    _itow_s(28000, portStr, 10, 10);
    GetAddrInfoW(nullptr, portStr, &hints, &result);
    bind(socket, result->ai_addr, static_cast<int>(result->ai_addrlen));
    FreeAddrInfoW(result);
}
}   // namespace f4m_141b67630

// @f4 0x141b676e0
namespace f4m_141b676e0 {
extern "C" __declspec(dllimport) int __stdcall WSAGetLastError();

extern int DAT_145c05e64;
extern int DAT_143846ff4;
extern int DAT_143846ffc;
extern int DAT_143846ff8;
extern int DAT_143847000;
extern int DAT_143847008;

int* FUN_141b676e0(int* result, int socketResult) {
    *result = DAT_145c05e64;
    if (socketResult == -1) {
        switch (WSAGetLastError()) {
        case 10035:
            *result = DAT_143846ff4;
            break;
        case 10054:
            *result = DAT_143846ffc;
            break;
        case 10057:
            *result = DAT_143846ff8;
            break;
        case 10060:
            *result = DAT_143847000;
            break;
        default:
            *result = DAT_143847008;
            break;
        }
    }
    return result;
}
}   // namespace f4m_141b676e0

// @f4 0x141b677a0
namespace f4m_141b677a0 {
struct Object;

struct Member10_Object
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x8];
	Member10_Object k10;
	unsigned short u18;
	char pad1a[0x2];
	unsigned int u1c;
	unsigned int u20;
	unsigned int u24;
};

extern void* DAT_142e10608[];
void FUN_141b67230();
void FUN_141b41ca0(void*);
void FUN_141b679a0(Object*);

Object* FUN_141b677a0(Object* apThis, unsigned short auiArg1, unsigned int auiArg2, unsigned int auiArg3, unsigned int auiArg4)
{
	FUN_141b67230();
	apThis->pVtable = DAT_142e10608;
	FUN_141b41ca0(&apThis->k10);
	apThis->u18 = (unsigned short)((unsigned short)auiArg1);
	apThis->u1c = (unsigned int)auiArg2;
	apThis->u20 = (unsigned int)auiArg3;
	apThis->u24 = (unsigned int)auiArg4;
	FUN_141b679a0(apThis);
	return apThis;
}
}   // namespace f4m_141b677a0

// @f4 0x141b67820
namespace f4m_141b67820 {
uint64_t FUN_141b67230();
uint64_t FUN_141b41d70(uint64_t, uint64_t);
uint64_t FUN_141b679a0(uint64_t);

extern unsigned char DAT_142e10608[];

uint64_t FUN_141b67820(uint64_t arg1, uint64_t arg2, uint16_t arg3, uint32_t arg4, uint32_t arg5, uint32_t arg6)
{
    FUN_141b67230();
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142e10608);
    FUN_141b41d70(arg1 + 0x10, arg2);
    *reinterpret_cast<uint32_t*>(arg1 + 0x20) = arg5;
    *reinterpret_cast<uint16_t*>(arg1 + 0x18) = static_cast<uint16_t>(static_cast<uint32_t>(arg3));
    *reinterpret_cast<uint32_t*>(arg1 + 0x24) = arg6;
    *reinterpret_cast<uint32_t*>(arg1 + 0x1c) = arg4;
    FUN_141b679a0(arg1);
    return arg1;
}
}   // namespace f4m_141b67820

// @f4 0x141b678a0
namespace f4m_141b678a0 {
void FUN_141b67100(void*);
void FUN_141b679a0(void*);
void FUN_141b67140(void*);

void FUN_141b678a0(void* object)
{
    FUN_141b67100(object);
    FUN_141b67140(object);
    FUN_141b679a0(object);
}
}   // namespace f4m_141b678a0

// @f4 0x141b678d0
namespace f4m_141b678d0 {
extern "C" __declspec(dllimport) int __stdcall select(int nfds, void* readfds, void* writefds, void* exceptfds, const void* timeout);
extern "C" __declspec(dllimport) unsigned __int64 __stdcall accept(unsigned __int64 s, void* addr, int* addrlen);

class BSSocketError
{
public:
    BSSocketError() : PlatformCode(0) {}
    BSSocketError(const BSSocketError& o) : PlatformCode(o.PlatformCode) {}
    BSSocketError& operator=(const BSSocketError& o) { PlatformCode = o.PlatformCode; return *this; }
    static BSSocketError FromPlatformCode(int code);
    int PlatformCode;
};

extern BSSocketError DAT_145c05e64;

class BSSocket
{
public:
    char pad[8];
    unsigned __int64 Socket;
};

struct SocketFdSet
{
    unsigned int fd_count;
    unsigned __int64 fd_array[64];
};

struct SocketTimeVal
{
    long tv_sec;
    long tv_usec;
};

class BSListenSocket : public BSSocket
{
public:
    BSSocketError Accept(unsigned __int64& arSocket) const;

    char pad2[0x1c - 0x10];
    int AcceptTimeoutMs;
};

// src: PC_PDB_2019 0x141b678d0
BSSocketError BSListenSocket::Accept(unsigned __int64& arSocket) const
{
    BSSocketError err = DAT_145c05e64;
    SocketFdSet fds;
    SocketTimeVal tv;
    tv.tv_sec = 0;
    tv.tv_usec = AcceptTimeoutMs * 1000;
    fds.fd_count = 1;
    fds.fd_array[0] = Socket;
    if (select(1, &fds, 0, 0, &tv) > 0)
    {
        unsigned __int64 s = accept(Socket, 0, 0);
        if (s != (unsigned __int64)-1)
        {
            arSocket = s;
            err = DAT_145c05e64;
            return err;
        }
    }
    arSocket = (unsigned __int64)-1;
    err = BSSocketError::FromPlatformCode(-1);
    return err;
}
}   // namespace f4m_141b678d0

// @f4 0x141b679a0
namespace f4m_141b679a0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    void* __restrict m8;
    uint8_t pad10[0x10];
    int m20;
    int m24;
};

extern "C" __declspec(dllimport) void* __stdcall socket(int, int, int);
extern "C" __declspec(dllimport) void* __stdcall setsockopt(void*, int, int, void*, int);
extern "C" __declspec(dllimport) void* __stdcall listen(void*, int) throw();
void FUN_141b67b30(Object*) throw();
void FUN_141b679a0(Object* apArg1)
{
    void* result = socket(1 + 1, 1, 5 + 1);
    {
      int value = 1;
      apArg1->m8 = result;
      setsockopt(result, 0xffff, 4, &value, 4);
      {
        value = (&apArg1->m24)[0];
        setsockopt((apArg1->m8), 0xffff, 0x1006, &value, 4);
      }
      value = apArg1->m20;
      setsockopt(apArg1->m8, 0xffff, 0x1005, &value, 4);
    }
    FUN_141b67b30(apArg1);
    listen((&apArg1->m8)[0], 1);
}
}   // namespace f4m_141b679a0

// @f4 0x141b67a60
namespace f4m_141b67a60 {
extern "C" __declspec(dllimport) uint64_t __stdcall socket(int af, int type, int protocol);

// Reasoned: creates the TCP socket (0x08).
struct FUN_141b67a60_Connection
{
    void FUN_141b67a60();

    uint64_t unk00;
    uint64_t sock; // 0x08
};

void FUN_141b67a60_Connection::FUN_141b67a60()
{
    sock = socket(2, 1, 6);
}
}   // namespace f4m_141b67a60

// @f4 0x141b67a90
namespace f4m_141b67a90 {
extern "C" __declspec(dllimport) int __stdcall setsockopt(uintptr_t s, int level, int optname, const char* optval, int optlen);

struct Cls_141b67a90 {
    uint8_t unk00[8];
    uintptr_t sock;
    uint8_t unk10[0x10];
    int unk20;
    int unk24;
};

extern "C" void FUN_141b67a90(Cls_141b67a90* self)
{
    int optval = 1;
    int optlen = 4;
    setsockopt(self->sock, 0xffff, 4, reinterpret_cast<const char*>(&optval), optlen);
    optval = self->unk24;
    optlen = 4;
    setsockopt(self->sock, 0xffff, 0x1006, reinterpret_cast<const char*>(&optval), optlen);
    optval = self->unk20;
    optlen = 4;
    setsockopt(self->sock, 0xffff, 0x1005, reinterpret_cast<const char*>(&optval), optlen);
}
}   // namespace f4m_141b67a90

// @f4 0x141b67b30
namespace f4m_141b67b30 {
// src: reasoned name unknown; kept as the placeholder.
// Binds a listening socket to its port on any local address (TCP over IPv4).

struct AddrInfoW141b67b30
{
    int ai_flags;
    int ai_family;
    int ai_socktype;
    int ai_protocol;
    size_t ai_addrlen;
    wchar_t* ai_canonname;
    void* ai_addr;
    AddrInfoW141b67b30* ai_next;
};

extern "C" __declspec(dllimport) int __stdcall GetAddrInfoW(const wchar_t* nodeName, const wchar_t* serviceName,
                                                            const AddrInfoW141b67b30* hints,
                                                            AddrInfoW141b67b30** result);
extern "C" __declspec(dllimport) void __stdcall FreeAddrInfoW(AddrInfoW141b67b30* addrInfo);
extern "C" __declspec(dllimport) int __stdcall bind(uint64_t s, const void* name, int nameLength);

struct ListenSocket141b67b30
{
    void* vtbl;
    uint64_t socket;
    void* name;
    uint16_t port;

    void FUN_141b67b30();
};

void ListenSocket141b67b30::FUN_141b67b30()
{
    wchar_t service[10];
    AddrInfoW141b67b30 hints;
    memset(&hints, 0, sizeof(hints));
    hints.ai_family = 2;     // AF_INET
    hints.ai_socktype = 1;   // SOCK_STREAM
    hints.ai_protocol = 6;   // IPPROTO_TCP
    hints.ai_flags = 1;      // AI_PASSIVE
    _itow_s(port, service, 10, 10);
    AddrInfoW141b67b30* result;
    GetAddrInfoW(0, service, &hints, &result);
    bind(socket, result->ai_addr, (int)result->ai_addrlen);
    FreeAddrInfoW(result);
}
}   // namespace f4m_141b67b30

// @f4 0x141b67c00
namespace f4m_141b67c00 {
uint32_t FUN_141b67c00(uint32_t value)
{
    switch (value)
    {
    case 0:
        return 0;
    case 2:
        return 2;
    case 3:
        return 4;
    case 0x13:
        return 5;
    case 0xb7:
        return 3;
    default:
        return 6;
    }
}
}   // namespace f4m_141b67c00

// @f4 0x141b67c50
namespace f4m_141b67c50 {
void FUN_141b67c50(char* text)
{
    int current = *text;
    if (current != 0) {
        int last;
        do {
            ++text;
            last = current;
            current = *text;
        } while (current != 0);
        if (last == '\\')
            return;
    }
    text[0] = '\\';
    text[1] = 0;
}
}   // namespace f4m_141b67c50

// @f4 0x141b67c80
namespace f4m_141b67c80 {
// src: reasoned; true when bit 1 of the flags is clear. Name unknown.
bool FUN_141b67c80(void* unused, unsigned int flags)
{
    return !((flags >> 1) & 1);
}
}   // namespace f4m_141b67c80

// @f4 0x141b67ca0
namespace f4m_141b67ca0 {
// src: reasoned; true when bit 2 of the flags is clear. Name unknown.
bool FUN_141b67ca0(void* unused, unsigned int flags)
{
    return !((flags >> 2) & 1);
}
}   // namespace f4m_141b67ca0

// @f4 0x141b67ea0
namespace f4m_141b67ea0 {
extern "C" {
__declspec(dllimport) void* FindFirstFileA(const char* fileName, void* findData);
__declspec(dllimport) int FindClose(void* findHandle);
}

// Tests whether a path matches an existing file by opening a find handle.
bool FUN_141b67ea0(const char* fileName)
{
    char findData[320];
    void* findHandle = FindFirstFileA(fileName, findData);
    if (findHandle != (void*)(uintptr_t)-1) {
        FindClose(findHandle);
        return true;
    }
    return false;
}
}   // namespace f4m_141b67ea0

// @f4 0x141b67ee0
namespace f4m_141b67ee0 {
struct FileTime_141b67ee0
{
    uint32_t low;
    uint32_t high;
};

struct FindData_141b67ee0
{
    uint32_t attributes;            // 0x00
    FileTime_141b67ee0 creation;    // 0x04
    FileTime_141b67ee0 access;      // 0x0C
    FileTime_141b67ee0 write;       // 0x14
    char rest[0x140 - 0x1C];
};

extern "C" __declspec(dllimport) void* __stdcall FindFirstFileA(const char* fileName, FindData_141b67ee0* findData);
extern "C" __declspec(dllimport) int __stdcall FindClose(void* find);

bool FUN_141b67ee0(const char* path, FileTime_141b67ee0* lastWriteTime)
{
    FindData_141b67ee0 data;
    void* find = FindFirstFileA(path, &data);
    if (find != (void*)-1)
    {
        *lastWriteTime = data.write;
        FindClose(find);
        return true;
    }
    return false;
}
}   // namespace f4m_141b67ee0

// @f4 0x141b67f40
namespace f4m_141b67f40 {
/* adler32.c -- compute the Adler-32 checksum of a data stream
 * Copyright (C) 1995-2011, 2016 Mark Adler
 * For conditions of distribution and use, see copyright notice in zlib.h.
 * Adapted from local zlib1.3.1 algorithm with32-bit length; macros expanded.
 */
const unsigned long BASE=65521UL;
const unsigned int NMAX=5552;
unsigned long FUN_141b67f40(unsigned long adler, const unsigned char* buf, unsigned int len) {
    unsigned long sum2;
    unsigned n;

    /* split Adler-32 into component sums */
    sum2 = (adler >> 16) & 0xffff;
    adler &= 0xffff;

    /* in case user likes doing a byte at a time, keep it fast */
    if (len == 1) {
        adler += buf[0];
        if (adler >= BASE)
            adler -= BASE;
        sum2 += adler;
        if (sum2 >= BASE)
            sum2 -= BASE;
        return adler | (sum2 << 16);
    }

    /* initial Adler-32 value (deferred check for len == 1 speed) */
    if (buf == 0)
        return 1L;

    /* in case short lengths are provided, keep it somewhat fast */
    if (len < 16) {
        while (len--) {
            adler += *buf++;
            sum2 += adler;
        }
        if (adler >= BASE)
            adler -= BASE;
        sum2%=BASE;            /* only added so many BASE's */
        return adler | (sum2 << 16);
    }

    /* do length NMAX blocks -- requires just one modulo operation */
    while (len >= NMAX) {
        len -= NMAX;
        n = NMAX / 16;          /* NMAX is divisible by 16 */
        do {
                        adler+=buf[0];sum2+=adler;
            adler+=buf[1];sum2+=adler;
            adler+=buf[2];sum2+=adler;
            adler+=buf[3];sum2+=adler;
            adler+=buf[4];sum2+=adler;
            adler+=buf[5];sum2+=adler;
            adler+=buf[6];sum2+=adler;
            adler+=buf[7];sum2+=adler;
            adler+=buf[8];sum2+=adler;
            adler+=buf[9];sum2+=adler;
            adler+=buf[10];sum2+=adler;
            adler+=buf[11];sum2+=adler;
            adler+=buf[12];sum2+=adler;
            adler+=buf[13];sum2+=adler;
            adler+=buf[14];sum2+=adler;
            adler+=buf[15];sum2+=adler;          /* 16 sums unrolled */
            buf += 16;
        } while (--n);
        adler%=BASE;
        sum2%=BASE;
    }

    /* do remaining bytes (less than NMAX, still just one modulo) */
    if (len) {                  /* avoid modulos if none remaining */
        while (len >= 16) {
            len -= 16;
                        adler+=buf[0];sum2+=adler;
            adler+=buf[1];sum2+=adler;
            adler+=buf[2];sum2+=adler;
            adler+=buf[3];sum2+=adler;
            adler+=buf[4];sum2+=adler;
            adler+=buf[5];sum2+=adler;
            adler+=buf[6];sum2+=adler;
            adler+=buf[7];sum2+=adler;
            adler+=buf[8];sum2+=adler;
            adler+=buf[9];sum2+=adler;
            adler+=buf[10];sum2+=adler;
            adler+=buf[11];sum2+=adler;
            adler+=buf[12];sum2+=adler;
            adler+=buf[13];sum2+=adler;
            adler+=buf[14];sum2+=adler;
            adler+=buf[15];sum2+=adler;
            buf += 16;
        }
        while (len--) {
            adler += *buf++;
            sum2 += adler;
        }
        adler%=BASE;
        sum2%=BASE;
    }

    /* return recombined sums */
    return adler | (sum2 << 16);
}
}   // namespace f4m_141b67f40
