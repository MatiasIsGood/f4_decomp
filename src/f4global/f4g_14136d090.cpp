#include "f4_common.h"

class ScrapHeap;
class MemoryManager { public: ScrapHeap* GetThreadScrapHeap(); };
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* apManager, int* apState);
void* FUN_141b13f70(ScrapHeap* apHeap, unsigned int auiSize, unsigned int auiAlign);
extern void* DAT_142d91c28[];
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
	int f0;
	int f4;
	int f8;
	int fc;
	int f10;
	void* f18;
	void* f20;
	int f28;
	Lambda(const Lambda& o) : f0(o.f0), f4(o.f4), f8(o.f8), fc(o.fc), f10(o.f10), f18(o.f18), f20(o.f20), f28(o.f28) {}
};
struct FuncImpl
{
	void** vptr;
	Lambda kCallable;
	Allocator kAlloc;
	FuncImpl(const Lambda& a, const Allocator&) : vptr(DAT_142d91c28), kCallable(a) {}
};

void* FUN_14136d090(FuncImpl* apThis, void* apWhere)
{
	if (!apWhere)
		apWhere = FUN_141b13f70(Heap(), sizeof(FuncImpl), 8);
	new (apWhere) FuncImpl(apThis->kCallable, Allocator());
	return apWhere;
}
