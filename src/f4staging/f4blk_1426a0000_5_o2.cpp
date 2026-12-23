// src/f4staging/f4blk_1426a0000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <memory>

// @f4 0x1426a5130
namespace f4m_1426a5130 {
void FUN_1426a5150(void* apA, void* apB, void* apC, int aiD, void* apE);

void FUN_1426a5130(void* apA, void* apB, void* apC)
{
	FUN_1426a5150(apA, apB, apC, 0, 0);
}
}   // namespace f4m_1426a5130

// @f4 0x1426a5150
namespace f4m_1426a5150 {
// src: reasoned 0x1426a5150
struct E48 { char b[0x30]; };
void FUN_14263b140(E48* dst, E48* src);
void FUN_1426a5150(E48* first, E48* mid, E48* last)
{
    long long shift = mid - first;
    long long count = last - first;
    for (long long f = shift; f != 0;) {
        long long t = count % f;
        count = f;
        f = t;
    }
    if (count < last - first && 0 < count) {
        for (; 0 < count; --count) {
            E48* hole = first + count;
            E48* next = hole;
            E48* next1 = hole + shift == last ? first : hole + shift;
            do {
                FUN_14263b140(next, next1);
                next = next1;
                long long rem = last - next1;
                next1 = shift < rem ? next1 + shift : first + (shift - rem);
            } while (next1 != hole);
        }
    }
}
}   // namespace f4m_1426a5150

// @f4 0x1426a5290
namespace f4m_1426a5290 {
void FUN_1426a52b0(void* apA, void* apB, void* apC, int aiD, void* apE);

void FUN_1426a5290(void* apA, void* apB, void* apC)
{
	FUN_1426a52b0(apA, apB, apC, 0, 0);
}
}   // namespace f4m_1426a5290

// @f4 0x1426a52b0
namespace f4m_1426a52b0 {
// Element type of the rotated range: bnet::_impl::FixedString<64,1,1,bnet::_impl::StdAllocator<char>>
// (a std::vector<char> followed by the inline character buffer).  // src: PDB 1.10.155
struct FixedString64
{
    char *m_bufferBegin;
    char *m_bufferEnd;
    char *m_bufferCapacity;
    unsigned __int64 m_length;
    char m_buffer[64];
};

// Swaps the two strings.  // src: PDB 1.10.155
void FUN_1426a8480(FixedString64 *left, FixedString64 *right);

// Rotates [_First, _Last) so that _Mid becomes the first element, by following
// the cycles of the shift, one cycle per divisor of the range length.
// src: PDB 1.10.155 std::_Rotate<FixedString<64,1,1,StdAllocator<char>>*>
void FUN_1426a52b0(FixedString64 *_First, FixedString64 *_Mid, FixedString64 *_Last,
                   __int64 *_Count, FixedString64 *_Temp)
{
    __int64 midMinusFirst = _Mid - _First;
    __int64 lastMinusFirst = _Last - _First;

    // Greatest common divisor of the range length and the shift:
    // the number of independent cycles.
    __int64 left = lastMinusFirst;
    __int64 right = midMinusFirst;
    while (right != 0)
    {
        __int64 remainder = left % right;
        left = right;
        right = remainder;
    }
    __int64 cycleCount = left;

    if (cycleCount < lastMinusFirst && cycleCount > 0)
    {
        for (; cycleCount > 0; --cycleCount)
        {
            FixedString64 *cycleStart = _First + cycleCount;
            FixedString64 *next = cycleStart;
            FixedString64 *to = next + midMinusFirst;
            if (to == _Last)
                to = _First;
            for (;;)
            {
                FUN_1426a8480(next, to);
                next = to;
                __int64 remaining = _Last - to;
                if (midMinusFirst < remaining)
                    to = to + midMinusFirst;
                else
                    to = _First + (midMinusFirst - remaining);
                if (to == cycleStart)
                    break;
            }
        }
    }
}
}   // namespace f4m_1426a52b0

