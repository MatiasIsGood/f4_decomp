// src/f4staging/f4blk_142970000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <winsock2.h>
#include <Windows.h>
#include <windows.h>
#include <string.h>
#include <stdlib.h>
#include <intrin.h>

// @f4 0x142971010
namespace f4m_142971010 {
struct TreeBlock
{
	uint8_t unk00[0x30];
	TreeBlock* parent;
	uint8_t unk38[0x30];
	uint32_t count;
};

struct BlockTree
{
	void* allocator;
	uint32_t size;
	uint32_t depth;
	TreeBlock* root;
	TreeBlock* cursor;
};

void FUN_141b13830(BlockTree* tree);
TreeBlock* FUN_141b138a0(BlockTree* tree, uint32_t blockSize);

// Sets up an empty tree with one root block.
BlockTree* FUN_142971010(BlockTree* tree)
{
	FUN_141b13830(tree);
	tree->depth = 6;
	tree->size = 0;
	tree->root = NULL;
	tree->cursor = NULL;
	TreeBlock* root = FUN_141b138a0(tree, 0x80);
	root->count = 0;
	root->parent = NULL;
	tree->root = root;
	return tree;
}
}   // namespace f4m_142971010

// @f4 0x142971060
namespace f4m_142971060 {
struct TreeBlock
{
	uint8_t unk00[0x30];
	TreeBlock* parent;
	uint8_t unk38[0x30];
	uint32_t count;
};

struct BlockTree
{
	void* allocator;
	uint32_t size;
	uint32_t depth;
	TreeBlock* root;
	TreeBlock* cursor;
};

void FUN_141b13830(BlockTree* tree);
TreeBlock* FUN_141b138a0(BlockTree* tree, uint32_t blockSize);

// Sets up an empty tree with one root block.
BlockTree* FUN_142971060(BlockTree* tree)
{
	FUN_141b13830(tree);
	tree->depth = 6;
	tree->size = 0;
	tree->root = NULL;
	tree->cursor = NULL;
	TreeBlock* root = FUN_141b138a0(tree, 0x80);
	root->count = 0;
	root->parent = NULL;
	tree->root = root;
	return tree;
}
}   // namespace f4m_142971060

// @f4 0x142971100
namespace f4m_142971100 {
// addr: 0x140065150
// src: public symbol PC_PDB_2019 0x140065150

struct Node140065150 {
    char pad[0x30];
    Node140065150* next;
};

struct Block140065150 {
    char pad[0x30];
    Node140065150* slots[8];
    char pad2[0x68 - 0x70 + 0x40];
    unsigned int count;
};

struct Policy140065150 {
    void* arena;
    unsigned int size;
    int used;
    Block140065150* root;
    Node140065150* nodes;
};

struct NoOp140065150 {
};

extern "C" void FUN_142970400(Policy140065150* self, Node140065150** node, NoOp140065150& functor, bool freeMemory);
extern "C" void FUN_141b138c0(const Policy140065150* self, void* p);
extern "C" void FUN_141b13890(Policy140065150* self);

void FUN_142971100(Policy140065150* self)
{
    Block140065150* block = self->root;
    if (block) {
        NoOp140065150 functor;
        unsigned int n = *(unsigned int*)((char*)block + 0x68);
        if (n) {
            Node140065150** p = (Node140065150**)((char*)block + 0x30);
            do {
                FUN_142970400(self, p, functor, true);
                ++p;
                --n;
            } while (n);
            FUN_142970400(self, p, functor, true);
        }
        FUN_141b138c0(self, block);
        self->used += -6;
    }
    Node140065150** pp = (Node140065150**)&self->root;
    *pp = 0;
    Node140065150* node = self->nodes;
    while (node) {
        Node140065150* cur = node;
        node = node->next;
        FUN_141b138c0(self, cur);
    }
    self->size = 0;
    FUN_141b13890(self);
}
}   // namespace f4m_142971100

