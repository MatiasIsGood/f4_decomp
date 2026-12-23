// src/f4staging/f4blk_141a10000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include <windows.h>
#include <stdio.h>
#include <stdarg.h>

// @f4 0x141a14070
namespace f4m_141a14070 {
namespace hkbInternal
{
    // A Havok Script value: its type tag and its payload.
    struct HksObject
    {
        unsigned int t;
        void* v;
    };

    struct lua_Debug;

    // The script function being called: its environment table and its first upvalue.
    struct HksClosure
    {
        void* m_next;
        size_t m_size;
        void* m_function;
        void* m_name;
        size_t m_numUpvalues;
        void* m_debugInfo;
        HksObject m_env;
        HksObject m_upvalue;
    };

    struct CallStack
    {
        void* m_records;
        void* m_lastrecord;
        void* m_current;
        const void* m_current_lua_pc;
        const void* m_hook_return_addr;
        int m_hook_level;
    };

    struct ApiStack
    {
        HksObject* top;
        HksObject* base;
        HksObject* alloc_top;
        HksObject* bottom;
    };

    struct lua_State
    {
        void* m_next;
        size_t m_size;
        void* m_global;
        CallStack m_callStack;
        ApiStack m_apistack;
    };

    const char* hks_obj_tolstring(lua_State* s, HksObject* obj, size_t* len);
    HksObject hks_obj_gettable(lua_State* s, HksObject table, const HksObject* key);
    const char* lua_getlocal(lua_State* s, lua_Debug* ar, int n);
    const char* lua_getupvalue(lua_State* s, int funcindex, int n);

    namespace hks
    {
        // Type tags of the script values this function reads.
        const unsigned int TLIGHTUSERDATA = 2;
        const unsigned int TUSERDATA = 7;
        // The pseudo-index of the function whose upvalues are searched.
        const int FUNCTION_UPVALUE_INDEX = -10005;
        // Size of a full userdata's header in front of its data.
        const int USERDATA_HEADER_SIZE = 0x20;

        // __index for the debugger's evaluation environment: looks the key up among the locals, then the upvalues,
        // then the globals of the function being debugged.
        // src: PC_PDB_2019 0x141a14070
        int debuggerIndexMeta(lua_State* L)
        {
            HksObject* keyObject = L->m_apistack.base + 1;
            const char* key = keyObject >= L->m_apistack.top ? NULL : hks_obj_tolstring(L, keyObject, NULL);

            lua_Debug* ar = NULL;
            const HksClosure* closure = static_cast<const HksClosure*>((L->m_apistack.base - 1)->v);
            const unsigned int type = closure->m_upvalue.t & 0xf;
            if (type == TUSERDATA)
            {
                ar = reinterpret_cast<lua_Debug*>(static_cast<char*>(closure->m_upvalue.v) + USERDATA_HEADER_SIZE);
            }
            else if (type == TLIGHTUSERDATA)
            {
                ar = static_cast<lua_Debug*>(closure->m_upvalue.v);
            }

            const char* name;
            for (int i = 1; (name = lua_getlocal(L, ar, i)) != NULL; i++)
            {
                if (name[0] != '(' && strcmp(name, key) == 0)
                {
                    return 1;
                }
                L->m_apistack.top--;
            }

            for (int i = 1; (name = lua_getupvalue(L, FUNCTION_UPVALUE_INDEX, i)) != NULL; i++)
            {
                if (strlen(name) != 0 && strcmp(name, key) == 0)
                {
                    return 1;
                }
                L->m_apistack.top--;
            }

            const HksClosure* function = static_cast<const HksClosure*>((L->m_apistack.base - 1)->v);
            L->m_apistack.top[-1] = hks_obj_gettable(L, function->m_env, L->m_apistack.top - 1);
            return 1;
        }
    }
}
}   // namespace f4m_141a14070

// @f4 0x141a14200
namespace f4m_141a14200 {
void* FUN_141a12ac0(void*, int, int, int);
int FUN_141a148c0(void*, void*, int, int);

int FUN_141a14200(void* apArg1, int apArg2, unsigned char apArg3)
{
    void* result = FUN_141a12ac0(apArg1, 0, 0, 0x40);
    if (result == 0)
    {
        return 0;
    }
    return FUN_141a148c0(result, apArg1, apArg2, apArg3);
}
}   // namespace f4m_141a14200

// @f4 0x141a14270
namespace f4m_141a14270 {
struct Debugger {
    unsigned long long opaque;
};

class NetTransport {
public:
    virtual void v00(int zero);

    Debugger* m_parent;   // +0x08
};

extern void FUN_141a12ac0(Debugger* parent, NetTransport* transport,
                          int size, int zero);

// src: PC_PDB_2019 0x141a14270
void FUN_141a14270(NetTransport* transport)
{
    transport->v00(0);
    return FUN_141a12ac0(transport->m_parent, transport, 0x40, 0);
}
}   // namespace f4m_141a14270

// @f4 0x141a142a0
namespace f4m_141a142a0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    int m10; // +0x10
    uint8_t pad14[0x4];
    void* m18; // +0x18
    void* m20; // +0x20
};

extern unsigned char DAT_142df64d8[];

Object* FUN_141a142a0(Object* apArg1, void* apArg2)
{
    apArg1->m8 = apArg2;
    apArg1->m0 = DAT_142df64d8;
    apArg1->m10 = 0;
    apArg1->m18 = 0;
    apArg1->m20 = 0;
    return apArg1;
}
}   // namespace f4m_141a142a0

