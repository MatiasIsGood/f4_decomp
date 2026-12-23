// src/f4staging/f4blk_1406d0000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <utility>

// @f4 0x1406deed0
namespace f4m_1406deed0 {
class RefCountedBase
{
public:
	virtual void DeletingDestructor(uint32_t a_flags);  // 00 (scalar deleting destructor)

	void IncRef() { _InterlockedIncrement(&refCount); }
	void DecRef()
	{
		if (_InterlockedDecrement(&refCount) == 0)
			DeletingDestructor(1);
	}

	long refCount;  // 08
};

template <class T>
class BSTSmartPointer
{
public:
	BSTSmartPointer() : ptr(0) {}
	template <class U>
	BSTSmartPointer(const BSTSmartPointer<U>& a_rhs) : ptr(a_rhs.ptr)
	{
		if (ptr)
			ptr->IncRef();
	}
	BSTSmartPointer(BSTSmartPointer&& a_rhs) : ptr(a_rhs.ptr) { a_rhs.ptr = 0; }
	~BSTSmartPointer()
	{
		if (ptr)
			ptr->DecRef();
	}

	BSTSmartPointer& operator=(BSTSmartPointer&& a_rhs)
	{
		if (ptr != a_rhs.ptr) {
			T* old = ptr;
			ptr = a_rhs.ptr;
			a_rhs.ptr = old;
		}
		return *this;
	}

	T* operator->() const { return ptr; }

	T* ptr;
};

class HandlerData : public RefCountedBase
{
public:
	uint8_t  unk10[0x80];
	uint32_t pending;  // 90
};

class IHandlerSink
{
public:
	virtual void Unk00();
	virtual void Unk01();
	virtual void Unk02();
	virtual void Notify(void* a_key, const BSTSmartPointer<RefCountedBase>& a_data);  // 18
};

class IInterfaceSource
{
public:
	virtual void Unk00();
	virtual void Unk01();
	virtual void Unk02();
	virtual IHandlerSink* QueryInterface(const void* a_id);  // 18
};

struct HandlerSource;
IInterfaceSource** FUN_140dadbf0(HandlerSource* a_source);

extern const uint8_t DAT_146594830;  // interface id

// src: reasoned - hands the current data to the source's sink, then makes the queued data current.
struct HandlerSlot
{
	void FUN_1406deb50();
	void FUN_1406deed0(HandlerSource* a_source);

	uint64_t                     unk00;    // 00
	uint64_t                     unk08;    // 08
	uint64_t                     unk10;    // 10
	uint64_t                     unk18;    // 18
	uint64_t                     unk20;    // 20
	BSTSmartPointer<HandlerData> queued;   // 28
	uint64_t                     unk30;    // 30
	BSTSmartPointer<HandlerData> current;  // 38
	uint8_t                      key[8];   // 40
};

void HandlerSlot::FUN_1406deed0(HandlerSource* a_source)
{
	current->pending = 0;
	if (*FUN_140dadbf0(a_source)) {
		IHandlerSink* sink = (*FUN_140dadbf0(a_source))->QueryInterface(&DAT_146594830);
		if (sink)
			sink->Notify(key, current);
	}
	std::swap(current, queued);
	FUN_1406deb50();
}
}   // namespace f4m_1406deed0