// @f4 0x142971270
namespace f4m_142971270 {
// FUN_142971270: deleting destructor of a pooled object with nothing to tear down: returns
// the block to the small-block pool when bit 0 of a_flags asks for it.

struct PoolState
{
    int state;
};

struct InstancePool
{
    unsigned char pad00[0x10];
};

extern InstancePool DAT_1438cc980;
extern PoolState DAT_1438cce00;

void FUN_141b0f450(InstancePool* a_pool, PoolState* a_state);
void FUN_141b0f2e0(InstancePool* a_pool, void* a_block, int a_unk);

struct TrivialPooled
{
    TrivialPooled* FUN_142971270(unsigned int a_flags);
};

TrivialPooled* TrivialPooled::FUN_142971270(unsigned int a_flags)
{
    if (a_flags & 1) {
        if (DAT_1438cce00.state != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, this, 0);
    }
    return this;
}
}   // namespace f4m_142971270

// @f4 0x1429712d0
namespace f4m_1429712d0 {
extern "C" __declspec(dllimport) int __stdcall memcpy_s(void* destination, uint64_t destinationSize, const void* source, uint64_t byteCount);

struct Output
{
    uint64_t unknown000;
    uint64_t unknown008;
};

struct SourceTable
{
    uint64_t unknown000[6];
    uint64_t unknown030[2];
};

void FUN_1429712d0(Output* output, SourceTable* table, uint32_t index)
{
    memcpy_s(output, 8, &table->unknown000[index], 8);
    output->unknown008 = table->unknown030[index + 1];
}
}   // namespace f4m_1429712d0

// @f4 0x142971320
namespace f4m_142971320 {
extern void FUN_142970400(void* self, void* a2, uint32_t* a3, bool flag);
extern void FUN_141b138c0(void* self, void* node);

void FUN_142971320(void* self, bool freeNodes)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint32_t dummy;
    FUN_142970400(self, base + 0x10, &dummy, freeNodes);
    if (freeNodes) {
        for (uint8_t* node = *reinterpret_cast<uint8_t**>(base + 0x18); node != nullptr; ) {
            uint8_t* cur = node;
            node = *reinterpret_cast<uint8_t**>(node + 0x30);
            FUN_141b138c0(self, cur);
        }
    }
    *reinterpret_cast<uint32_t*>(base + 0x8) = 0;
}
}   // namespace f4m_142971320

// @f4 0x142971380
namespace f4m_142971380 {
void FUN_141b138c0(void);

void FUN_142971380(void* apArg1, void* apArg2, uint8_t apArg3)
{
    void* obj = apArg1;
    if (apArg3 != 0)
    {
        FUN_141b138c0();
        *((int32_t*)((uintptr_t)obj + 0xc)) -= 6;
    }
    else
    {
        void* value = *((void**)((uintptr_t)obj + 0x18));
        *((int32_t*)((uintptr_t)apArg2 + 0x68)) = 0;
        *((void**)((uintptr_t)apArg2 + 0x30)) = value;
        *((void**)((uintptr_t)obj + 0x18)) = apArg2;
    }
}
}   // namespace f4m_142971380

// @f4 0x1429713d0
namespace f4m_1429713d0 {
// Copies count entries between two paired tables: the second table follows the first seven entries.
void FUN_1429713d0(uint64_t* dest, uint32_t destIndex, const uint64_t* source, uint32_t sourceIndex, uint32_t count)
{
    if (count)
    {
        size_t bytes = count * sizeof(uint64_t);
        memcpy_s(dest + destIndex, bytes, source + sourceIndex, bytes);
        memcpy_s(dest + destIndex + 7, bytes, source + sourceIndex + 7, bytes);
    }
}
}   // namespace f4m_1429713d0

// @f4 0x142971450
namespace f4m_142971450 {
extern void* FUN_141b138a0(void* pool, uint32_t size);

void* FUN_142971450(void* pool)
{
    uint8_t* node = *reinterpret_cast<uint8_t**>(static_cast<uint8_t*>(pool) + 0x18);
    if (node != nullptr) {
        *reinterpret_cast<void**>(static_cast<uint8_t*>(pool) + 0x18) =
            *reinterpret_cast<void**>(node + 0x30);
    } else {
        node = static_cast<uint8_t*>(FUN_141b138a0(pool, 0x80));
        *reinterpret_cast<uint32_t*>(static_cast<uint8_t*>(pool) + 0xc) += 6;
    }
    *reinterpret_cast<void**>(node + 0x30) = nullptr;
    *reinterpret_cast<uint32_t*>(node + 0x68) = 0;
    return node;
}
}   // namespace f4m_142971450

