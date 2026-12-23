// src/f4staging/f4blk_140270000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <stdexcept>
#include <stdlib.h>
#include <xmmintrin.h>

// @f4 0x1402740c0
namespace f4m_1402740c0 {
// Reference: FNV idvspline_ob1_variant.cpp; target red-black layout and wide-string payload cleanup.
extern void (*DAT_145b67280)(void*);
inline void FreeTreeMemory(void* p){if(DAT_145b67280)DAT_145b67280(p);else free(p);}
struct String {union {wchar_t buffer[8];wchar_t* pointer;};size_t size,capacity;};
struct EraseNode {EraseNode *_Left,*_Parent,*_Right;char _Color,_Isnil;unsigned short field1a;unsigned int field1c;};
template<class T> inline void SwapValue(T& a,T& b){T t=a;a=b;b=t;}
extern MemoryManager DAT_1438cc980;extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager*,int*);
struct EraseTree {typedef EraseNode* _Nodeptr;EraseNode* _Myhead;size_t _Mysize;
    enum
    {
        _Red,
        _Black
    };
    static char& _Color(_Nodeptr _Pnode)
    {
        return _Pnode->_Color;
    }
    static char& _Isnil(_Nodeptr _Pnode)
    {
        return _Pnode->_Isnil;
    }
    static _Nodeptr& _Left(_Nodeptr _Pnode)
    {
        return _Pnode->_Left;
    }
    static _Nodeptr& _Right(_Nodeptr _Pnode)
    {
        return _Pnode->_Right;
    }
    static _Nodeptr& _Parent(_Nodeptr _Pnode)
    {
        return _Pnode->_Parent;
    }
    static _Nodeptr _Min(_Nodeptr _Pnode)
    {
        while (!_Isnil(_Left(_Pnode)))
            _Pnode = _Left(_Pnode);
        return _Pnode;
    }
    static _Nodeptr _Max(_Nodeptr _Pnode)
    {
        while (!_Isnil(_Right(_Pnode)))
            _Pnode = _Right(_Pnode);
        return _Pnode;
    }
    _Nodeptr& _Root() const
    {
        return _Parent(_Myhead);
    }
    _Nodeptr& _Lmost() const
    {
        return _Left(_Myhead);
    }
    _Nodeptr& _Rmost() const
    {
        return _Right(_Myhead);
    }
struct const_iterator {_Nodeptr _Ptr;_Nodeptr _Mynode()const{return _Ptr;} void Increment(){if(!_Isnil(_Right(_Ptr)))_Ptr=_Min(_Right(_Ptr));else{EraseNode* p;while(!_Isnil(p=_Parent(_Ptr))&&_Ptr==_Right(p))_Ptr=p;_Ptr=p;}}};
struct iterator {_Nodeptr _Ptr;iterator(_Nodeptr p):_Ptr(p){}};
iterator _Make_iter(const_iterator where)const {return iterator(where._Ptr);}
void FUN_14025d1d0(_Nodeptr);void FUN_14025d440(_Nodeptr);
iterator FUN_1402740c0(const_iterator);
};
EraseTree::iterator EraseTree::FUN_1402740c0(const_iterator _Where)
{  // erase element at _Where



    if (_Isnil(_Where._Mynode()))

        std::_Xout_of_range("invalid map/set<T> iterator");

    _Nodeptr _Erasednode = _Where._Mynode();  // node to erase

    _Where.Increment();                       // save successor iterator for return



    _Nodeptr _Fixnode;        // the node to recolor as needed

    _Nodeptr _Fixnodeparent;  // parent of _Fixnode (which may be nil)

    _Nodeptr _Pnode = _Erasednode;



    if (_Isnil(_Left(_Pnode)))

        _Fixnode = _Right(_Pnode);  // must stitch up right subtree

    else if (_Isnil(_Right(_Pnode)))

        _Fixnode = _Left(_Pnode);  // must stitch up left subtree

    else

    {                               // two subtrees, must lift successor node to replace erased

        _Pnode = _Where._Mynode();  // _Pnode is successor node

        _Fixnode = _Right(_Pnode);  // _Fixnode is its only subtree

    }



    if (_Pnode == _Erasednode)

    {  // at most one subtree, relink it

        _Fixnodeparent = _Parent(_Erasednode);

        if (!_Isnil(_Fixnode))

            _Parent(_Fixnode) = _Fixnodeparent;  // link up



        if (_Root() == _Erasednode)

            _Root() = _Fixnode;  // link down from root

        else if (_Left(_Fixnodeparent) == _Erasednode)

            _Left(_Fixnodeparent) = _Fixnode;  // link down to left

        else

            _Right(_Fixnodeparent) = _Fixnode;  // link down to right



        if (_Lmost() == _Erasednode)

            _Lmost() = _Isnil(_Fixnode) ? _Fixnodeparent   // smallest is parent of erased node

                                        : _Min(_Fixnode);  // smallest in relinked subtree



        if (_Rmost() == _Erasednode)

            _Rmost() = _Isnil(_Fixnode) ? _Fixnodeparent   // largest is parent of erased node

                                        : _Max(_Fixnode);  // largest in relinked subtree

    }

    else

    {                                          // erased has two subtrees, _Pnode is successor to erased

        _Parent(_Left(_Erasednode)) = _Pnode;  // link left up

        _Left(_Pnode) = _Left(_Erasednode);    // link successor down



        if (_Pnode == _Right(_Erasednode))

            _Fixnodeparent = _Pnode;  // successor is next to erased

        else

        {                                      // successor further down, link in place of erased

            _Fixnodeparent = _Parent(_Pnode);  // parent is successor's

            if (!_Isnil(_Fixnode))

                _Parent(_Fixnode) = _Fixnodeparent;  // link fix up

            _Left(_Fixnodeparent) = _Fixnode;        // link fix down

            _Right(_Pnode) = _Right(_Erasednode);    // link successor down

            _Parent(_Right(_Erasednode)) = _Pnode;   // link right up

        }



        if (_Root() == _Erasednode)

            _Root() = _Pnode;  // link down from root

        else if (_Left(_Parent(_Erasednode)) == _Erasednode)

            _Left(_Parent(_Erasednode)) = _Pnode;  // link down to left

        else

            _Right(_Parent(_Erasednode)) = _Pnode;  // link down to right



        _Parent(_Pnode) = _Parent(_Erasednode);          // link successor up

        SwapValue(_Color(_Pnode), _Color(_Erasednode));  // recolor it

    }



    if (_Color(_Erasednode) == _Black)

    {  // erasing black link, must recolor/rebalance tree

        for (; _Fixnode != _Root() && _Color(_Fixnode) == _Black; _Fixnodeparent = _Parent(_Fixnode))

            if (_Fixnode == _Left(_Fixnodeparent))

            {  // fixup left subtree

                _Pnode = _Right(_Fixnodeparent);

                if (_Color(_Pnode) == _Red)

                {  // rotate red up from right subtree

                    _Color(_Pnode) = _Black;

                    _Color(_Fixnodeparent) = _Red;

                    FUN_14025d1d0(_Fixnodeparent);

                    _Pnode = _Right(_Fixnodeparent);

                }



                if (_Isnil(_Pnode))

                    _Fixnode = _Fixnodeparent;  // shouldn't happen

                else if (_Color(_Left(_Pnode)) == _Black && _Color(_Right(_Pnode)) == _Black)

                {  // redden right subtree with black children

                    _Color(_Pnode) = _Red;

                    _Fixnode = _Fixnodeparent;

                }

                else

                {  // must rearrange right subtree

                    if (_Color(_Right(_Pnode)) == _Black)

                    {  // rotate red up from left sub-subtree

                        _Color(_Left(_Pnode)) = _Black;

                        _Color(_Pnode) = _Red;

                        FUN_14025d440(_Pnode);

                        _Pnode = _Right(_Fixnodeparent);

                    }



                    _Color(_Pnode) = _Color(_Fixnodeparent);

                    _Color(_Fixnodeparent) = _Black;

                    _Color(_Right(_Pnode)) = _Black;

                    FUN_14025d1d0(_Fixnodeparent);

                    break;  // tree now recolored/rebalanced

                }

            }

            else

            {  // fixup right subtree

                _Pnode = _Left(_Fixnodeparent);

                if (_Color(_Pnode) == _Red)

                {  // rotate red up from left subtree

                    _Color(_Pnode) = _Black;

                    _Color(_Fixnodeparent) = _Red;

                    FUN_14025d440(_Fixnodeparent);

                    _Pnode = _Left(_Fixnodeparent);

                }

                if (_Isnil(_Pnode))

                    _Fixnode = _Fixnodeparent;  // shouldn't happen

                else if (_Color(_Right(_Pnode)) == _Black && _Color(_Left(_Pnode)) == _Black)

                {  // redden left subtree with black children

                    _Color(_Pnode) = _Red;

                    _Fixnode = _Fixnodeparent;

                }

                else

                {  // must rearrange left subtree

                    if (_Color(_Left(_Pnode)) == _Black)

                    {  // rotate red up from right sub-subtree

                        _Color(_Right(_Pnode)) = _Black;

                        _Color(_Pnode) = _Red;

                        FUN_14025d1d0(_Pnode);

                        _Pnode = _Left(_Fixnodeparent);

                    }



                    _Color(_Pnode) = _Color(_Fixnodeparent);

                    _Color(_Fixnodeparent) = _Black;

                    _Color(_Left(_Pnode)) = _Black;

                    FUN_14025d440(_Fixnodeparent);

                    break;  // tree now recolored/rebalanced

                }

            }



        _Color(_Fixnode) = _Black;  // ensure stopping node is black

    }



    if(DAT_1438cce00!=2)FUN_141b0f450(&DAT_1438cc980,&DAT_1438cce00);
    DAT_1438cc980.Deallocate(_Erasednode,false);

    if (0 < _Mysize)

        --_Mysize;



    return (_Make_iter(_Where));  // return successor iterator

}
}   // namespace f4m_1402740c0