// @f4 0x1426a53f0
namespace f4m_1426a53f0 {
void FUN_1426a5410(void* apA, void* apB, void* apC, int aiD, void* apE);

void FUN_1426a53f0(void* apA, void* apB, void* apC)
{
	FUN_1426a5410(apA, apB, apC, 0, 0);
}
}   // namespace f4m_1426a53f0

// @f4 0x1426a5410
namespace f4m_1426a5410 {
// src: reasoned 0x1426a5410
struct E160 { char b[0xa0]; };
void FUN_1426a85d0(E160* dst, E160* src);
void FUN_1426a5410(E160* first, E160* mid, E160* last)
{
    long long shift = mid - first;
    long long count = last - first;
    for (long long f = shift; f != 0;) {
        long long t = count % f;
        count = f;
        f = t;
    }
    if (count < last - first && 0 < count) {
        for (; 0 < count; --count) {
            E160* hole = first + count;
            E160* next = hole;
            E160* next1 = hole + shift == last ? first : hole + shift;
            do {
                FUN_1426a85d0(next, next1);
                next = next1;
                long long rem = last - next1;
                next1 = shift < rem ? next1 + shift : first + (shift - rem);
            } while (next1 != hole);
        }
    }
}
}   // namespace f4m_1426a5410

// @f4 0x1426a5550
namespace f4m_1426a5550 {
void FUN_1426a5570(void* apA, void* apB, void* apC, int aiD, void* apE);

void FUN_1426a5550(void* apA, void* apB, void* apC)
{
	FUN_1426a5570(apA, apB, apC, 0, 0);
}
}   // namespace f4m_1426a5550

// @f4 0x1426a5570
namespace f4m_1426a5570 {
struct Elem_1426a5570 {
    uint8_t bytes[0x4f0];
};

extern void FUN_1426a8730(Elem_1426a5570* a, Elem_1426a5570* b);

// src: reasoned name (std::_Rotate random-access cycle swap for 0x4f0-byte elements)
void RotateCycle_1426a5570(Elem_1426a5570* first, Elem_1426a5570* mid, Elem_1426a5570* last, ptrdiff_t*, Elem_1426a5570*) {
    ptrdiff_t shift = mid - first;
    ptrdiff_t count = last - first;

    for (ptrdiff_t factor = shift; factor != 0; ) {
        ptrdiff_t tmp = count % factor;
        count = factor;
        factor = tmp;
    }

    if (count < last - first) {
        for (; 0 < count; --count) {
            Elem_1426a5570* hole = first + count;
            Elem_1426a5570* next = hole;
            Elem_1426a5570* next1 = next + shift == last ? first : next + shift;
            do {
                FUN_1426a8730(next, next1);
                next = next1;
                next1 = shift < last - next1 ? next1 + shift : first + (shift - (last - next1));
            } while (next1 != hole);
        }
    }
}
}   // namespace f4m_1426a5570

// @f4 0x1426a56b0
namespace f4m_1426a56b0 {
void FUN_1426a56d0(void* apA, void* apB, void* apC, int aiD, void* apE);

void FUN_1426a56b0(void* apA, void* apB, void* apC)
{
	FUN_1426a56d0(apA, apB, apC, 0, 0);
}
}   // namespace f4m_1426a56b0

// @f4 0x1426a56d0
namespace f4m_1426a56d0 {
struct Elem_1426a56d0 {
    uint8_t bytes[0x178];
};

extern void FUN_1426a8880(Elem_1426a56d0* a, Elem_1426a56d0* b);

// src: reasoned name (std::_Rotate random-access cycle swap for 0x178-byte elements)
void RotateCycle_1426a56d0(Elem_1426a56d0* first, Elem_1426a56d0* mid, Elem_1426a56d0* last, ptrdiff_t*, Elem_1426a56d0*) {
    ptrdiff_t shift = mid - first;
    ptrdiff_t count = last - first;

    for (ptrdiff_t factor = shift; factor != 0; ) {
        ptrdiff_t tmp = count % factor;
        count = factor;
        factor = tmp;
    }

    if (count < last - first) {
        for (; 0 < count; --count) {
            Elem_1426a56d0* hole = first + count;
            Elem_1426a56d0* next = hole;
            Elem_1426a56d0* next1 = next + shift == last ? first : next + shift;
            do {
                FUN_1426a8880(next, next1);
                next = next1;
                next1 = shift < last - next1 ? next1 + shift : first + (shift - (last - next1));
            } while (next1 != hole);
        }
    }
}
}   // namespace f4m_1426a56d0