// @f4 0x1429714b0
namespace f4m_1429714b0 {
struct BTreeNode_1429714b0
{
    uint64_t keys[6];
    BTreeNode_1429714b0* children[7];
    uint32_t count;
};

struct BTreeSet_1429714b0
{
    uint64_t unk00;
    uint64_t unk08;
    BTreeNode_1429714b0* root;
};
bool FUN_1429714b0(BTreeSet_1429714b0* set, const uint64_t& key)
{
    if (set->root)
    {
        bool found = false;
        BTreeNode_1429714b0* node = set->root;
        do
        {
            uint32_t count = node->count;
            uint32_t lo = 0;
            uint32_t hi = count;
            while (lo < hi)
            {
                uint32_t mid = (lo + hi) >> 1;
                if (key <= node->keys[mid])
                    hi = mid;
                else
                    lo = mid + 1;
            }
            if (hi < count && node->keys[hi] == key)
            {
                found = true;
                break;
            }
            node = node->children[hi];
        } while (node);
        return found;
    }
    return false;
}
}   // namespace f4m_1429714b0

// @f4 0x1429715a0
namespace f4m_1429715a0 {
struct BTreeNode {
    uint64_t keys[6];
    BTreeNode* children[7];
    uint32_t count;
};

struct BTree {
    void* field_0;
    uint32_t size;
    uint32_t nodeCount;
    BTreeNode* root;
    BTreeNode* freeList;
};

struct BTreeSplit {
    uint64_t key;
    BTreeNode* right;
};

struct BTreeInsertState {
    bool* owner;
    uint32_t added;
};

BTreeNode* FUN_141b138a0(BTree* tree, uint32_t size);
bool FUN_142970a70(BTree* tree, BTreeNode* node, int* split, BTreeSplit* result, const uint64_t* key, void* value,
                   BTreeInsertState* state, bool replace);

bool FUN_1429715a0(BTree* tree, const uint64_t* key, void* value)
{
    if (!tree->root) {
        BTreeNode* node = tree->freeList;
        if (node) {
            tree->freeList = node->children[0];
        } else {
            node = FUN_141b138a0(tree, 0x80);
            tree->nodeCount += 6;
        }
        node->count = 0;
        tree->root = node;
        node->children[0] = 0;
    }
    BTreeNode* root = tree->root;
    bool seen;
    BTreeSplit result;
    result.right = 0;
    int split = 0;
    BTreeInsertState state = { &seen, 1 };
    bool added = FUN_142970a70(tree, root, &split, &result, key, value, &state, false);
    if (split) {
        BTreeNode* node = tree->freeList;
        if (node) {
            tree->freeList = node->children[0];
        } else {
            node = FUN_141b138a0(tree, 0x80);
            tree->nodeCount += 6;
        }
        node->count = 1;
        node->children[0] = root;
        node->keys[0] = result.key;
        node->children[1] = result.right;
        tree->root = node;
    }
    tree->size += state.added;
    return added;
}
}   // namespace f4m_1429715a0

// @f4 0x142971710
namespace f4m_142971710 {
// Shifts the slots above index up by one in both 64-bit arrays.
void FUN_142971710(uint64_t* items, uint32_t index, uint32_t last)
{
    uint32_t count = last - index;
    if (count == 0)
        return;

    memmove_s(items + index + 1, count * sizeof(uint64_t), items + index, count * sizeof(uint64_t));
    memmove_s(items + index + 8, count * sizeof(uint64_t), items + index + 7, count * sizeof(uint64_t));
}
}   // namespace f4m_142971710

// @f4 0x142971780
namespace f4m_142971780 {
// Reference: saved FNV message-box helper; actual IAT, argument order and MB_TOPMOST value verified against target.
int FUN_142971780(const char* text,const char* title){MessageBoxA(0,text,title,MB_TOPMOST);return 0;}
}   // namespace f4m_142971780