// @f4 0x141a142d0
namespace f4m_141a142d0 {
extern void* DAT_142df64d8;

void FUN_141a12ac0(void* a, void* b, void* c, int d);

struct Object_141a142d0
{
    void* vtable;        
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
};

void FUN_141a142d0(Object_141a142d0* self)
{
    void* p18 = self->unk18;
    self->vtable = &DAT_142df64d8;
    if (p18 != 0)
    {
        void* p20 = self->unk20;
        void* p08 = self->unk08;
        FUN_141a12ac0(p08, p18, p20, 0);
    }
}
}   // namespace f4m_141a142d0

// @f4 0x141a14300
namespace f4m_141a14300 {
extern uint64_t FUN_141a12ac0(uint64_t, uint64_t, uint64_t, uint64_t);

void FUN_141a14300(int64_t argument1,uint64_t argument2,char argument3)
{
  uint64_t value1;

  if (*(uint64_t *)(argument1 + 0x20) < argument2) {
    value1 = FUN_141a12ac0((uint64_t)(*(uint64_t *)(argument1 + 8)), (uint64_t)(0), (uint64_t)(0), (uint64_t)(argument2));
    if (*(int64_t *)(argument1 + 0x18) != 0) {
      if (argument3 != '\0') {
        memcpy((void *)(value1), (const void *)(*(int64_t *)(argument1 + 0x18)), (size_t)(*(uint64_t *)(argument1 + 0x20)));
      }
      FUN_141a12ac0((uint64_t)(*(uint64_t *)(argument1 + 8)), (uint64_t)(*(uint64_t *)(argument1 + 0x18)), (uint64_t)(*(uint64_t *)(argument1 + 0x20)), (uint64_t)(0));
    }
    *(uint64_t *)(argument1 + 0x18) = value1;
    *(uint64_t *)(argument1 + 0x20) = argument2;
  }
  return;
}
}   // namespace f4m_141a14300

// @f4 0x141a144d0
namespace f4m_141a144d0 {
extern "C" unsigned long (__stdcall* DAT_142c182f8)(unsigned long hostlong);   // __imp_htonl
extern "C" int (__stdcall* DAT_142c182c8)(uintptr_t s, const char* buf, int len, int flags);   // __imp_send

namespace hkbInternal { namespace hks {
inline uint64_t htonll(uint64_t v) {
    union { uint64_t u64; uint32_t u32[2]; } x;
    x.u64 = v;
    uint32_t lo = x.u32[0];
    x.u32[0] = DAT_142c182f8(static_cast<uint32_t>(x.u64 >> 32));
    x.u32[1] = DAT_142c182f8(lo);
    return x.u64;
}
class netTransport {
public:
    virtual ~netTransport();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual int Error();
    virtual int Send(size_t len, const char* data);
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};
class netTransportTCPIP : public netTransport {
public:
    struct Header {
        char magic[8];
        uint64_t size;
    };
    virtual int Send(size_t len, const char* data);
    uintptr_t m_sock;   // 30
    int m_port;         // 38
    int m_errorCode;    // 3c
};
}}

using namespace hkbInternal::hks;

// src: PC_PDB_2019 0x141a144d0
int netTransportTCPIP::Send(size_t len, const char* data) {
    Header header;
    header.size = htonll(static_cast<uint32_t>(len));
    memset(header.magic, 'l', sizeof(header.magic));
    if (DAT_142c182c8(m_sock, reinterpret_cast<const char*>(&header), sizeof(header), 0) != sizeof(header))
        return Error();
    unsigned int sent = 0;
    int r = 0;
    do {
        if (sent >= len)
            break;
        r = DAT_142c182c8(m_sock, data + sent, static_cast<int>(len - sent), 0);
        sent += r;
    } while (r >= 0);
    if (r < 0 || sent != len)
        return Error();
    return 0;
}
}   // namespace f4m_141a144d0

// @f4 0x141a145b0
namespace f4m_141a145b0 {
// src: PC_PDB_2019 0x141a145b0

struct timeval {
    int tv_sec;
    int tv_usec;
};

struct fd_set {
    unsigned int fd_count;
    unsigned __int64 fd_array[64];
};

extern "C" {
__declspec(dllimport) int __stdcall select(int nfds, fd_set* readfds, fd_set* writefds, fd_set* exceptfds, const struct timeval* timeout);
int __WSAFDIsSet(unsigned __int64 fd, fd_set* set);
}

namespace hkbInternal {
namespace hks {

class Debugger;

class netTransport {
public:
    enum Status : int {
        NOT_SETUP = 0,
        SETUP_FAILED = 1,
        NO_CLIENT = 2,
        NEW_CLIENT = 3,
        HAVE_CLIENT = 4
    };

    virtual void dtr_netTransport();
    virtual int Receive(unsigned __int64*, char**);
    virtual int Send(unsigned __int64, const char*);
    virtual int Poll(int);
    virtual int CheckForNewClient();
    virtual void Shutdown();
    virtual int Disconnect();
    virtual int StartNetworking();

    Debugger* m_parent;
    Status m_status;
    char* m_recvBuffer;
    unsigned __int64 m_recvBufferSize;
    bool m_haveDataOnSock;
};

class netTransportTCPIP : public netTransport {
public:
    virtual int Poll(int msTimeout); // src: PC_PDB_2019 0x141a145b0