// @f4 0x1426a5810
namespace f4m_1426a5810 {
void FUN_1426a5830(void* apA, void* apB, void* apC, int aiD, void* apE);

void FUN_1426a5810(void* apA, void* apB, void* apC)
{
	FUN_1426a5830(apA, apB, apC, 0, 0);
}
}   // namespace f4m_1426a5810

// @f4 0x1426a5830
namespace f4m_1426a5830 {
struct Elem_1426a5830 {
    uint8_t bytes[0x1c0];
};

extern void FUN_1426a89e0(Elem_1426a5830* a, Elem_1426a5830* b);

// src: reasoned name (std::_Rotate random-access cycle swap for 0x1c0-byte elements)
void RotateCycle_1426a5830(Elem_1426a5830* first, Elem_1426a5830* mid, Elem_1426a5830* last, ptrdiff_t*, Elem_1426a5830*) {
    ptrdiff_t shift = mid - first;
    ptrdiff_t count = last - first;

    for (ptrdiff_t factor = shift; factor != 0; ) {
        ptrdiff_t tmp = count % factor;
        count = factor;
        factor = tmp;
    }

    if (count < last - first) {
        for (; 0 < count; --count) {
            Elem_1426a5830* hole = first + count;
            Elem_1426a5830* next = hole;
            Elem_1426a5830* next1 = next + shift == last ? first : next + shift;
            do {
                FUN_1426a89e0(next, next1);
                next = next1;
                next1 = shift < last - next1 ? next1 + shift : first + (shift - (last - next1));
            } while (next1 != hole);
        }
    }
}
}   // namespace f4m_1426a5830

// @f4 0x1426a5970
namespace f4m_1426a5970 {
void FUN_1426a5990(void* apA, void* apB, void* apC, int aiD, void* apE);

void FUN_1426a5970(void* apA, void* apB, void* apC)
{
	FUN_1426a5990(apA, apB, apC, 0, 0);
}
}   // namespace f4m_1426a5970

// @f4 0x1426a5990
namespace f4m_1426a5990 {
struct Elem_1426a5990 {
    uint8_t bytes[0x710];
};

extern void FUN_1426a8ac0(Elem_1426a5990* a, Elem_1426a5990* b);

// src: reasoned name (std::_Rotate random-access cycle swap for 0x710-byte elements)
void RotateCycle_1426a5990(Elem_1426a5990* first, Elem_1426a5990* mid, Elem_1426a5990* last, ptrdiff_t*, Elem_1426a5990*) {
    ptrdiff_t shift = mid - first;
    ptrdiff_t count = last - first;

    for (ptrdiff_t factor = shift; factor != 0; ) {
        ptrdiff_t tmp = count % factor;
        count = factor;
        factor = tmp;
    }

    if (count < last - first) {
        for (; 0 < count; --count) {
            Elem_1426a5990* hole = first + count;
            Elem_1426a5990* next = hole;
            Elem_1426a5990* next1 = next + shift == last ? first : next + shift;
            do {
                FUN_1426a8ac0(next, next1);
                next = next1;
                next1 = shift < last - next1 ? next1 + shift : first + (shift - (last - next1));
            } while (next1 != hole);
        }
    }
}
}   // namespace f4m_1426a5990

// @f4 0x1426a5ad0
namespace f4m_1426a5ad0 {
void FUN_1426a5af0(void* apA, void* apB, void* apC, int aiD, void* apE);

void FUN_1426a5ad0(void* apA, void* apB, void* apC)
{
	FUN_1426a5af0(apA, apB, apC, 0, 0);
}
}   // namespace f4m_1426a5ad0

