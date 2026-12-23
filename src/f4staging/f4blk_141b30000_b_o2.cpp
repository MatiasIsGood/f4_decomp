// src/f4staging/f4blk_141b30000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSimpleList.h"
#include <emmintrin.h>

// @f4 0x141b3be10
namespace f4m_141b3be10 {
// src: strings in the executable ("LibpadOutput", "Libpad", "CreateSemaphore error")
// InitLibpad: sets up the gamepad output semaphore and the 32-slot submission list.

struct Item_141b3be10 {
    int index;
    void* handle;
    unsigned short flags;
    void* data;
};

typedef BSSimpleList<Item_141b3be10> Node;

extern "C" {
__declspec(dllimport) void* __stdcall CreateSemaphoreW(void*, long, long, const wchar_t*);
__declspec(dllimport) int __stdcall MessageBoxW(void*, const wchar_t*, const wchar_t*, unsigned);
__declspec(dllimport) void __stdcall InitializeCriticalSection(void*);
__declspec(dllimport) void __stdcall EnterCriticalSection(void*);
__declspec(dllimport) void __stdcall LeaveCriticalSection(void*);

extern void* DAT_145b66d40;
extern unsigned char DAT_145b66d48[0x28];
extern Node DAT_145b66d80[32];
extern __declspec(align(16)) unsigned char DAT_145b67270[16];
extern const wchar_t DAT_142e0f050[];
extern const wchar_t DAT_142e0f070[];
extern const wchar_t DAT_142e0f080[];
}

extern "C" void InitLibpad() {
    DAT_145b66d40 = CreateSemaphoreW(nullptr, 0, 0x20, DAT_142e0f050);
    if (!DAT_145b66d40) {
        MessageBoxW(nullptr, DAT_142e0f080, DAT_142e0f070, 0x10);
        return;
    }
    InitializeCriticalSection(DAT_145b66d48);
    *reinterpret_cast<__m128i*>(DAT_145b67270) = _mm_setzero_si128();
    intptr_t cursor = reinterpret_cast<intptr_t>(DAT_145b66d80);
    do {
        Node* node = reinterpret_cast<Node*>(cursor - 0x10);
        node->m_item.handle = nullptr;
        node->m_item.flags = 0;
        node->m_pkNext = nullptr;
        node->m_item.data = nullptr;
        node->m_item.index = -1;
        EnterCriticalSection(DAT_145b66d48);
        node->m_pkNext = nullptr;
        Node* tail = DAT_145b66d80[31].m_pkNext;
        if (!tail) { DAT_145b66d80[31].m_pkNext = node; }
        else { while (tail->m_pkNext) tail = tail->m_pkNext; tail->m_pkNext = node; }
        LeaveCriticalSection(DAT_145b66d48);
        cursor += 0x28;
    } while (cursor < reinterpret_cast<intptr_t>(DAT_145b66d80) + 0x28*32);
}
}   // namespace f4m_141b3be10

// @f4 0x141b3bf20
namespace f4m_141b3bf20 {
struct Localm18;
struct Result0;
struct Arg1;

struct Localm18
{
	char pad00[0x10];
};

struct Result0
{
	unsigned __int64 u0;
	unsigned char u8;
};

struct Arg1
{
	unsigned __int64 u0;
	unsigned char u8;
};

extern unsigned char DAT_145b65d5a;
Result0* FUN_141b36450(unsigned __int64, void*, unsigned int, unsigned __int64, unsigned char);

Arg1* FUN_141b3bf20(unsigned __int64 auiArg0, Arg1* apArg1, unsigned __int64 auiArg2)
{
	Localm18 kLocalm18;
	Result0* r0 = FUN_141b36450(auiArg0, &kLocalm18, 0, auiArg2, (unsigned char)DAT_145b65d5a);
	unsigned __int64 v0 = r0->u0;
	apArg1->u8 = (unsigned char)r0->u8;
	apArg1->u0 = v0;
	return apArg1;
}
}   // namespace f4m_141b3bf20

// @f4 0x141b3bf60
namespace f4m_141b3bf60 {
// Result of inserting a wide string into the set; node is the tree node, flag is a flag.
struct InsertResult
{
    void* node;
    unsigned char flag;

    InsertResult() {}
    InsertResult(const InsertResult& other) : node(other.node), flag(other.flag) {}
};

extern unsigned char DAT_145b65d5a;

extern "C" {
InsertResult* FUN_141b36450(void* tree, InsertResult* out, int zero, void* extra, unsigned char flag);
}

// std::set<std::basic_string<wchar_t>>::insert  // src: PDB 1.10.155
InsertResult* FUN_141b3bf60(void* tree, InsertResult* __restrict output, void* extra)
{
    InsertResult local;
    InsertResult result = *FUN_141b36450(tree, &local, 0, extra, DAT_145b65d5a);
    output->node = result.node;
    output->flag = result.flag;
    return output;
}
}   // namespace f4m_141b3bf60
