// src/f4staging/f4blk_142930000_6_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142936818
namespace f4m_142936818 {
struct FacetVTable
{
    void* destroy;
    void* incref;
    void* (*decref)(void*);
};

struct FacetResultVTable
{
    void (*destroy)(void*, int);
};

struct FacetResult
{
    FacetResultVTable* vtbl;
};

struct _Facet_base
{
    FacetVTable* volatile vtbl;
};

struct _Fac_node
{
    _Fac_node* volatile _Next;
    _Facet_base* volatile _Facptr;
};

struct _Fac_tidy_reg_t
{
    void FUN_142936818();
};

extern _Fac_node* DAT_1467347a8;
void FUN_140003110(void*);

static __forceinline void DestroyNode(_Fac_node* nodeptr, _Facet_base* facet)
{
    FacetResult* result = static_cast<FacetResult*>(facet->vtbl->decref(facet));
    if (result != nullptr)
        (&result->vtbl)[0]->destroy(result, 1);

    FUN_140003110(nodeptr);
}

void _Fac_tidy_reg_t::FUN_142936818()
{
    _Fac_node* nodeptr;
    goto check;

process:
    {
        _Fac_node* next = (&nodeptr->_Next)[0];
        _Facet_base* facet = (&nodeptr->_Facptr)[0];
        (&DAT_1467347a8)[0] = next;
        DestroyNode(nodeptr, facet);
    }

check:
    nodeptr = DAT_1467347a8;
    if (nodeptr != nullptr)
        goto process;
}
}   // namespace f4m_142936818

// @f4 0x142936acc
namespace f4m_142936acc {
typedef void (__cdecl* _PVFV)(void);

extern "C" __declspec(dllimport) void* __cdecl _calloc_crt(size_t count, size_t size);
extern "C" __declspec(dllimport) void* __stdcall EncodePointer(void* ptr);

extern _PVFV* DAT_146736310;   // __onexitbegin (encoded)
extern _PVFV* DAT_146736308;   // __onexitend (encoded)

// src: reasoned name unknown; kept as the placeholder (the CRT's __atonexitinit: sets up the atexit table)
int FUN_142936acc()
{
    _PVFV* onexitbegin;

    if (DAT_146736310 != 0)
        return 0;

    onexitbegin = (_PVFV*)_calloc_crt(32, sizeof(_PVFV));
    DAT_146736308 = DAT_146736310 = (_PVFV*)EncodePointer(onexitbegin);

    if (onexitbegin == 0)
        return 24;

    *onexitbegin = (_PVFV)0;
    return 0;
}
}   // namespace f4m_142936acc

// @f4 0x142936bf8
namespace f4m_142936bf8 {
// type_info::_type_info_dtor_internal_method (the destructor's body)
void FUN_142937eec(void* apThis);
// eh vector destructor iterator
void __stdcall FUN_1429372a8(void* ptr, size_t size, int count, void (__stdcall* pDtor)(void*));

// src: reasoned name unknown; kept as the placeholder (type_info's vector deleting destructor)
void* FUN_142936bf8(void* apThis, unsigned int auiFlags)
{
    if (auiFlags & 2)
    {
        size_t* pBlock = (size_t*)apThis - 1;
        FUN_1429372a8(apThis, 0x18, (int)*pBlock, FUN_142937eec);
        if (auiFlags & 1)
            operator delete(pBlock);
        return pBlock;
    }
    FUN_142937eec(apThis);
    if (auiFlags & 1)
        operator delete(apThis);
    return apThis;
}
}   // namespace f4m_142936bf8

// @f4 0x142936ec0
namespace f4m_142936ec0 {
struct IMAGE_DATA_DIRECTORY_142936ec0
{
    uint32_t VirtualAddress;
    uint32_t Size;
};

struct IMAGE_NT_HEADERS64_142936ec0
{
    uint32_t Signature;
    uint8_t FileHeader[0x14];
    uint16_t Magic;
    uint8_t unk1a[0x84 - 0x1a];
    uint32_t NumberOfRvaAndSizes;
    IMAGE_DATA_DIRECTORY_142936ec0 DataDirectory[16];
};

struct IMAGE_DOS_HEADER_142936ec0
{
    uint16_t e_magic;
    uint8_t unk02[0x3c - 0x02];
    int32_t e_lfanew;
};

typedef void (__cdecl* _PVFV)(void);

extern "C" IMAGE_DOS_HEADER_142936ec0 __ImageBase;
extern "C" __declspec(dllimport) void __cdecl __set_app_type(int at);
extern "C" __declspec(dllimport) void* __stdcall EncodePointer(void* ptr);
extern "C" __declspec(dllimport) void __cdecl __setusermatherr(int (__cdecl* pf)(void*));
extern "C" __declspec(dllimport) int __cdecl _configthreadlocale(int flag);
extern "C" __declspec(dllimport) int _fmode;
extern "C" __declspec(dllimport) int _commode;

extern int DAT_1467347e8;       // managedapp
extern _PVFV* DAT_146736310;    // __onexitbegin
extern _PVFV* DAT_146736308;    // __onexitend
extern int DAT_146734d74;       // the image's _fmode setting
extern int DAT_146734d68;       // the image's _commode setting
extern int DAT_1438cc1a8;       // __defaultmatherr
extern int DAT_1438cc1ac;       // __globallocalestatus

void FUN_142937e40();           // _RTC_Initialize
void FUN_142937c84();           // _setargv
int __cdecl FUN_142937e34(void* pexcept);   // _matherr

static int check_managed_app()
{
    IMAGE_DOS_HEADER_142936ec0* pDOSHeader;
    IMAGE_NT_HEADERS64_142936ec0* pPEHeader;

    pDOSHeader = &__ImageBase;
    if (pDOSHeader->e_magic != 0x5A4D)
        return 0;

    pPEHeader = (IMAGE_NT_HEADERS64_142936ec0*)((uint8_t*)pDOSHeader + pDOSHeader->e_lfanew);
    if (pPEHeader->Signature != 0x00004550)
        return 0;

    if (pPEHeader->Magic != 0x20b)
        return 0;

    if (pPEHeader->NumberOfRvaAndSizes <= 14)
        return 0;

    return pPEHeader->DataDirectory[14].VirtualAddress != 0;
}

// src: reasoned name unknown; kept as the placeholder (the CRT's pre_c_init from crtexe.c)
int FUN_142936ec0()
{
    DAT_1467347e8 = check_managed_app();
    __set_app_type(2);
    DAT_146736310 = DAT_146736308 = (_PVFV*)EncodePointer((_PVFV*)(-1));
    _fmode = DAT_146734d74;
    _commode = DAT_146734d68;
    FUN_142937e40();
    FUN_142937c84();
    if (!DAT_1438cc1a8)
        __setusermatherr(FUN_142937e34);
    if (DAT_1438cc1ac == -1)
    {
        _configthreadlocale(-1);
    }
    return 0;
}
}   // namespace f4m_142936ec0