// @f4 0x140274470
namespace f4m_140274470 {
struct PointerVector {
    void** first;
    void** last;
    void** end;
};

void FUN_140273720(PointerVector* vector, size_t count);

// Appends a copy of an element, handling a source that lies inside the vector.
void FUN_140274470(PointerVector* vector, void** value)
{
    if (value < vector->last && vector->first <= value) {
        size_t index = value - vector->first;
        if (vector->last == vector->end)
            FUN_140273720(vector, 1);
        void** slot = vector->last;
        if (slot)
            *slot = vector->first[index];
    } else {
        if (vector->last == vector->end)
            FUN_140273720(vector, 1);
        void** slot = vector->last;
        if (slot)
            *slot = *value;
    }
    ++vector->last;
}
}   // namespace f4m_140274470

// @f4 0x1402745e0
namespace f4m_1402745e0 {
// src: reasoned (Shared/NVFlex/utility.cpp): out = A * B for a 3-column matrix A (three SSE columns) and four SSE
// columns of B, each output column the combination of A's columns by B's x, y and z.

void FUN_1402745e0(const __m128* a, const __m128* b, __m128* out)
{
    const __m128 a0 = a[0], a1 = a[1], a2 = a[2];
    const __m128 b0 = b[0], b1 = b[1], b2 = b[2], b3 = b[3];
    out[0] = _mm_add_ps(_mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(b0, b0, 0x00), a0), _mm_mul_ps(_mm_shuffle_ps(b0, b0, 0x55), a1)), _mm_mul_ps(_mm_shuffle_ps(b0, b0, 0xaa), a2));
    out[1] = _mm_add_ps(_mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(b1, b1, 0x00), a0), _mm_mul_ps(_mm_shuffle_ps(b1, b1, 0x55), a1)), _mm_mul_ps(_mm_shuffle_ps(b1, b1, 0xaa), a2));
    out[2] = _mm_add_ps(_mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(b2, b2, 0x00), a0), _mm_mul_ps(_mm_shuffle_ps(b2, b2, 0x55), a1)), _mm_mul_ps(_mm_shuffle_ps(b2, b2, 0xaa), a2));
    out[3] = _mm_add_ps(_mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(b3, b3, 0x00), a0), _mm_mul_ps(_mm_shuffle_ps(b3, b3, 0x55), a1)), _mm_mul_ps(_mm_shuffle_ps(b3, b3, 0xaa), a2));
}
}   // namespace f4m_1402745e0