    unsigned __int64 m_sock;
    int m_port;
    int m_errorCode;

private:
    static int isInvalidSocket(unsigned __int64 sock);
};

int netTransportTCPIP::Poll(int msTimeout) {
    unsigned __int64 sock = m_sock;
    m_haveDataOnSock = false;

    timeval tv;
    tv.tv_sec = (int)((double)msTimeout * 0.001);
    tv.tv_usec = 1000 * (msTimeout - 1000 * tv.tv_sec);

    fd_set reader;
    reader.fd_count = 0;

    fd_set exception;
    exception.fd_count = 0;

    if (isInvalidSocket(sock) != 0) {
        return 0;
    }

    reader.fd_array[0] = sock;
    reader.fd_count = 1;
    exception.fd_array[0] = sock;
    exception.fd_count = 1;

    if (select(0, &reader, nullptr, &exception, &tv) <= 0) {
        return 0;
    }

    if (__WSAFDIsSet(m_sock, &reader) != 0) {
        if (m_status == HAVE_CLIENT) {
            m_haveDataOnSock = true;
        } else {
            m_status = NEW_CLIENT;
        }
        return 1;
    }

    if (__WSAFDIsSet(m_sock, &exception) != 0) {
        if (m_status == NO_CLIENT) {
            Shutdown();
            return -1;
        }
        return Disconnect();
    }

    return 0;
}

} // namespace hks
} // namespace hkbInternal
}   // namespace f4m_141a145b0

// @f4 0x141a14720
namespace f4m_141a14720 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void* vf5();
    uint8_t pad8[0x8];
    int m10; // +0x10
    uint8_t pad14[0x1c];
    void* m30; // +0x30
};

void* FUN_141a14930(Object*);
int FUN_141a14980(Object*);
int FUN_141a14a20(void*);
void* FUN_141a14aa0(Object*);
void* FUN_141a14b20(void*, int);
void* FUN_141a14b60(void*);
extern "C" __declspec(dllimport) void* __stdcall accept(void*, int, int);

int FUN_141a14720(Object* apArg1)
{
    if (((unsigned int)(apArg1->m10 - 2)) > 1)
    {
        return 0;
    }
    void* result = accept(apArg1->m30, 0, 0);
    int result2 = FUN_141a14a20(result);
    if (result2 != 0)
    {
        int result3 = FUN_141a14980(apArg1);
        if (result3 != 0x2733)
        {
            int result4 = FUN_141a14a20(apArg1->m30);
            if (result4 != 0)
            {
                apArg1->vf5();
                return -1;
            }
            apArg1->m10 = 2;
        }
        return 0;
    }
    FUN_141a14930(apArg1);
    apArg1->m30 = result;
    FUN_141a14aa0(apArg1);
    FUN_141a14b20(apArg1->m30, 0x78000);
    FUN_141a14b60(apArg1->m30);
    apArg1->m10 = 4;
    return 1;
}
}   // namespace f4m_141a14720

// @f4 0x141a147f0
namespace f4m_141a147f0 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

extern "C" __declspec(dllimport) int __stdcall shutdown(unsigned __int64 s, int how);

namespace hkbInternal {
namespace hks {
class netTransportTCPIP
{
public:
    void Shutdown();
    void resetSocket();
    void* vtable;
    void* m_parent;
    int m_status;
    char* m_recvBuffer;
    unsigned __int64 m_recvBufferSize;
    bool m_haveDataOnSock;
    unsigned __int64 m_sock;
    int m_port;
    int m_errorCode;
};
}
}

void FUN_141a14930(hkbInternal::hks::netTransportTCPIP*);

namespace hkbInternal {
namespace hks {
// src: PC_PDB_2019 0x141a147f0
void netTransportTCPIP::Shutdown()
{
    if (m_status > 1)
    {
        if (m_status == 4)
        {
            shutdown(m_sock, 2);
        }
        FUN_141a14930(this);
        m_status = 0;
        return;
    }
    m_status = 0;
}
}
}
}   // namespace f4m_141a147f0

// @f4 0x141a14840
namespace f4m_141a14840 {
// src: PC_PDB_2019 0x141a14840
// hkbInternal::hks::netTransportTCPIP::Disconnect

namespace hkbInternal { namespace hks {

class netTransportTCPIP
{
public:
    virtual void reservedSlot();
    virtual int Disconnect();

private:
    unsigned char m_state[0x08];    // 0x08
    int m_stateCode;                // 0x10
};

extern "C" void FUN_141a14930(netTransportTCPIP* self);
extern "C" void FUN_141a14990(netTransportTCPIP* self);

int netTransportTCPIP::Disconnect()
{
    FUN_141a14930(this);
    FUN_141a14990(this);
    m_stateCode = 2;
    return -1;
}

} } // namespace hkbInternal::hks
}   // namespace f4m_141a14840

// @f4 0x141a14870
namespace f4m_141a14870 {
namespace hkbInternal { namespace hks {

class netTransport
{
public:
    virtual void vfn00();
    uint64_t unk08;
    int m_state;
    int unk14;
    uint64_t unk18[3];
};

class netTransportTCPIP : public netTransport
{
public:
    int FUN_141a14870();
private:
    int isNetworkingConfigured();
    int initializeNetworking();
    void SetupListeningSocket();
    uint64_t m_sock;
    int m_port;
    int m_errorCode;
};

// src: PC_PDB_2019 0x141a14870
int netTransportTCPIP::FUN_141a14870()
{
    if (!isNetworkingConfigured())
        initializeNetworking();
    if (m_state == 0)
    {
        SetupListeningSocket();
        if (m_errorCode == 0)
            m_state = 2;
    }
    return 0;
}

}}
}   // namespace f4m_141a14870