// @f4 0x1429717a0
namespace f4m_1429717a0 {
extern bool DAT_1438cc842;
extern LARGE_INTEGER DAT_146736278;
extern LARGE_INTEGER DAT_146736280;

// Seconds since the first call (the counter's start is taken then).
float NiGetCurrentTimeInSec()
{
    if (DAT_1438cc842) {
        QueryPerformanceFrequency(&DAT_146736278);
        QueryPerformanceCounter(&DAT_146736280);
        DAT_1438cc842 = false;
    }
    LARGE_INTEGER now;
    QueryPerformanceCounter(&now);
    return static_cast<float>(static_cast<double>(now.QuadPart - DAT_146736280.QuadPart) / static_cast<double>(DAT_146736278.QuadPart));
}
}   // namespace f4m_1429717a0

// @f4 0x142971810
namespace f4m_142971810 {
void NiStandardizeFilePath(char* path)
{
    if (path)
    {
        size_t length = strlen(path);
        size_t out = 0;
        bool previousSlash = false;
        for (size_t index = 0; index < length; ++index)
        {
            char current = path[index];
            char separator = current == '/' ? '\\' : current;
            bool isSlash = separator == '\\';
            if (!isSlash || !previousSlash || index <= 1)
            {
                path[out++] = separator;
                previousSlash = isSlash;
            }
        }
        path[out] = 0;
    }
}
}   // namespace f4m_142971810

// @f4 0x142971890
namespace f4m_142971890 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char DAT_142eb90d8[];
}

void FUN_142971890(void* self)
{
    *(void**)self = DAT_142eb90d8;
}
}   // namespace f4m_142971890

// @f4 0x1429718a0
namespace f4m_1429718a0 {
struct Object
{
	void** pVtable;
	char pad08[0x8];
	unsigned __int64 uiValue;
};
extern void* DAT_1430a2e88[];
void FUN_141b67230(Object* apThis);

Object* FUN_1429718a0(Object* apThis)
{
	FUN_141b67230(apThis);
	apThis->pVtable = DAT_1430a2e88;
	apThis->uiValue = 0xffffffffffffffff;
	return apThis;
}
}   // namespace f4m_1429718a0

// @f4 0x1429718d0
namespace f4m_1429718d0 {
// src: PC_PDB_2019 0x1429718d0 (declaration types; members are read and written at byte offsets)

extern "C" __declspec(dllimport) uint64_t __stdcall accept(uint64_t, uint32_t, uint32_t);
extern "C" __declspec(dllimport) uint64_t __stdcall socket(uint32_t, uint32_t, uint32_t);
extern "C" __declspec(dllimport) void __stdcall FreeAddrInfoW(uint64_t);
extern "C" __declspec(dllimport) void __stdcall GetAddrInfoW(uint32_t, uint8_t*, uint8_t*, uint8_t*);
extern "C" __declspec(dllimport) void __stdcall _itow_s(uint32_t, uint8_t*, uint32_t, uint32_t);
extern "C" __declspec(dllimport) void __stdcall bind(uint64_t, uint64_t, uint32_t);
extern "C" __declspec(dllimport) void __stdcall listen(uint64_t, uint32_t);

void FUN_1429718d0(uint8_t* self, uint32_t a1)
{
    uint64_t l58[3];
    uint64_t l40[7];
    uint64_t h8;
    uint64_t r0;
    uint64_t t1;
    uint64_t r2;
    r0 = socket(0x17, 1, 6);
    *(uint64_t*)(self + 0x10) = r0;
    *(uint64_t*)((uint8_t*)l40) = (uint64_t)0;
    *(uint64_t*)((uint8_t*)l40 + 0x8) = (uint64_t)0;
    *(uint32_t*)((uint8_t*)l40 + 0x4) = 0x17;
    *(uint32_t*)((uint8_t*)l40 + 0x8) = 1;
    *(uint32_t*)((uint8_t*)l40 + 0xc) = 6;
    *(uint32_t*)((uint8_t*)l40) = 1;
    *(uint64_t*)((uint8_t*)l40 + 0x10) = (uint64_t)0;
    *(uint64_t*)((uint8_t*)l40 + 0x18) = (uint64_t)0;
    *(uint64_t*)((uint8_t*)l40 + 0x20) = (uint64_t)0;
    *(uint64_t*)((uint8_t*)l40 + 0x28) = (uint64_t)0;
    _itow_s(a1, ((uint8_t*)l58), 0xa, 0xa);
    GetAddrInfoW(0, ((uint8_t*)l58), ((uint8_t*)l40), (uint8_t*)&h8);
    bind(*(uint64_t*)(self + 0x10), *(uint64_t*)((uint8_t*)(uint8_t*)h8 + 0x20), *(uint32_t*)((uint8_t*)(uint8_t*)h8 + 0x10));
    FreeAddrInfoW(h8);
    listen(*(uint64_t*)(self + 0x10), 1);
    t1 = *(uint64_t*)(self + 0x10);
    r2 = accept(t1, 0, 0);
    *(uint64_t*)(self + 0x8) = r2;
}
}   // namespace f4m_1429718d0