// @f4 0x1426a5d50
namespace f4m_1426a5d50 {
struct CopiedRecord;
typedef std::_Wrap_alloc<std::allocator<CopiedRecord> > RecordAllocator;
extern CopiedRecord *FUN_1426a6270(const CopiedRecord *first,
    const CopiedRecord *last, CopiedRecord *destination,
    RecordAllocator &allocator, std::_Nonscalar_ptr_iterator_tag tag);
class UninitializedRangeCopier {
public:
  CopiedRecord *FUN_1426a5d50(const CopiedRecord *first,
      const CopiedRecord *last, CopiedRecord *destination);
};
// src: reasoned allocator-aware non-scalar range-copy dispatch.
CopiedRecord *UninitializedRangeCopier::FUN_1426a5d50(
    const CopiedRecord *first, const CopiedRecord *last,
    CopiedRecord *destination) {
  RecordAllocator allocator;
  std::_Nonscalar_ptr_iterator_tag tag;
  return FUN_1426a6270(first, last, destination, allocator,
                     tag);
}
}   // namespace f4m_1426a5d50

// @f4 0x1426a5d80
namespace f4m_1426a5d80 {
// An element iterator passed by value (one pointer).
struct ElementIterator
{
	const void* m_ptr;
};

// The tag that picks the non-scalar form of the copy.
struct NonscalarTag
{
};

// The stateless allocator wrapper, passed by reference.
struct ElementAllocator
{
	ElementAllocator() {}
	ElementAllocator(const ElementAllocator&) {}
};

void* FUN_1426a62e0(ElementIterator a_first, ElementIterator a_last, void* a_dest, ElementAllocator& a_allocator, NonscalarTag a_tag);

inline NonscalarTag PtrCat(ElementIterator&, void*&)
{
	NonscalarTag tag;
	return tag;
}

inline void* UninitializedCopy(ElementIterator a_first, ElementIterator a_last, void* a_dest, ElementAllocator& a_allocator)
{
	return FUN_1426a62e0(a_first, a_last, a_dest, a_allocator, PtrCat(a_first, a_dest));
}

// A vector with a stateless allocator.
struct ElementVectora5d80
{
	ElementAllocator GetAllocator() const { return ElementAllocator(); }

	void* FUN_1426a5d80(ElementIterator a_first, ElementIterator a_last, void* a_dest);
};

// Copies [first, last) into raw storage at dest with the vector's allocator: the uninitialised copy, non-scalar form.
void* ElementVectora5d80::FUN_1426a5d80(ElementIterator a_first, ElementIterator a_last, void* a_dest)
{
	ElementAllocator allocator(GetAllocator());
	return UninitializedCopy(a_first, a_last, a_dest, allocator);
}
}   // namespace f4m_1426a5d80

// @f4 0x1426a5dc0
namespace f4m_1426a5dc0 {
// An element iterator passed by value (one pointer).
struct ElementIterator
{
	const void* m_ptr;
};

// The tag that picks the non-scalar form of the copy.
struct NonscalarTag
{
};

// The stateless allocator wrapper, passed by reference.
struct ElementAllocator
{
	ElementAllocator() {}
	ElementAllocator(const ElementAllocator&) {}
};

void* FUN_1426a6360(ElementIterator a_first, ElementIterator a_last, void* a_dest, ElementAllocator& a_allocator, NonscalarTag a_tag);

inline NonscalarTag PtrCat(ElementIterator&, void*&)
{
	NonscalarTag tag;
	return tag;
}

inline void* UninitializedCopy(ElementIterator a_first, ElementIterator a_last, void* a_dest, ElementAllocator& a_allocator)
{
	return FUN_1426a6360(a_first, a_last, a_dest, a_allocator, PtrCat(a_first, a_dest));
}

// A vector with a stateless allocator.
struct ElementVectora5dc0
{
	ElementAllocator GetAllocator() const { return ElementAllocator(); }

	void* FUN_1426a5dc0(ElementIterator a_first, ElementIterator a_last, void* a_dest);
};

// Copies [first, last) into raw storage at dest with the vector's allocator: the uninitialised copy, non-scalar form.
void* ElementVectora5dc0::FUN_1426a5dc0(ElementIterator a_first, ElementIterator a_last, void* a_dest)
{
	ElementAllocator allocator(GetAllocator());
	return UninitializedCopy(a_first, a_last, a_dest, allocator);
}
}   // namespace f4m_1426a5dc0