// @f4 0x141a148c0
namespace f4m_141a148c0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    int m10; // +0x10
    uint8_t pad14[0x1c];
    __int64 m30; // +0x30
    int m38; // +0x38
    int m3c; // +0x3c
};

extern unsigned char DAT_142df6528[];
void FUN_141a142a0(void*, void*, int, unsigned char);
void FUN_141a14870(void*);

void* FUN_141a148c0(Object* apArg1, void* apArg2, int apArg3, unsigned char apArg4)
{
    FUN_141a142a0(apArg1, apArg2, apArg3, apArg4);
    apArg1->m38 = apArg3;
    apArg1->m0 = DAT_142df6528;
    apArg1->m30 = -1;
    apArg1->m3c = 0;
    apArg1->m10 = 0;
    if (apArg4 == 0)
    {
        FUN_141a14870(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_141a148c0

// @f4 0x141a14930
namespace f4m_141a14930 {
extern void* DAT_142c18378;
extern void* DAT_142c18308;

uint32_t FUN_141a14a20(uintptr_t socket);

struct Connection_141a14930
{
    char unk00[0x30];
    uintptr_t socket;
};

void FUN_141a14930(Connection_141a14930* connection)
{
    if (FUN_141a14a20(connection->socket) == 0)
    {
        ((void (__stdcall *)(uintptr_t, int))DAT_142c18378)(connection->socket, 2);
        ((void (__stdcall *)(uintptr_t))DAT_142c18308)(connection->socket);
        connection->socket = (uintptr_t)-1;
    }
}
}   // namespace f4m_141a14930

// @f4 0x141a14980
namespace f4m_141a14980 {
extern void (*DAT_142c183b0)(void);

void FUN_141a14980(void)
{
    DAT_142c183b0();
    return;
}
}   // namespace f4m_141a14980

// @f4 0x141a14990
namespace f4m_141a14990 {
extern "C" __declspec(dllimport) uint64_t __stdcall socket(int af, int type, int protocol);
extern "C" __declspec(dllimport) int __stdcall listen(uint64_t s, int backlog);

struct NetListener_141a14990 {
    uint8_t unk00[0x10];        
    uint32_t state;             
    uint8_t unk14[0x1c];        
    uint64_t socketHandle;      
    uint32_t listenParam;       
    uint32_t errorCode;         
};

int FUN_141a14a20(uint64_t handle);
int FUN_141a14a70(NetListener_141a14990* listener);
int FUN_141a14ad0(uint64_t handle, uint32_t value);
void FUN_141a14930(NetListener_141a14990* listener);

void FUN_141a14990(NetListener_141a14990* listener)
{
    listener->socketHandle = socket(2, 1, 6);

    if (FUN_141a14a20(listener->socketHandle) != 0)
    {
        listener->errorCode = 0xfffffff1;
        listener->state = 1;
        return;
    }

    if (FUN_141a14a70(listener) != 0)
        goto failed;

    if (FUN_141a14ad0(listener->socketHandle, listener->listenParam) != 0)
        goto failed;

    if (listen(listener->socketHandle, 0x7fffffff) != 0)
        goto failed;

    return;

failed:
    FUN_141a14930(listener);
    listener->errorCode = 0xfffffff0;
    listener->state = 1;
}
}   // namespace f4m_141a14990

// @f4 0x141a14a20
namespace f4m_141a14a20 {
// src: PC_PDB_2019 0x141a14a20
// hkbInternal::hks::netTransportTCPIP::isInvalidSocket
// The invalid socket value is the all-ones socket handle.

namespace hkbInternal
{
namespace hks
{
    class netTransportTCPIP
    {
    private:
        static int isInvalidSocket(unsigned __int64 sock);
    };
}
}

int hkbInternal::hks::netTransportTCPIP::isInvalidSocket(unsigned __int64 sock)
{
    return sock == (unsigned __int64)-1;
}
}   // namespace f4m_141a14a20

// @f4 0x141a14a30
namespace f4m_141a14a30 {
namespace hkbInternal {
namespace hks {

// src: PC_PDB_2019 (hkbInternal::hks::netTransportTCPIP), 64 bytes
class netTransportTCPIP {
private:
    int isNetworkingConfigured();
};

}
}

// No network transport is configured.
// src: PC_PDB_2019 0x141a14a30
int hkbInternal::hks::netTransportTCPIP::isNetworkingConfigured()
{
    return 0;
}
}   // namespace f4m_141a14a30

// @f4 0x141a14a40
#pragma push_macro("MAKEWORD")
namespace f4m_141a14a40 {
struct WSAData
{
    unsigned short wVersion;
    unsigned short wHighVersion;
    unsigned short iMaxSockets;
    unsigned short iMaxUdpDg;
    char* lpVendorInfo;
    char szDescription[257];
    char szSystemStatus[129];
};

typedef unsigned char BYTE;
typedef unsigned short WORD;
typedef unsigned long DWORD;
typedef unsigned __int64 ULONG_PTR;
typedef ULONG_PTR DWORD_PTR;
typedef WSAData WSADATA;
typedef WSADATA* LPWSADATA;
#define MAKEWORD(a, b)      ((WORD)(((BYTE)(((DWORD_PTR)(a)) & 0xff)) | ((WORD)((BYTE)(((DWORD_PTR)(b)) & 0xff))) << 8))

extern "C" __declspec(dllimport) int __stdcall WSAStartup(WORD wVersionRequested, LPWSADATA lpWSAData);

namespace hkbInternal { namespace hks {

class netTransport
{
public:
    char pad00[0x30];
};

class netTransportTCPIP : public netTransport
{
public:
    int initializeNetworking();

    unsigned __int64 m_sock;    // 0x30
    int m_port;                 // 0x38
    int m_errorCode;            // 0x3c
};

// src: PC_PDB_2019 0x141a14a40
int netTransportTCPIP::initializeNetworking()
{
    WSADATA wsaData;
    if (WSAStartup(MAKEWORD(2, 2), &wsaData) != 0)
        return -1;
    return 0;
}
}}
}   // namespace f4m_141a14a40
#pragma pop_macro("MAKEWORD")

// @f4 0x141a14a70
namespace f4m_141a14a70 {
struct SocketHolder_141a14a70
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    SOCKET socket;              
};

extern "C" int (__stdcall* DAT_142c18300)(SOCKET s, long cmd, u_long* argp);

int FUN_141a14a70(SocketHolder_141a14a70* holder)
{
    u_long mode = 1;
    return DAT_142c18300(holder->socket, 0x8004667e, &mode);
}
}   // namespace f4m_141a14a70

// @f4 0x141a14aa0
namespace f4m_141a14aa0 {
extern int (*DAT_142c18300)(SOCKET socket, long command, u_long* argument);

struct SocketHolder_141a14aa0
{
    uint64_t unk00;      
    uint64_t unk08;      
    uint64_t unk10;      
    uint64_t unk18;      
    uint64_t unk20;      
    uint64_t unk28;      
    SOCKET socket;       
};

int FUN_141a14aa0(SocketHolder_141a14aa0* holder)
{
    u_long mode = 0;
    return DAT_142c18300(holder->socket, 0x8004667e, &mode);
}
}   // namespace f4m_141a14aa0

// @f4 0x141a14ad0
namespace f4m_141a14ad0 {
struct StackObj20
{
    unsigned short m0; // +0x0
    unsigned short m2; // +0x2
    int m4; // +0x4
};

extern "C" __declspec(dllimport) void __stdcall bind(void*, void*, int);
extern "C" __declspec(dllimport) unsigned short __stdcall htons(int, unsigned short);

void FUN_141a14ad0(void* apArg1, unsigned short apArg2, void* apArg3, void* apArg4)
{
    StackObj20 tmp;
    tmp.m2 = htons(apArg2, apArg2);
    tmp.m4 = 0;
    tmp.m0 = 2;
    bind(apArg1, &tmp, 2 + 0xe);
}
}   // namespace f4m_141a14ad0

// @f4 0x141a14b20
namespace f4m_141a14b20 {
// src: PC_PDB_2019 0x141a14b20

extern "C" __declspec(dllimport) int __stdcall setsockopt(
    unsigned __int64 s,
    int level,
    int optname,
    const char* optval,
    int optlen);

namespace hkbInternal {

int setBuffLenImpl(unsigned __int64 sock, int len) {
    return setsockopt(sock, 0xFFFF, 0x1001, reinterpret_cast<const char*>(&len), sizeof(len));
}

}
}   // namespace f4m_141a14b20

// @f4 0x141a14b60
namespace f4m_141a14b60 {
extern "C" int (__stdcall* DAT_142c18328)(SOCKET s, int level, int optname, const char* optval, int optlen);

int FUN_141a14b60(SOCKET s)
{
    int optionValue = 1;
    return DAT_142c18328(s, 0xffff, 0x80, (const char*)&optionValue, 4);
}
}   // namespace f4m_141a14b60

// @f4 0x141a14bb0
namespace f4m_141a14bb0 {
extern void FUN_141a033e0(uint64_t, uint64_t, uint64_t);
extern uint64_t FUN_141a0ad40(uint64_t, uint64_t, uint64_t);
extern void FUN_141a14c10(uint64_t, uint64_t);

void FUN_141a14bb0(int64_t argument1,uint32_t argument2)
{
  uint64_t value1;
  uint64_t value2;

  FUN_141a033e0((uint64_t)(argument1), (uint64_t)("bad argument #%d"), (uint64_t)(argument2));
  value2 = *(int64_t *)(argument1 + 0x48) - 0x10;
  if (value2 < *(uint64_t *)(argument1 + 0x50)) {
    value1 = 0;
  }
  else {
    value1 = FUN_141a0ad40((uint64_t)(argument1), (uint64_t)(value2), (uint64_t)(0));
  }
  FUN_141a14c10((uint64_t)(argument1), (uint64_t)(value1));
  *(int64_t *)(argument1 + 0x48) = *(int64_t *)(argument1 + 0x48) + -0x10;
  return;
}
}   // namespace f4m_141a14bb0

// @f4 0x141a14c10
namespace f4m_141a14c10 {
// src: PC_PDB_2019 0x141a14c10

namespace hkbInternal {

struct lua_State;

struct HksObject
{
    int m_type;
    union
    {
        void* m_pointer;
        double m_number;
        __int64 m_integer;
    } m_value;
};

namespace hks {

struct HksGlobal;

struct ChunkHeader
{
    void* m_unk00;
    void* m_unk08;
};

struct CallStack
{
    void growApiStack(lua_State* L, int count);

    void* m_unk00;
    void* m_unk08;
    void* m_unk10;
    void* m_unk18;
    void* m_unk20;
    void* m_unk28;
};

struct ApiStack
{
    HksObject* top;
    HksObject* base;
    HksObject* end;
    HksObject* m_buffer;
};

}

struct lua_State : hks::ChunkHeader
{
    hks::HksGlobal* m_global;
    hks::CallStack m_callStack;
    hks::ApiStack m_apistack;
};

void hks_traceback(lua_State* L, lua_State* L2, int level, int limit);
char const* hks_obj_tolstring(lua_State* L, HksObject* obj, unsigned __int64* len);

namespace LuaPlus {

void ReportStackTrace(lua_State* L, char const* extramsg)
{
    if (L->m_apistack.top + 1 > L->m_apistack.end)
        L->m_callStack.growApiStack(L, 1);

    hks_traceback(L, L, 0, 10);

    HksObject* obj = L->m_apistack.top - 1;
    char const* message;
    if (obj < L->m_apistack.base)
        message = 0;
    else
        message = hks_obj_tolstring(L, obj, 0);

    printf("%s\n%s\n", extramsg, message);
    --L->m_apistack.top;
}

}

}
}   // namespace f4m_141a14c10

// @f4 0x141a14ca0
namespace f4m_141a14ca0 {
struct LocalState_141a14ca0 {
    uint8_t data[0x90];
};

void FUN_141a02df0(LocalState_141a14ca0* state);
void FUN_141a14ce0(LocalState_141a14ca0* state, uint8_t flag);

void FUN_141a14ca0(uint8_t flag)
{
    LocalState_141a14ca0 state;
    FUN_141a02df0(&state);
    FUN_141a14ce0(&state, flag);
}
}   // namespace f4m_141a14ca0

// @f4 0x141a14ce0
namespace f4m_141a14ce0 {
struct Object;

struct Object
{
    uint8_t pad0[0x70];
    unsigned int m70; // +0x70
};

void* FUN_141a034c0(Object*, unsigned char);
void FUN_141a0f0d0(void*);

void* FUN_141a14ce0(Object* apArg1, unsigned char apArg2)
{
    apArg1->m70 = 0xffffffff;
    void* result = FUN_141a034c0(apArg1, apArg2);
    if (apArg2 != 0)
    {
        FUN_141a0f0d0(result);
    }
    return result;
}
}   // namespace f4m_141a14ce0

// @f4 0x141a14d20
namespace f4m_141a14d20 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

namespace hkbInternal {
struct HksObject
{
    void* t; // type tag (unsigned int) and padding
    void* v;
};

struct lua_State
{
    uint8_t pad0[0x48];
    HksObject* top; // m_apistack.top
};

namespace LuaPlus {
class LuaState;

class LuaObject
{
public:
    LuaState* m_state;
    HksObject m_object;
    LuaObject* m_next;
    LuaObject* m_prev;
};

class LuaState
{
public:
    static LuaObject CreateThread(LuaState* parentState);
};
}
}

hkbInternal::lua_State* FUN_141a033b0(hkbInternal::LuaPlus::LuaState*, hkbInternal::LuaPlus::LuaState*);
void FUN_141a15bb0(hkbInternal::LuaPlus::LuaObject*, hkbInternal::lua_State*, int);

namespace hkbInternal {
namespace LuaPlus {
// src: PC_PDB_2019 0x141a14d20
LuaObject LuaState::CreateThread(LuaState* parentState)
{
    lua_State* parent = reinterpret_cast<lua_State*>(parentState);
    lua_State* thread = FUN_141a033b0(parentState, parentState);
    if (parent != thread)
    {
        HksObject* from = parent->top;
        HksObject* to = thread->top;
        thread->top->t = parent->top[-1].t;
        to->v = from[-1].v;
        ++thread->top;
        --parent->top;
    }
    LuaObject obj;
    FUN_141a15bb0(&obj, thread, -1);
    --thread->top;
    return obj;
}
}
}
}   // namespace f4m_141a14d20

// @f4 0x141a14db0
namespace f4m_141a14db0 {
namespace hkbInternal
{
    struct lua_State;

    // Value slot of the Havok Script VM: type tag + payload.
    struct HksObject
    {
        unsigned int t;
        union
        {
            void* ptr;
            float number;
            int boolean;
        } v;
    };

    namespace hks
    {
        class CallStack
        {
        public:
            void growApiStack(lua_State* s, int n);

            void* m_records;
            void* m_lastrecord;
            void* m_current;
            void* m_current_lua_pc;
            void* m_hook_return_addr;
            int m_hook_level;
        };

        struct ApiStack
        {
            HksObject* top;
            HksObject* base;
            HksObject* alloc_top;
            HksObject* bottom;
        };

        enum
        {
            TNIL = 0,
            TBOOLEAN = 1,
            TLIGHTUSERDATA = 2,
            TNUMBER = 3
        };
    }

    struct lua_State
    {
        void* m_global;
        void* m_cEnv;
        void* m_debugHook;
        hks::CallStack m_callStack;
        hks::ApiStack m_apistack;
    };

    // API stack pushes (hks inlines these).
    inline void hks_pushobject(lua_State* L, const HksObject& o)
    {
        HksObject* top = L->m_apistack.top;
        *top = o;
        L->m_apistack.top = top + 1;
    }

    inline void hks_pushnumber(lua_State* L, float n)
    {
        HksObject* top = L->m_apistack.top;
        top->t = hks::TNUMBER;
        top->v.number = n;
        L->m_apistack.top = top + 1;
    }

    inline void hks_pushnil(lua_State* L)
    {
        HksObject* top = L->m_apistack.top;
        top->t = hks::TNIL;
        L->m_apistack.top = top + 1;
    }

    void hksi_lua_pushlstring(lua_State* s, const char* str, size_t l);

    inline void hks_pushstring(lua_State* L, const char* s)
    {
        if (!s)
        {
            hks_pushnil(L);
        }
        else
        {
            hksi_lua_pushlstring(L, s, strlen(s));
        }
    }

    int hks_obj_equal(lua_State* s, const HksObject* a, const HksObject* b);
    int hks_obj_lessthan(lua_State* s, const HksObject* a, const HksObject* b);

    // Stack slot of a negative (top-relative) index; null below the frame base.
    // Stack slot of a negative (top-relative) index; null (and isNull set) below the frame base.
    inline const HksObject* index2adr(lua_State* L, int idx, int& isNull)
    {
        const HksObject* p = L->m_apistack.top + idx;
        if (p >= L->m_apistack.base)
        {
            isNull = 0;
            return p;
        }
        isNull = 1;
        return 0;
    }

    inline int lua_equal(lua_State* L, int index1, int index2)
    {
        int null1;
        int null2;
        const HksObject* o1 = index2adr(L, index1, null1);
        const HksObject* o2 = index2adr(L, index2, null2);
        return (null1 || null2) ? 0 : hks_obj_equal(L, o1, o2);
    }

    inline int lua_lessthan(lua_State* L, int index1, int index2)
    {
        int null1;
        int null2;
        const HksObject* o1 = index2adr(L, index1, null1);
        const HksObject* o2 = index2adr(L, index2, null2);
        return (null1 || null2) ? 0 : hks_obj_lessthan(L, o1, o2);
    }

    inline void lua_pop(lua_State* L, int n) { L->m_apistack.top -= n; }

    inline void hks_checkstack(lua_State* L, int n)
    {
        if (L->m_apistack.top + n > L->m_apistack.alloc_top)
        {
            L->m_callStack.growApiStack(L, n);
        }
    }

    void hks_obj_settable(lua_State* s, const HksObject* table, const HksObject* key, const HksObject* value);

    namespace LuaPlus
    {
        class LuaObject;

        class LuaState
        {
        public:
            int Equal(const LuaObject& index1, const LuaObject& index2);
            int LessThan(const LuaObject& index1, const LuaObject& index2);
        };

        class LuaObject
        {
        public:
            lua_State* GetCState() const { return reinterpret_cast<lua_State*>(m_state); }

            void ChangeState(LuaState* state);
            void AssignString(LuaState* state, const char* value);

            void Push() const { hks_pushobject(GetCState(), m_object); }


            LuaState* m_state;
            HksObject m_object;
            LuaObject* m_next;
            LuaObject* m_prev;
        };
    }
}

// Pushes both objects and compares them with lua_equal; 0 if either is out of the frame.
// src: PC_PDB_2019 0x141a14db0
int hkbInternal::LuaPlus::LuaState::Equal(const LuaObject& index1, const LuaObject& index2)
{
    index1.Push();
    index2.Push();
    lua_State* L = index1.GetCState();
    const int ret = lua_equal(L, -2, -1);
    lua_pop(L, 2);
    return ret;
}
}   // namespace f4m_141a14db0

// @f4 0x141a14e60
namespace f4m_141a14e60 {
namespace hkbInternal
{
    struct lua_State;

    // Value slot of the Havok Script VM: type tag + payload.
    struct HksObject
    {
        unsigned int t;
        union
        {
            void* ptr;
            float number;
            int boolean;
        } v;
    };

    namespace hks
    {
        class CallStack
        {
        public:
            void growApiStack(lua_State* s, int n);

            void* m_records;
            void* m_lastrecord;
            void* m_current;
            void* m_current_lua_pc;
            void* m_hook_return_addr;
            int m_hook_level;
        };

        struct ApiStack
        {
            HksObject* top;
            HksObject* base;
            HksObject* alloc_top;
            HksObject* bottom;
        };

        enum
        {
            TNIL = 0,
            TBOOLEAN = 1,
            TLIGHTUSERDATA = 2,
            TNUMBER = 3
        };
    }

    struct lua_State
    {
        void* m_global;
        void* m_cEnv;
        void* m_debugHook;
        hks::CallStack m_callStack;
        hks::ApiStack m_apistack;
    };

    // API stack pushes (hks inlines these).
    inline void hks_pushobject(lua_State* L, const HksObject& o)
    {
        HksObject* top = L->m_apistack.top;
        *top = o;
        L->m_apistack.top = top + 1;
    }

    inline void hks_pushnumber(lua_State* L, float n)
    {
        HksObject* top = L->m_apistack.top;
        top->t = hks::TNUMBER;
        top->v.number = n;
        L->m_apistack.top = top + 1;
    }

    inline void hks_pushnil(lua_State* L)
    {
        HksObject* top = L->m_apistack.top;
        top->t = hks::TNIL;
        L->m_apistack.top = top + 1;
    }

    void hksi_lua_pushlstring(lua_State* s, const char* str, size_t l);

    inline void hks_pushstring(lua_State* L, const char* s)
    {
        if (!s)
        {
            hks_pushnil(L);
        }
        else
        {
            hksi_lua_pushlstring(L, s, strlen(s));
        }
    }

    int hks_obj_equal(lua_State* s, const HksObject* a, const HksObject* b);
    int hks_obj_lessthan(lua_State* s, const HksObject* a, const HksObject* b);

    // Stack slot of a negative (top-relative) index; null below the frame base.
    // Stack slot of a negative (top-relative) index; null (and isNull set) below the frame base.
    inline const HksObject* index2adr(lua_State* L, int idx, int& isNull)
    {
        const HksObject* p = L->m_apistack.top + idx;
        if (p >= L->m_apistack.base)
        {
            isNull = 0;
            return p;
        }
        isNull = 1;
        return 0;
    }

    inline int lua_equal(lua_State* L, int index1, int index2)
    {
        int null1;
        int null2;
        const HksObject* o1 = index2adr(L, index1, null1);
        const HksObject* o2 = index2adr(L, index2, null2);
        return (null1 || null2) ? 0 : hks_obj_equal(L, o1, o2);
    }

    inline int lua_lessthan(lua_State* L, int index1, int index2)
    {
        int null1;
        int null2;
        const HksObject* o1 = index2adr(L, index1, null1);
        const HksObject* o2 = index2adr(L, index2, null2);
        return (null1 || null2) ? 0 : hks_obj_lessthan(L, o1, o2);
    }

    inline void lua_pop(lua_State* L, int n) { L->m_apistack.top -= n; }

    inline void hks_checkstack(lua_State* L, int n)
    {
        if (L->m_apistack.top + n > L->m_apistack.alloc_top)
        {
            L->m_callStack.growApiStack(L, n);
        }
    }

    void hks_obj_settable(lua_State* s, const HksObject* table, const HksObject* key, const HksObject* value);

    namespace LuaPlus
    {
        class LuaObject;

        class LuaState
        {
        public:
            int Equal(const LuaObject& index1, const LuaObject& index2);
            int LessThan(const LuaObject& index1, const LuaObject& index2);
        };

        class LuaObject
        {
        public:
            lua_State* GetCState() const { return reinterpret_cast<lua_State*>(m_state); }

            void ChangeState(LuaState* state);
            void AssignString(LuaState* state, const char* value);

            void Push() const { hks_pushobject(GetCState(), m_object); }


            LuaState* m_state;
            HksObject m_object;
            LuaObject* m_next;
            LuaObject* m_prev;
        };
    }
}

// Pushes both objects and compares them with lua_lessthan; 0 if either is out of the frame.
// src: PC_PDB_2019 0x141a14e60
int hkbInternal::LuaPlus::LuaState::LessThan(const LuaObject& index1, const LuaObject& index2)
{
    index1.Push();
    index2.Push();
    lua_State* L = index1.GetCState();
    const int ret = lua_lessthan(L, -2, -1);
    lua_pop(L, 2);
    return ret;
}
}   // namespace f4m_141a14e60

// @f4 0x141a14f10
namespace f4m_141a14f10 {
// src: PC_PDB_2019 0x141a14f10
struct HksObject { int type; int pad; void* value; };
struct lua_State { char pad[0x48]; HksObject* top; HksObject* base; };
struct LuaStackObject { lua_State* m_state; int m_stackIndex; };
void FUN_141a03410(lua_State* L, const char* fmt, va_list args);
LuaStackObject* FUN_141a14f10(lua_State* L, LuaStackObject* ret, const char* fmt, ...)
{
  va_list args;
  va_start(args, fmt);
  FUN_141a03410(L, fmt, args);
  va_end(args);
  HksObject* top = L->top;
  ret->m_state = L;
  ret->m_stackIndex = (int)(top - L->base);
  return ret;
}
}   // namespace f4m_141a14f10

// @f4 0x141a14f60
namespace f4m_141a14f60 {
struct HksObject
{
    uint64_t type;
    uint64_t value;
};

struct LuaState;

extern const char DAT_142c55330[];

void FUN_141a104f0(LuaState* state, int level);
void FUN_141a03410(LuaState* state, const char* fmt, va_list args);
HksObject FUN_141a0ac90(LuaState* state, const char* str, size_t len, uint32_t hash);
void FUN_141a10580(LuaState* state, LuaState* target, int level, int maxDepth);
void FUN_141a032e0(LuaState* state, int count);
int FUN_141a03320(LuaState* state);

struct LuaState
{
    uint8_t pad00[0x48];
    HksObject* top;

    int FUN_141a14f60(const char* errorString, ...);
};

int LuaState::FUN_141a14f60(const char* errorString, ...)
{
    va_list args;
    FUN_141a104f0(this, 0);
    va_start(args, errorString);
    FUN_141a03410(this, errorString, args);
    va_end(args);

    HksObject obj = FUN_141a0ac90(this, DAT_142c55330, 1, 0x6b36abba);
    HksObject* slot = top;
    *slot = obj;
    top = slot + 1;
    FUN_141a10580(this, this, 0, 10);
    FUN_141a032e0(this, 4);
    return FUN_141a03320(this);
}
}   // namespace f4m_141a14f60