// @f4 0x1402746e0
namespace f4m_1402746e0 {
extern void* DAT_1458cd0a0;

void FUN_14000eea0(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1402746e0(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_14000eea0(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1402746e0

// @f4 0x140274730
namespace f4m_140274730 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140274730(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140274730

// @f4 0x140274780
namespace f4m_140274780 {
extern "C" __declspec(dllimport) int __cdecl printf(const char*, ...);
extern const char DAT_142c68198[];

void FUN_140274780()
{
    printf(DAT_142c68198);
}
}   // namespace f4m_140274780

// @f4 0x1402747a0
namespace f4m_1402747a0 {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3() {}
  NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
  NiPoint3(const NiPoint3 &r) : x(r.x), y(r.y), z(r.z) {}
};

template <class T> inline T Min(T a, T b) { return !(a >= b) ? a : b; }
template <class T> inline T Max(T a, T b) { return a > b ? a : b; }

namespace NVFlex {
void expandPredictedAabb(NiPoint3 &lower, NiPoint3 &upper, float pad, const NiPoint3 &pos, const NiPoint3 &vel,
                         float dt);

// src: PC_PDB_2019 0x1402747a0
void expandPredictedAabb(NiPoint3 &lower, NiPoint3 &upper, float pad, const NiPoint3 &pos, const NiPoint3 &vel,
                         float dt) {
  NiPoint3 hi = pos;
  NiPoint3 lo = pos;
  hi.x += vel.x > 0.0f ? vel.x * dt + pad : pad;
  hi.y += vel.y > 0.0f ? vel.y * dt + pad : pad;
  hi.z += vel.z > 0.0f ? vel.z * dt + pad : pad;
  lo.x += !(vel.x >= 0.0f) ? vel.x * dt - pad : -pad;
  lo.y += !(vel.y >= 0.0f) ? vel.y * dt - pad : -pad;
  lo.z += !(vel.z >= 0.0f) ? vel.z * dt - pad : -pad;
  float lx = Min(lower.x, lo.x);
  float ly = Min(lower.y, lo.y);
  float lz = Min(lower.z, lo.z);
  lower.x = lx;
  lower.y = ly;
  lower.z = lz;
  float ux = Max(upper.x, hi.x);
  float uy = Max(upper.y, hi.y);
  float uz = Max(upper.z, hi.z);
  upper.x = ux;
  upper.y = uy;
  upper.z = uz;
}
} // namespace NVFlex
}   // namespace f4m_1402747a0

// @f4 0x140274b10
namespace f4m_140274b10 {
extern "C" void* FUN_1403b49a0(void* self);
extern "C" void* DAT_145aa4388;

extern "C" void* FUN_140274b10()
{
    void* global = DAT_145aa4388;
    if (global == nullptr) {
        return nullptr;
    }
    void* cell = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(global) + 0xB8);
    if (cell == nullptr) {
        return nullptr;
    }
    void* world = FUN_1403b49a0(cell);
    if (world == nullptr) {
        return nullptr;
    }
    return *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(world) + 0x60);
}
}   // namespace f4m_140274b10
