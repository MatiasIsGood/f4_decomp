#include "f4_common.h"
#include <new>
#include <utility>

void* AllocateDefaultAlignedBytes(size_t size);

namespace std
{
	__declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

struct ContainerBase_14148ce70;

// std::_Container_proxy-style record: owning container + first iterator
struct Proxy_14148ce70
{
	Proxy_14148ce70() : cont(0), firstIter(0) {}

	ContainerBase_14148ce70* cont;  // 0x00
	void* firstIter;                // 0x08
};

template <class T>
struct Allocator_14148ce70
{
	T* allocate(size_t count)
	{
		T* result = 0;
		if (count != 0)
		{
			if (count <= (size_t)-1 / sizeof(T))
				result = (T*)AllocateDefaultAlignedBytes(count * sizeof(T));
			if (!result)
				std::_Xbad_alloc();
		}
		return result;
	}

	void construct(T* p, T&& value)
	{
		::new ((void*)p) T(std::forward<T>(value));
	}
};

struct ContainerBase_14148ce70
{
	Proxy_14148ce70* proxy;         // 0x00

	void FUN_14148ce70();  // allocate the iterator-debug proxy
};

void ContainerBase_14148ce70::FUN_14148ce70()
{
	Allocator_14148ce70<Proxy_14148ce70> alproxy;
	proxy = alproxy.allocate(1);
	alproxy.construct(proxy, Proxy_14148ce70());
	proxy->cont = this;
}