// @f4 0x1426a5e00
namespace f4m_1426a5e00 {
// An element iterator passed by value (one pointer).
struct ElementIterator
{
	const void* m_ptr;
};

// The tag that picks the non-scalar form of the copy.
struct NonscalarTag
{
};

// The stateless allocator wrapper, passed by reference.
struct ElementAllocator
{
	ElementAllocator() {}
	ElementAllocator(const ElementAllocator&) {}
};

void* FUN_1426a63e0(ElementIterator a_first, ElementIterator a_last, void* a_dest, ElementAllocator& a_allocator, NonscalarTag a_tag);

inline NonscalarTag PtrCat(ElementIterator&, void*&)
{
	NonscalarTag tag;
	return tag;
}

inline void* UninitializedCopy(ElementIterator a_first, ElementIterator a_last, void* a_dest, ElementAllocator& a_allocator)
{
	return FUN_1426a63e0(a_first, a_last, a_dest, a_allocator, PtrCat(a_first, a_dest));
}

// A vector with a stateless allocator.
struct ElementVectora5e00
{
	ElementAllocator GetAllocator() const { return ElementAllocator(); }

	void* FUN_1426a5e00(ElementIterator a_first, ElementIterator a_last, void* a_dest);
};

// Copies [first, last) into raw storage at dest with the vector's allocator: the uninitialised copy, non-scalar form.
void* ElementVectora5e00::FUN_1426a5e00(ElementIterator a_first, ElementIterator a_last, void* a_dest)
{
	ElementAllocator allocator(GetAllocator());
	return UninitializedCopy(a_first, a_last, a_dest, allocator);
}
}   // namespace f4m_1426a5e00

// @f4 0x1426a5e40
namespace f4m_1426a5e40 {
// An element iterator passed by value (one pointer).
struct ElementIterator
{
	const void* m_ptr;
};

// The tag that picks the non-scalar form of the copy.
struct NonscalarTag
{
};

// The stateless allocator wrapper, passed by reference.
struct ElementAllocator
{
	ElementAllocator() {}
	ElementAllocator(const ElementAllocator&) {}
};

void* FUN_1426a6460(ElementIterator a_first, ElementIterator a_last, void* a_dest, ElementAllocator& a_allocator, NonscalarTag a_tag);

inline NonscalarTag PtrCat(ElementIterator&, void*&)
{
	NonscalarTag tag;
	return tag;
}

inline void* UninitializedCopy(ElementIterator a_first, ElementIterator a_last, void* a_dest, ElementAllocator& a_allocator)
{
	return FUN_1426a6460(a_first, a_last, a_dest, a_allocator, PtrCat(a_first, a_dest));
}

// A vector with a stateless allocator.
struct ElementVectora5e40
{
	ElementAllocator GetAllocator() const { return ElementAllocator(); }

	void* FUN_1426a5e40(ElementIterator a_first, ElementIterator a_last, void* a_dest);
};

// Copies [first, last) into raw storage at dest with the vector's allocator: the uninitialised copy, non-scalar form.
void* ElementVectora5e40::FUN_1426a5e40(ElementIterator a_first, ElementIterator a_last, void* a_dest)
{
	ElementAllocator allocator(GetAllocator());
	return UninitializedCopy(a_first, a_last, a_dest, allocator);
}
}   // namespace f4m_1426a5e40

// @f4 0x1426a5e80
namespace f4m_1426a5e80 {
// An element iterator passed by value (one pointer).
struct ElementIterator
{
	const void* m_ptr;
};

// The tag that picks the non-scalar form of the copy.
struct NonscalarTag
{
};

// The stateless allocator wrapper, passed by reference.
struct ElementAllocator
{
	ElementAllocator() {}
	ElementAllocator(const ElementAllocator&) {}
};

void* FUN_1426a6500(ElementIterator a_first, ElementIterator a_last, void* a_dest, ElementAllocator& a_allocator, NonscalarTag a_tag);

inline NonscalarTag PtrCat(ElementIterator&, void*&)
{
	NonscalarTag tag;
	return tag;
}

inline void* UninitializedCopy(ElementIterator a_first, ElementIterator a_last, void* a_dest, ElementAllocator& a_allocator)
{
	return FUN_1426a6500(a_first, a_last, a_dest, a_allocator, PtrCat(a_first, a_dest));
}

// A vector with a stateless allocator.
struct ElementVectora5e80
{
	ElementAllocator GetAllocator() const { return ElementAllocator(); }

