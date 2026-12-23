// src/f4staging/f4blk_142c00000_b_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142c0bf10
namespace f4m_142c0bf10 {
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
    void FUN_142c0bf10();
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

void _Fac_tidy_reg_t::FUN_142c0bf10()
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
}   // namespace f4m_142c0bf10
