// src: PC_PDB_2019 0x140979e30
#include <math.h>
#include "BSTArray.h"

inline void* operator new(unsigned __int64, void* apWhere) throw() { return apWhere; }
inline void operator delete(void*, void*) throw() {}

class NiPoint3
{
public:
	float x;
	float y;
	float z;

	NiPoint3() {}
	NiPoint3(const NiPoint3& a) : x(a.x), y(a.y), z(a.z) {}
	NiPoint3& operator=(const NiPoint3& a) { z = a.z; y = a.y; x = a.x; return *this; }
	NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
	NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
	float Dot(const NiPoint3& a) const { return x * a.x + y * a.y + z * a.z; }
	float Length() const { return sqrtf(x * x + y * y + z * z); }
};

void FUN_141b10d00(BSTArrayBase* apThis);
void FUN_141b10fc0(BSTArrayBase* apThis);

extern void* DAT_142c496c8;
extern float DAT_142c4caf0;

template <unsigned int SIZE>
class BSTSmallArrayHeapAllocator
{
public:
	BSTSmallArrayHeapAllocator() { uiCapacity = 0; bLocal = 1; }
	void FUN_141b11be0();
	void* GetData() { return bLocal ? (void*)cBuffer : pHeap; }

	unsigned int uiCapacity : 31;
	unsigned int bLocal : 1;
	union
	{
		void* pHeap;
		char cBuffer[SIZE];
	};
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>, public BSTArrayBase
{
public:
	typedef BSTSmallArrayHeapAllocator<sizeof(T) * N> Allocator;

	BSTSmallArray() { FUN_141b10d00(this); }
	~BSTSmallArray()
	{
		if (Allocator::GetData())
		{
			Allocator::FUN_141b11be0();
			size = 0;
		}
		FUN_141b10fc0(this);
	}

	T* GetData() { return (T*)Allocator::GetData(); }
	T& back() { return GetData()[size - 1]; }

	void push_back(const T& a)
	{
		BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
		unsigned int uiIndex = AddUninitialized(kFunctor, Allocator::uiCapacity, sizeof(T));
		*(void**)&kFunctor = &DAT_142c496c8;
		T* p = GetData() + uiIndex;
		if (p)
			new (p) T(a);
	}
};

struct Shape1;
struct Shape2;

extern NiPoint3 DAT_1438487a0;

__declspec(noalias) NiPoint3 FUN_14093ec70(const Shape1& arShape1, const Shape2& arShape2, const NiPoint3& arDirection);
bool FUN_1408cc180(BSTSmallArray<NiPoint3, 4>& arSimplex, NiPoint3& arDirection);

bool FUN_140979e30(const Shape1& arShape1, const Shape2& arShape2)
{
	BSTSmallArray<NiPoint3, 4> simplex;
	simplex.push_back(FUN_14093ec70(arShape1, arShape2, DAT_1438487a0));
	NiPoint3 dir = -simplex.back();
	char cResult = -1;
	for (unsigned int i = 0; cResult == -1 && i < 20; ++i)
	{
		simplex.push_back(FUN_14093ec70(arShape1, arShape2, dir));
		if (!(simplex.back().Dot(dir) >= 0.0f))
			cResult = 0;
		else if (FUN_1408cc180(simplex, dir))
			cResult = 1;
	}
	return cResult == 1;
}
