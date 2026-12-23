// src/f4staging/f4blk_1418f0000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <cstdint>

// @f4 0x1418f8530
namespace f4m_1418f8530 {
// src: PDB 1.10.155
struct hknpMotion
{
    hkVector4f m_centerOfMassAndMassFactor;     // 0x00
    hkQuaternionf m_orientation;                // 0x10
    unsigned __int64 m_inverseInertia[4];       // 0x20
    hkVector4f m_linearVelocity;                // 0x40
    hkVector4f m_angularVelocity;               // 0x50
    hkVector4f m_previousStepLinearVelocity;    // 0x60
    hkVector4f m_previousStepAngularVelocity;   // 0x70
};

// src: PDB 1.10.155
struct hkpVelocityAccumulator2
{
    unsigned char m_type;                       // 0x00
    unsigned char m_context;                    // 0x01
    unsigned int m_deactivationClass;           // 0x04
    float m_gravityFactor;                      // 0x08
    char m_padding[4];                          // 0x0c
    hkVector4f m_linearVel;                     // 0x10
    hkVector4f m_angularVel;                    // 0x20
    hkVector4f m_invMasses;                     // 0x30
    hkVector4f m_scratch0;                      // 0x40
    hkVector4f m_scratch1;                      // 0x50
    hkVector4f m_scratch2;                      // 0x60
    hkVector4f m_scratch3;                      // 0x70
    hkQuaternionf m_coreQworld;                 // 0x80
    hkVector4f m_prevIntegrationLinearVelocity; // 0x90
    hkVector4f m_prevIntegrationAngularVelocity;// 0xa0
};

// hkRotationf::set
extern void FUN_1416a3850(hkRotationf* rotationOut, const hkQuaternionf& quaternionIn);

namespace
{

// src: PC_PDB_2019 0x1418f8530
void _initVelocityAccumulator(const hknpMotion* __restrict motion, hkpVelocityAccumulator2* velAccum)
{
    hkVector4f linVel = motion->m_linearVelocity;
    hkVector4f angVel = motion->m_angularVelocity;
    velAccum->m_linearVel = linVel;
    velAccum->m_angularVel = angVel;

    __m128 packedInertia = _mm_castpd_ps(_mm_load_sd((const double*)&motion->m_inverseInertia[0]));
    velAccum->m_invMasses.m_quad = _mm_castsi128_ps(_mm_unpacklo_epi16(_mm_setzero_si128(), _mm_castps_si128(packedInertia)));

    __m128i signBit = _mm_insert_epi16(_mm_setzero_si128(), 0x8000, 1);
    __m128 conjugate = _mm_castsi128_ps(_mm_shuffle_epi32(signBit, 0x40));

    hkQuaternionf motionQworld;
    motionQworld.m_vec.m_quad = _mm_xor_ps(conjugate, motion->m_orientation.m_vec.m_quad);

    hkRotationf motionRworld;
    FUN_1416a3850(&motionRworld, motionQworld);

    velAccum->m_scratch0 = motionRworld.getColumn<0>();
    velAccum->m_scratch1 = motionRworld.getColumn<1>();
    velAccum->m_scratch2 = motionRworld.getColumn<2>();
    velAccum->m_scratch3 = motion->m_centerOfMassAndMassFactor;
    velAccum->m_coreQworld = motionQworld;
    velAccum->m_prevIntegrationLinearVelocity = motion->m_previousStepLinearVelocity;
    velAccum->m_prevIntegrationAngularVelocity = motion->m_previousStepAngularVelocity;
}

} // namespace
}   // namespace f4m_1418f8530

// @f4 0x1418f85f0
namespace f4m_1418f85f0 {
// src: PC_PDB_2019 0x1418f85f0

struct Elem_1418f85f0 {
    unsigned int a;
    unsigned int b;
    unsigned int key;
};

void fn_1418f85f0(Elem_1418f85f0* arr, int count) {
    if (count <= 1) {
        return;
    }
    Elem_1418f85f0* loStack[64];
    Elem_1418f85f0* hiStack[64];
    int sp = 0;
    loStack[0] = arr;
    hiStack[0] = &arr[count - 1];
    do {
        Elem_1418f85f0* lo = loStack[sp];
        Elem_1418f85f0* hi = hiStack[sp];
        while (true) {
            Elem_1418f85f0* l = lo;
            Elem_1418f85f0* r = hi;
            Elem_1418f85f0 pivot = lo[(hi - lo) >> 1];
            do {
                while (l->key > pivot.key) {
                    l++;
                }
                while (pivot.key > r->key) {
                    r--;
                }
                if (r < l) {
                    break;
                }
                if (r != l) {
                    Elem_1418f85f0 tmp = *r;
                    *r = *l;
                    *l = tmp;
                }
                r--;
                l++;
            } while (l <= r);
            if (lo < r) {
                if (l < hi) {
                    if ((hi - l) > (r - lo)) {
                        loStack[sp] = l;
                        hiStack[sp] = hi;
                        sp++;
                        hi = r;
                    } else {
                        loStack[sp] = lo;
                        hiStack[sp] = r;
                        sp++;
                        lo = l;
                    }
                    continue;
                }
                hi = r;
                continue;
            }
            if (l < hi) {
                lo = l;
                continue;
            }
            break;
        }
        sp--;
    } while (sp >= 0);
}
}   // namespace f4m_1418f85f0