	void* FUN_1426a5e80(ElementIterator a_first, ElementIterator a_last, void* a_dest);
};

// Copies [first, last) into raw storage at dest with the vector's allocator: the uninitialised copy, non-scalar form.
void* ElementVectora5e80::FUN_1426a5e80(ElementIterator a_first, ElementIterator a_last, void* a_dest)
{
	ElementAllocator allocator(GetAllocator());
	return UninitializedCopy(a_first, a_last, a_dest, allocator);
}
}   // namespace f4m_1426a5e80

// @f4 0x1426a5ec0
namespace f4m_1426a5ec0 {
// An element iterator passed by value (one pointer).
struct ElementIterator
{
	const void* m_ptr;
};

// The tag that picks the non-scalar form of the copy.
struct NonscalarTag
{
};

// The stateless allocator wrapper, passed by reference.
struct ElementAllocator
{
	ElementAllocator() {}
	ElementAllocator(const ElementAllocator&) {}
};

void* FUN_1426a65c0(ElementIterator a_first, ElementIterator a_last, void* a_dest, ElementAllocator& a_allocator, NonscalarTag a_tag);

inline NonscalarTag PtrCat(ElementIterator&, void*&)
{
	NonscalarTag tag;
	return tag;
}

inline void* UninitializedCopy(ElementIterator a_first, ElementIterator a_last, void* a_dest, ElementAllocator& a_allocator)
{
	return FUN_1426a65c0(a_first, a_last, a_dest, a_allocator, PtrCat(a_first, a_dest));
}

// A vector with a stateless allocator.
struct ElementVectora5ec0
{
	ElementAllocator GetAllocator() const { return ElementAllocator(); }

	void* FUN_1426a5ec0(ElementIterator a_first, ElementIterator a_last, void* a_dest);
};

// Copies [first, last) into raw storage at dest with the vector's allocator: the uninitialised copy, non-scalar form.
void* ElementVectora5ec0::FUN_1426a5ec0(ElementIterator a_first, ElementIterator a_last, void* a_dest)
{
	ElementAllocator allocator(GetAllocator());
	return UninitializedCopy(a_first, a_last, a_dest, allocator);
}
}   // namespace f4m_1426a5ec0

// @f4 0x1426a5f00
namespace f4m_1426a5f00 {
// An element iterator passed by value (one pointer).
struct ElementIterator
{
	const void* m_ptr;
};

// The tag that picks the non-scalar form of the copy.
struct NonscalarTag
{
};

// The stateless allocator wrapper, passed by reference.
struct ElementAllocator
{
	ElementAllocator() {}
	ElementAllocator(const ElementAllocator&) {}
};

void* FUN_1426a6650(ElementIterator a_first, ElementIterator a_last, void* a_dest, ElementAllocator& a_allocator, NonscalarTag a_tag);

inline NonscalarTag PtrCat(ElementIterator&, void*&)
{
	NonscalarTag tag;
	return tag;
}

inline void* UninitializedCopy(ElementIterator a_first, ElementIterator a_last, void* a_dest, ElementAllocator& a_allocator)
{
	return FUN_1426a6650(a_first, a_last, a_dest, a_allocator, PtrCat(a_first, a_dest));
}

// A vector with a stateless allocator.
struct ElementVectora5f00
{
	ElementAllocator GetAllocator() const { return ElementAllocator(); }