// @f4 0x1429719d0
namespace f4m_1429719d0 {
struct Connection_1429719d0 {
    char pad00[0x10];
    SOCKET socket;  // 10
};

// Shuts down both directions of the connection's socket.
void FUN_1429719d0(Connection_1429719d0* connection)
{
    shutdown(connection->socket, SD_BOTH);
}
}   // namespace f4m_1429719d0

// @f4 0x1429719f0
namespace f4m_1429719f0 {
// src: RTTI
//
// The table at 0x1430a2e88 is preceded by an object locator that reaches the type
// descriptor for class BSSocketServer, and this function is the entry three slots
// into that table.  The class and the slot are the evidence for a virtual member;
// the slots before it and the rest of the class are not modelled, because nothing
// here says what they are.
//
// The function hands the socket it holds to the socket-closing routine and marks
// the handle unused afterwards.  The handle is pointer sized: the read of it and
// the write of the unused marker are both the width of a pointer.  Only the two
// fields needed to place and hold it are declared.
extern "C" __declspec(dllimport) int closesocket(unsigned __int64 socket);

class BSSocketServer
{
public:
    virtual void CloseSocket();

protected:
    void*            unknown08;        // not reached here; places the handle below
    unsigned __int64 socket;           // closed and then marked unused
};

void BSSocketServer::CloseSocket()
{
    closesocket(this->socket);
    this->socket = ~static_cast<unsigned __int64>(0);
}
}   // namespace f4m_1429719f0

// @f4 0x142971a20
namespace f4m_142971a20 {
extern "C" __declspec(dllimport) uint64_t __stdcall socket(int af, int type, int protocol);

// Reasoned: creates the IPv6 TCP socket (0x10).
struct FUN_142971a20_Connection
{
    void FUN_142971a20();

    uint64_t unk00;
    uint64_t unk08;
    uint64_t sock; // 0x10
};

void FUN_142971a20_Connection::FUN_142971a20()
{
    sock = socket(23, 1, 6);
}
}   // namespace f4m_142971a20

// @f4 0x142971a60
namespace f4m_142971a60 {
struct sockaddr;

// What a name lookup is asked for and what it answers.  src: Windows Sockets (ADDRINFOW)
struct addrinfoW {
    int ai_flags;
    int ai_family;
    int ai_socktype;
    int ai_protocol;
    size_t ai_addrlen;
    wchar_t* ai_canonname;
    sockaddr* ai_addr;
    addrinfoW* ai_next;
};

extern "C" __declspec(dllimport) int __stdcall GetAddrInfoW(const wchar_t* nodeName, const wchar_t* serviceName,
                                                             const addrinfoW* hints, addrinfoW** result);
extern "C" __declspec(dllimport) void __stdcall FreeAddrInfoW(addrinfoW* info);
extern "C" __declspec(dllimport) int __stdcall bind(uintptr_t socket, const sockaddr* name, int nameLength);

// A listening connection.
struct Listener {
    enum { Passive = 1, FamilyInet6 = 23, SocketStream = 1, ProtocolTcp = 6 };