// @f4 0x1418f87b0
namespace f4m_1418f87b0 {
namespace hknpConstraintAtomSolverSetup
{
	// src: PC_PDB_2019 0x1418f87b0
	struct hknpConstraintIdDiscriminant {};

	// src: PC_PDB_2019 0x1418f87b0
	typedef hkHandle<hkUint32, 2147483647, hknpConstraintIdDiscriminant> ConstraintId;

	// src: PC_PDB_2019 0x1418f87b0
	struct ConstraintState
	{
		unsigned short m_islandIndex;
		unsigned short m_linkIndex;
		ConstraintId m_constraintId;

		ConstraintState& operator=( const ConstraintState& other )
		{
			m_islandIndex = other.m_islandIndex;
			m_linkIndex = other.m_linkIndex;
			m_constraintId = other.m_constraintId;
			return *this;
		}
	};

	// src: PC_PDB_2019 0x1418f87b0
	struct SortReactivatedConstraintState
	{
		hkBool operator()( const ConstraintState& a, const ConstraintState& b ) const
		{
			return a.m_linkIndex == b.m_linkIndex ? a.m_constraintId < b.m_constraintId : a.m_linkIndex < b.m_linkIndex;
		}
	};
}

namespace hkAlgorithm
{
	template<typename T, typename L>
	void _explicitStackQuickSort( T* base, int numMem, L cmpLess );
}

// src: PC_PDB_2019 0x1418f87b0
template<>
void hkAlgorithm::_explicitStackQuickSort<hknpConstraintAtomSolverSetup::ConstraintState, hknpConstraintAtomSolverSetup::SortReactivatedConstraintState>(
	hknpConstraintAtomSolverSetup::ConstraintState* base,
	int numMem,
	hknpConstraintAtomSolverSetup::SortReactivatedConstraintState cmpLess )
{
	typedef hknpConstraintAtomSolverSetup::ConstraintState State;

	State swap;
	State pivot;
	const int maxDepth = sizeof( base ) * 8;

	if( numMem <= 1 )
		return;

	State* lbStack[maxDepth];
	State* ubStack[maxDepth];

	lbStack[0] = base;
	ubStack[0] = base + ( numMem - 1 );

	for( int stackPos = 0; stackPos >= 0; stackPos-- )
	{
		State* lb = lbStack[stackPos];
		State* ub = ubStack[stackPos];
		while( true )
		{
			State* j = lb;
			State* i = ub;

			pivot = lb[( ub - lb ) >> 1];
			do
			{
				while( cmpLess( *j, pivot ) ) { j++; }
				while( cmpLess( pivot, *i ) ) { i--; }

				if( i >= j )
				{
					if( i != j )
					{
						swap = *i;
						*i = *j;
						*j = swap;
					}
					i--;
					j++;
				}
			} while( j <= i );

			if( lb < i )
			{
				if( j < ub )
				{
					// Stack the smaller of the two sub-parts
					if( ub - j > i - lb )
					{
						lbStack[stackPos] = j;
						ubStack[stackPos++] = ub;
						ub = i;
					}
					else
					{
						lbStack[stackPos] = lb;
						ubStack[stackPos++] = i;
						lb = j;
					}
					continue;
				}
				else
				{
					ub = i;
					continue;
				}
			}
			else
			{
				if( j < ub )
				{
					lb = j;
					continue;
				}
			}
			break;
		}
	}
}
}   // namespace f4m_1418f87b0

// @f4 0x1418f89a0
namespace f4m_1418f89a0 {
// src: PC_PDB_2019 0x1418f89a0

struct Elem_1418f89a0 {
    unsigned int a;
    unsigned int b;
    unsigned int key;
};

void fn_1418f89a0(Elem_1418f89a0* arr, int count) {
    if (count <= 1) {
        return;
    }
    Elem_1418f89a0* loStack[64];
    Elem_1418f89a0* hiStack[64];
    int sp = 0;
    loStack[0] = arr;
    hiStack[0] = &arr[count - 1];
    do {
        Elem_1418f89a0* lo = loStack[sp];
        Elem_1418f89a0* hi = hiStack[sp];
        while (true) {
            Elem_1418f89a0* l = lo;
            Elem_1418f89a0* r = hi;
            Elem_1418f89a0 pivot = lo[(hi - lo) >> 1];
            do {
                while (l->key > pivot.key) {
                    l++;
                }
                while (pivot.key > r->key) {
                    r--;
                }
                if (r < l) {
                    break;
                }
                if (r != l) {
                    Elem_1418f89a0 tmp = *r;
                    *r = *l;
                    *l = tmp;
                }
                r--;
                l++;
            } while (l <= r);
            if (lo < r) {
                if (l < hi) {
                    if ((hi - l) > (r - lo)) {
                        loStack[sp] = l;
                        hiStack[sp] = hi;
                        sp++;
                        hi = r;
                    } else {
                        loStack[sp] = lo;
                        hiStack[sp] = r;
                        sp++;
                        lo = l;
                    }
                    continue;
                }
                hi = r;
                continue;
            }
            if (l < hi) {
                lo = l;
                continue;
            }
            break;
        }
        sp--;
    } while (sp >= 0);
}
}   // namespace f4m_1418f89a0