	void* FUN_1426a5f00(ElementIterator a_first, ElementIterator a_last, void* a_dest);
};

// Copies [first, last) into raw storage at dest with the vector's allocator: the uninitialised copy, non-scalar form.
void* ElementVectora5f00::FUN_1426a5f00(ElementIterator a_first, ElementIterator a_last, void* a_dest)
{
	ElementAllocator allocator(GetAllocator());
	return UninitializedCopy(a_first, a_last, a_dest, allocator);
}
}   // namespace f4m_1426a5f00

// @f4 0x1426a5f40
namespace f4m_1426a5f40 {
// An element iterator passed by value (one pointer).
struct ElementIterator
{
	const void* m_ptr;
};

// The tag that picks the non-scalar form of the copy.
struct NonscalarTag
{
};

// The stateless allocator wrapper, passed by reference.
struct ElementAllocator
{
	ElementAllocator() {}
	ElementAllocator(const ElementAllocator&) {}
};

void* FUN_1426a66c0(ElementIterator a_first, ElementIterator a_last, void* a_dest, ElementAllocator& a_allocator, NonscalarTag a_tag);

inline NonscalarTag PtrCat(ElementIterator&, void*&)
{
	NonscalarTag tag;
	return tag;
}

inline void* UninitializedCopy(ElementIterator a_first, ElementIterator a_last, void* a_dest, ElementAllocator& a_allocator)
{
	return FUN_1426a66c0(a_first, a_last, a_dest, a_allocator, PtrCat(a_first, a_dest));
}

// A vector with a stateless allocator.
struct ElementVectora5f40
{
	ElementAllocator GetAllocator() const { return ElementAllocator(); }

	void* FUN_1426a5f40(ElementIterator a_first, ElementIterator a_last, void* a_dest);
};

// Copies [first, last) into raw storage at dest with the vector's allocator: the uninitialised copy, non-scalar form.
void* ElementVectora5f40::FUN_1426a5f40(ElementIterator a_first, ElementIterator a_last, void* a_dest)
{
	ElementAllocator allocator(GetAllocator());
	return UninitializedCopy(a_first, a_last, a_dest, allocator);
}
}   // namespace f4m_1426a5f40

// @f4 0x1426a5f80
namespace f4m_1426a5f80 {
// An element iterator passed by value (one pointer).
struct ElementIterator
{
	const void* m_ptr;
};

// The tag that picks the non-scalar form of the copy.
struct NonscalarTag
{
};

// The stateless allocator wrapper, passed by reference.
struct ElementAllocator
{
	ElementAllocator() {}
	ElementAllocator(const ElementAllocator&) {}
};

void* FUN_1426a6730(ElementIterator a_first, ElementIterator a_last, void* a_dest, ElementAllocator& a_allocator, NonscalarTag a_tag);

inline NonscalarTag PtrCat(ElementIterator&, void*&)
{
	NonscalarTag tag;
	return tag;
}

inline void* UninitializedCopy(ElementIterator a_first, ElementIterator a_last, void* a_dest, ElementAllocator& a_allocator)
{
	return FUN_1426a6730(a_first, a_last, a_dest, a_allocator, PtrCat(a_first, a_dest));
}

// A vector with a stateless allocator.
struct ElementVectora5f80
{
	ElementAllocator GetAllocator() const { return ElementAllocator(); }

	void* FUN_1426a5f80(ElementIterator a_first, ElementIterator a_last, void* a_dest);
};

// Copies [first, last) into raw storage at dest with the vector's allocator: the uninitialised copy, non-scalar form.
void* ElementVectora5f80::FUN_1426a5f80(ElementIterator a_first, ElementIterator a_last, void* a_dest)
{
	ElementAllocator allocator(GetAllocator());
	return UninitializedCopy(a_first, a_last, a_dest, allocator);
}
}   // namespace f4m_1426a5f80

// @f4 0x1426a5fc0
namespace f4m_1426a5fc0 {
struct Tag
{
};
void FUN_1426a6770(void* apA, void* apB, void* apC, Tag* apD, void* apE, Tag aTag);

void FUN_1426a5fc0(void* apThis, void* apA, void* apB, void* apC)
{
	Tag kTag;
	FUN_1426a6770(apA, apB, apC, &kTag, 0, kTag);
}
}   // namespace f4m_1426a5fc0
