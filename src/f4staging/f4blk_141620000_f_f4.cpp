// src/f4staging/f4blk_141620000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <intrin.h>

// @f4 0x14162f030
namespace f4m_14162f030 {
class hkStringPtr
{
public:
	hkStringPtr(const hkStringPtr& strRef);
	const char* m_stringAndFlag;
};

class hkaSkeleton
{
public:
	struct Partition
	{
		hkStringPtr m_name;          // 00
		int16_t m_startBoneIndex;    // 08
		int16_t m_numBones;          // 0A
	};
};

namespace hkTrait { template <int B> struct TraitBool {}; }

struct hkArrayUtil
{
	template <class T> static void constructWithArray(T* t, int n, const T* tcopy, hkTrait::TraitBool<0>);
};

// src: PC_PDB_2019 0x14162f030
template <>
void hkArrayUtil::constructWithArray<hkaSkeleton::Partition>(hkaSkeleton::Partition* t, int n, const hkaSkeleton::Partition* tcopy, hkTrait::TraitBool<0>)
{
	for (int i = 0; i < n; ++i)
		::new (t + i) hkaSkeleton::Partition(tcopy[i]);
}
}   // namespace f4m_14162f030

// @f4 0x14162f090
namespace f4m_14162f090 {
class hkStringPtr {
public:
  hkStringPtr();
  hkStringPtr(const hkStringPtr& other);
};

inline void* operator new(size_t, void* address) { return address; }
inline void operator delete(void*, void*) {}

void FUN_14162f090(int64_t argument1,uint32_t argument2,int64_t argument3)
{
  uint64_t value1;

  if (0 < (int)argument2) {
    const char* delta = (const char*)(argument3 - argument1);
    value1 = (uint64_t)argument2;
    do {
      if (argument1 != 0) {
        new ((void*)argument1) hkStringPtr(*(const hkStringPtr*)(delta + argument1));
      }
      argument1 = argument1 + 8;
      value1 = value1 - 1;
    } while (value1 != 0);
  }
  return;
}
}   // namespace f4m_14162f090

// @f4 0x14162f0e0
namespace f4m_14162f0e0 {
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;

class hkPlacementNewArg;
inline void* operator new(size_t, hkPlacementNewArg* p) throw() { return p; }
inline void operator delete(void*, hkPlacementNewArg*) throw() {}

namespace hkTrait
{
    template<bool B>
    struct TraitBool
    {
    };
}

class hkBool
{
public:
    char m_bool;
};

class hkStringPtr
{
public:
    hkStringPtr();
    hkStringPtr(const hkStringPtr& strRef);
    ~hkStringPtr();
    hkStringPtr& operator=(const hkStringPtr& string);

    const char* m_stringAndFlag;
};

class hkaBone
{
public:
    hkaBone(const hkaBone& other) { *this = other; }

    hkaBone& operator=(const hkaBone& other)
    {
        if (this == &other)
            return *this;
        m_name = other.m_name;
        m_lockTranslation = other.m_lockTranslation;
        return *this;
    }

    hkStringPtr m_name;
    hkBool m_lockTranslation;
};

class hkArrayUtil
{
public:
    // Copy-constructs n objects in place from tcopy[0..n).
    // src: PC_PDB_2019 0x14162f0e0
    template<typename T>
    static void constructWithArray(T* t, int n, const T* tcopy, hkTrait::TraitBool<false>)
    {
        for (int i = 0; i < n; ++i)
        {
            new (reinterpret_cast<hkPlacementNewArg*>(t + i)) T(tcopy[i]);
        }
    }
};

template void hkArrayUtil::constructWithArray<hkaBone>(hkaBone* t, int n, const hkaBone* tcopy, hkTrait::TraitBool<false>);
}   // namespace f4m_14162f0e0