    void FUN_142971a60(int port);

    uint64_t unk00;
    uint64_t unk08;
    uintptr_t socket;
};

// Binds the socket to a port on every local address: looks up the passive TCP address for the port over IPv6
// and binds to the first answer.
void Listener::FUN_142971a60(int port)
{
    addrinfoW hints;
    memset(&hints, 0, sizeof(hints));
    hints.ai_family = FamilyInet6;
    hints.ai_socktype = SocketStream;
    hints.ai_protocol = ProtocolTcp;
    hints.ai_flags = Passive;

    wchar_t service[10];
    _itow_s(port, service, 10);

    addrinfoW* result;
    GetAddrInfoW(0, service, &hints, &result);
    bind(socket, result->ai_addr, static_cast<int>(result->ai_addrlen));
    FreeAddrInfoW(result);
}
}   // namespace f4m_142971a60

// @f4 0x142971b30
namespace f4m_142971b30 {
extern "C" __declspec(dllimport) uint64_t __stdcall accept(uint64_t s, void* addr, int* addrlen);

// Reasoned: accepts a connection on the listening socket (0x10) into 0x08.
struct FUN_142971b30_Server
{
    void FUN_142971b30();

    uint64_t unk00;
    uint64_t client; // 0x08
    uint64_t listen; // 0x10
};

void FUN_142971b30_Server::FUN_142971b30()
{
    client = accept(listen, NULL, NULL);
}
}   // namespace f4m_142971b30

// @f4 0x142971b60
namespace f4m_142971b60 {
// Allocates a block of the given size (8-byte aligned) from the current thread's heap, after making sure the memory
// manager is initialised; returns null when there is no heap.

struct ScrapHeap
{
	void* FUN_141b13f70(uint64_t a_size, uint32_t a_alignment);
};

struct MemoryManager
{
	void FUN_141b0f450(int32_t* a_state);
	ScrapHeap* FUN_141b0e470();
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void* FUN_142971b60(uint32_t a_size)
{
	if (DAT_1438cce00 != 2)
		DAT_1438cc980.FUN_141b0f450(&DAT_1438cce00);
	ScrapHeap* heap = DAT_1438cc980.FUN_141b0e470();
	if (heap)
		return heap->FUN_141b13f70(a_size, 8);
	return 0;
}
}   // namespace f4m_142971b60

// @f4 0x142971bc0
namespace f4m_142971bc0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

void* FUN_141b0e470(void*);
void FUN_141b0f450(void*, void*);
void FUN_141b14580(void*, void*);

void FUN_142971bc0(void* object)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    void* result = FUN_141b0e470(DAT_1438cc980);
    if (object != 0) {
        if (result != 0) {
            FUN_141b14580(result, object);
        }
    }
}
}   // namespace f4m_142971bc0

// @f4 0x142971c20
namespace f4m_142971c20 {
void FUN_141b949a0();

void FUN_142971c20(void)
{
    FUN_141b949a0();
    return;
}
}   // namespace f4m_142971c20

// @f4 0x142971c30
namespace f4m_142971c30 {
void FUN_141b94a40(void*, void*);
void FUN_141bb9fe0(void*);

void FUN_142971c30(void* apArg1, void* apArg2)
{
    FUN_141b94a40(apArg1, apArg2);
    FUN_141bb9fe0(apArg2);
}
}   // namespace f4m_142971c30

// @f4 0x142971c60
namespace f4m_142971c60 {
struct Stream{void* FUN_141bba1a0();};struct Controller{void* field0;void* field8;void* target;void FUN_141b94a50(Stream*);void FUN_142971c60(Stream*);};void Controller::FUN_142971c60(Stream* stream){FUN_141b94a50(stream);target=stream->FUN_141bba1a0();}
}   // namespace f4m_142971c60

// @f4 0x142971ca0
namespace f4m_142971ca0 {
class Child_142971ca0 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Notify(void* value);  // slot 29
};
struct Object_142971ca0 {
    char pad00[0x10];
    Child_142971ca0* child;  // 10
};
bool FUN_141b94a60(Object_142971ca0* object, void* value);