// @f4 0x1418f8b60
namespace f4m_1418f8b60 {
namespace hknpConstraintAtomSolverSetup
{
	// src: PC_PDB_2019 0x1418f8b60
	struct hknpConstraintIdDiscriminant {};

	// src: PC_PDB_2019 0x1418f8b60
	typedef hkHandle<hkUint32, 2147483647, hknpConstraintIdDiscriminant> ConstraintId;

	// src: PC_PDB_2019 0x1418f8b60
	struct ConstraintState
	{
		unsigned short m_islandIndex;
		unsigned short m_linkIndex;
		ConstraintId m_constraintId;

		ConstraintState& operator=( const ConstraintState& other )
		{
			m_islandIndex = other.m_islandIndex;
			m_linkIndex = other.m_linkIndex;
			m_constraintId = other.m_constraintId;
			return *this;
		}
	};

	// src: PC_PDB_2019 0x1418f8b60
	struct SortReactivatedConstraintState
	{
		hkBool operator()( const ConstraintState& a, const ConstraintState& b ) const
		{
			return a.m_linkIndex == b.m_linkIndex ? a.m_constraintId < b.m_constraintId : a.m_linkIndex < b.m_linkIndex;
		}
	};
}

namespace hkAlgorithm
{
	template<typename T, typename L>
	void explicitStackQuickSort( T* base, int numMem, L cmpLess );
}

// src: PC_PDB_2019 0x1418f8b60
template<>
void hkAlgorithm::explicitStackQuickSort<hknpConstraintAtomSolverSetup::ConstraintState, hknpConstraintAtomSolverSetup::SortReactivatedConstraintState>(
	hknpConstraintAtomSolverSetup::ConstraintState* base,
	int numMem,
	hknpConstraintAtomSolverSetup::SortReactivatedConstraintState cmpLess )
{
	typedef hknpConstraintAtomSolverSetup::ConstraintState State;

	State swap;
	State pivot;
	const int maxDepth = sizeof( base ) * 8;

	if( numMem <= 1 )
		return;

	State* lbStack[maxDepth];
	State* ubStack[maxDepth];

	lbStack[0] = base;
	ubStack[0] = base + ( numMem - 1 );

	for( int stackPos = 0; stackPos >= 0; stackPos-- )
	{
		State* lb = lbStack[stackPos];
		State* ub = ubStack[stackPos];
		while( true )
		{
			State* j = lb;
			State* i = ub;

			pivot = lb[( ub - lb ) >> 1];
			do
			{
				while( cmpLess( *j, pivot ) ) { j++; }
				while( cmpLess( pivot, *i ) ) { i--; }

				if( i >= j )
				{
					if( i != j )
					{
						swap = *i;
						*i = *j;
						*j = swap;
					}
					i--;
					j++;
				}
			} while( j <= i );

			if( lb < i )
			{
				if( j < ub )
				{
					// Stack the smaller of the two sub-parts
					if( ub - j > i - lb )
					{
						lbStack[stackPos] = j;
						ubStack[stackPos++] = ub;
						ub = i;
					}
					else
					{
						lbStack[stackPos] = lb;
						ubStack[stackPos++] = i;
						lb = j;
					}
					continue;
				}
				else
				{
					ub = i;
					continue;
				}
			}
			else
			{
				if( j < ub )
				{
					lb = j;
					continue;
				}
			}
			break;
		}
	}
}
}   // namespace f4m_1418f8b60

// @f4 0x1418f8e90
namespace f4m_1418f8e90 {
// src: PC_PDB_2019 0x140060630 (twin 0x1418f8e90)

struct hkMemoryAllocator_1418f8e90 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4c8;

struct Elem_1418f8e90 {
    uint64_t f;
};

template <typename T>
struct hkArray_1418f8e90 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1418f8e90*>(&DAT_14382a4c8)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1418f8e90<Elem_1418f8e90>;
}   // namespace f4m_1418f8e90

// @f4 0x1418f8ff0
namespace f4m_1418f8ff0 {
struct HashSlot_1418f6390;
struct HashTable_1418f6390;
struct HashSlot_1418f6430;
struct HashTable_1418f6430;

struct HashSlot_1418f8ff0
{
    uint32_t value;
};

struct HashTable_1418f8ff0
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void FUN_1414d7140(HashSlot_1418f6390*,void*,HashTable_1418f6390*,int,int);

HashSlot_1418f8ff0* FUN_1418f8ff0(HashTable_1418f8ff0* table, HashSlot_1418f8ff0* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        FUN_1414d7140((HashSlot_1418f6390*)((HashSlot_1418f6430*)slot), key, (HashTable_1418f6390*)((HashTable_1418f6430*)table), capacity, 0xc);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_1418f8ff0
