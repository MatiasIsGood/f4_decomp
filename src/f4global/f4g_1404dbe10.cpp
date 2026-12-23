#include "f4_common.h"

class ScrapHeap;
class MemoryManager { public: ScrapHeap* GetThreadScrapHeap(); };
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* apManager, int* apState);
void* FUN_141b13f70(ScrapHeap* apHeap, unsigned int auiSize, unsigned int auiAlign);
extern void* DAT_142c97338[];
inline void* operator new(unsigned __int64 auiSize, ScrapHeap* apHeap) { return FUN_141b13f70(apHeap, static_cast<unsigned int>(auiSize), 8); }
void operator delete(void*, ScrapHeap*);
inline void* operator new(unsigned __int64, void* p) { return p; }
inline void operator delete(void*, void*) {}
inline ScrapHeap* Heap() { if (DAT_1438cce00 != 2) FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00); return DAT_1438cc980.GetThreadScrapHeap(); }
struct Allocator
{
	Allocator() {}
	~Allocator() {}
};
struct Lambda
{
	void* f0;
	void* f8;
	void* f10;
	void* f18;
	void* f20;
};
struct FuncImpl
{
	void** vptr;
	Lambda kLambda;
	void* pAlloc;
	FuncImpl(const Lambda& a, const Allocator&) : vptr(DAT_142c97338), kLambda(a) {}
};

inline void Reset(char* apThis, Lambda aLambda)
{
	*reinterpret_cast<FuncImpl**>(apThis + 0x18) = new (Heap()) FuncImpl(aLambda, Allocator());
}

void* FUN_1404dbe10(char* apThis, const Lambda* apLambda)
{
	Reset(apThis, *apLambda);
	return apThis;
}