// Applies the value (FUN_141b94a60), then passes it to the child (slot 29); false when it was not applied.
bool FUN_142971ca0(Object_142971ca0* object, void* value)
{
    if (!FUN_141b94a60(object, value)) {
        return false;
    }
    if (object->child) {
        object->child->Notify(value);
    }
    return true;
}
}   // namespace f4m_142971ca0

// @f4 0x142971cf0
namespace f4m_142971cf0 {
class Arg1;
struct Object;

class Arg1
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11(unsigned __int64);
};

struct Object
{
	char pad00[0x10];
	unsigned __int64 u10;
};

void FUN_141b94a80();

void FUN_142971cf0(Object* apThis, Arg1* apArg1)
{
	FUN_141b94a80();
	apArg1->V11(apThis->u10);
}
}   // namespace f4m_142971cf0

// @f4 0x142971d30
namespace f4m_142971d30 {
// src: PC_PDB_2019 0x142971d30

class NiAVObject;

class NiRefObject
{
public:
    virtual void IncRefCount();
    unsigned int m_uiRefCount;
};

class NiObject : public NiRefObject
{
public:
    virtual bool IsEqual(NiObject* pkObject);
};

class NiCollisionObject : public NiObject
{
public:
    NiAVObject* m_pkSceneObject;
    virtual bool IsEqual(NiObject* pkObject);
};

bool NiCollisionObject::IsEqual(NiObject* pkObject)
{
    if (!NiObject::IsEqual(pkObject))
        return false;

    if (((m_pkSceneObject != NULL) && (pkObject == NULL)) ||
        ((m_pkSceneObject == NULL) && (pkObject != NULL)))
        return false;

    return true;
}
}   // namespace f4m_142971d30

// @f4 0x142971d90
namespace f4m_142971d90 {
// src: RTTI (??_7NiCollisionObject@@6B@ at DAT_1430a2ed8, the vtable this constructor installs).
extern const void* DAT_1430a2ed8;

class NiCollisionObject;

// The scene object: its collision object is a counted pointer at +0x100.
struct NiAVObject
{
	void* m_vtable;  // 000
	uint64_t unk008, unk010, unk018, unk020, unk028, unk030, unk038, unk040;  // 008-047
	uint64_t unk048, unk050, unk058, unk060, unk068, unk070, unk078, unk080;  // 048-087
	uint64_t unk088, unk090, unk098, unk0A0, unk0A8, unk0B0, unk0B8, unk0C0;  // 088-0C7
	uint64_t unk0C8, unk0D0, unk0D8, unk0E0, unk0E8, unk0F0, unk0F8;          // 0C8-0FF
	NiCollisionObject* m_collisionObject;  // 100
};

// A collision object: reference counted (count at +8, deletion through the second virtual), its scene object at
// +0x10, told of a new scene object through the virtual at slot 0x28.
class NiCollisionObject
{
public:
	virtual ~NiCollisionObject();
	virtual void DeleteThis();
	virtual void Unk02();
	virtual void Unk03();
	virtual void Unk04();
	virtual void Unk05();
	virtual void Unk06();
	virtual void Unk07();
	virtual void Unk08();
	virtual void Unk09();
	virtual void Unk0A();
	virtual void Unk0B();
	virtual void Unk0C();
	virtual void Unk0D();
	virtual void Unk0E();
	virtual void Unk0F();
	virtual void Unk10();
	virtual void Unk11();
	virtual void Unk12();
	virtual void Unk13();
	virtual void Unk14();
	virtual void Unk15();
	virtual void Unk16();
	virtual void Unk17();
	virtual void Unk18();
	virtual void Unk19();
	virtual void Unk1A();
	virtual void Unk1B();
	virtual void Unk1C();
	virtual void Unk1D();
	virtual void Unk1E();
	virtual void Unk1F();
	virtual void Unk20();
	virtual void Unk21();
	virtual void Unk22();
	virtual void Unk23();
	virtual void Unk24();
	virtual void Unk25();
	virtual void Unk26();
	virtual void Unk27();
	virtual void SetSceneObject(NiAVObject* a_sceneObject);  // 28

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;   // 08
	NiAVObject* m_sceneObject;  // 10

	NiCollisionObject* FUN_142971d90(NiAVObject* a_sceneObject);
	void FUN_141b94ee0();
};

// The constructor written out: the base part's constructor, the vtable, the scene object; then the scene object
// takes this as its collision object (a counted assignment) and, if that object's scene object differs, tells it.
NiCollisionObject* NiCollisionObject::FUN_142971d90(NiAVObject* a_sceneObject)
{
	FUN_141b94ee0();
	*reinterpret_cast<const void**>(this) = &DAT_1430a2ed8;
	m_sceneObject = a_sceneObject;
	if (a_sceneObject) {
		NiCollisionObject* old = a_sceneObject->m_collisionObject;
		if (old != this) {
			_InterlockedIncrement(&m_refCount);
			a_sceneObject->m_collisionObject = this;
			if (old) {
				old->DecRefCount();
			}
			NiCollisionObject* collision = a_sceneObject->m_collisionObject;
			if (collision && collision->m_sceneObject != a_sceneObject) {
				collision->SetSceneObject(a_sceneObject);
			}
		}
	}
	return this;
}
}   // namespace f4m_142971d90

// @f4 0x142971e20
namespace f4m_142971e20 {
struct Obj {
    void* m_vt;
};
extern "C" char DAT_142c4cc38;
extern "C" long DAT_145c08e70;
extern "C" long __cdecl _InterlockedDecrement(long volatile*);
void FUN_142971e20(Obj* self) { self->m_vt = &DAT_142c4cc38; _InterlockedDecrement(&DAT_145c08e70); }
}   // namespace f4m_142971e20

// @f4 0x142971e40
namespace f4m_142971e40 {
struct UserObject;
struct SelfObject;

// The self object's virtual table: the release entry and a late notification entry.
// src: reasoned name
struct SelfVtbl {
    void (*unknown00)(SelfObject*);       // +0x00
    void (*release)(SelfObject*);         // +0x08
    char pad10[0x140 - 0x10];
    void (*adopted)(SelfObject*, UserObject*);  // +0x140
};

// The ref-counted object that is registered with a user.  src: reasoned name
struct SelfObject {
    SelfVtbl* vtbl;          // +0x00
    volatile long refCount;  // +0x08
    char pad0c[4];
    UserObject* owner;       // +0x10
};

// The user object: the object it currently uses.  src: reasoned name
struct UserObject {
    char pad00[0x100];
    SelfObject* self;  // +0x100
};

// Registers this object with the user, releasing the object it used before.
void FUN_142971e40(SelfObject* self, UserObject* user)
{
    self->owner = user;
    if (user == NULL)
        return;

    SelfObject* previous = user->self;
    if (previous == self)
        return;

    _InterlockedIncrement(&self->refCount);
    user->self = self;

    if (previous != NULL && _InterlockedDecrement(&previous->refCount) == 0)
        previous->vtbl->release(previous);

    if (user->self != NULL && user->self->owner != user)
        return user->self->vtbl->adopted(user->self, user);
}
}   // namespace f4m_142971e40

// @f4 0x142971eb0
namespace f4m_142971eb0 {
struct Object
{
	void** pVtable;
	char pad08[0x8];
	unsigned __int64 uiValue;
};
extern void* DAT_1430a2ed8[];
void FUN_141b94ee0(Object* apThis);

Object* FUN_142971eb0(Object* apThis)
{
	FUN_141b94ee0(apThis);
	apThis->pVtable = DAT_1430a2ed8;
	apThis->uiValue = 0;
	return apThis;
}
}   // namespace f4m_142971eb0

// @f4 0x142971ee0
namespace f4m_142971ee0 {
struct NiRTTI;
extern const NiRTTI DAT_146736290;

class NiCollisionObject {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiCollisionObject::GetRTTI() const
{
    return &DAT_146736290;
}
}   // namespace f4m_142971ee0
