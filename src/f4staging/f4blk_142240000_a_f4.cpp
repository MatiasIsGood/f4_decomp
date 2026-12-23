// src/f4staging/f4blk_142240000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14224a700
namespace f4m_14224a700 {
namespace Scaleform
{
	namespace GFx
	{
		namespace AS3
		{
			template <int Stat>
			class RefCountBaseGC
			{
			public:
				void Release()
				{
					if ((RefCount & 0x3FFFFF) != 0) {
						--RefCount;
						ReleaseInternal();
					}
				}
				uint8_t unk00[0x20];
				uint32_t RefCount;  // 20

			private:
				void ReleaseInternal() const;
			};

			template <class T>
			class SPtr
			{
			public:
				~SPtr()
				{
					if (pObject) {
						if (reinterpret_cast<uintptr_t>(pObject) & 1)
							pObject = reinterpret_cast<T*>(reinterpret_cast<uintptr_t>(pObject) - 1);
						else
							pObject->Release();
					}
				}
				T* pObject;
			};

			class Traits
			{
			public:
				virtual ~Traits();
				uint8_t unk08[0xC0];
			};

			namespace ClassTraits
			{
				class Traits : public AS3::Traits
				{
				};

				namespace fl_display
				{
					class __declspec(novtable) Bitmap : public ClassTraits::Traits
					{
					public:
						virtual ~Bitmap();

						SPtr<RefCountBaseGC<328> > pInstanceTraits;  // C8
					};

					// src: PC_PDB_2019 0x14224a700
					Bitmap::~Bitmap()
					{
					}
				}
			}
		}
	}
}
}   // namespace f4m_14224a700

// @f4 0x14224a960
namespace f4m_14224a960 {
// src: PC_PDB_2019 0x14224a960
// Scaleform::GFx::AS3::ClassTraits::fl_display::CapsStyle::~CapsStyle

namespace Scaleform { namespace GFx { namespace AS3 {

class RefCountCollector;

template <int STAT>
class SPtr;

// Base of the garbage-collected AS3 objects: a virtual table, the collector
// link and the packed reference count. The release path is inline in the
// header, so the destructor of a class holding one of these carries it.
template <int STAT>
class RefCountBaseGC
{
public:
    typedef void (*GcOp)(RefCountCollector* collector, const RefCountBaseGC** child);
    enum { Mask_RefCount = 0x03FFFFF };

    template <int OTHER>
    friend class SPtr;

    virtual void ForEachChild_GC(RefCountCollector* collector, GcOp op) const = 0;

protected:
    virtual ~RefCountBaseGC() {}

private:
    void Release() const
    {
        if ((RefCount & Mask_RefCount) == 0)
            return;
        Decrement();
        ReleaseInternal();
    }

    unsigned Decrement() const
    {
        return --RefCount & Mask_RefCount;
    }

    void ReleaseInternal() const;

    void* pRCC;                     // 0x08: collector, two low bits carry the generation
    const RefCountBaseGC* pNext;    // 0x10
    const RefCountBaseGC* pPrev;    // 0x18
    mutable unsigned RefCount;      // 0x20: count in the low bits, flags above it
};

// A reference-counted AS3 object pointer. A pointer with the low bit set does
// not point at a collectable object; the bit is cleared when it is dropped.
template <int STAT>
class SPtr
{
public:
    typedef RefCountBaseGC<STAT> ObjType;

    ~SPtr() { Release(); }

private:
    void Release() const
    {
        if (!pObject)
            return;
        if ((uintptr_t)pObject & 1)
            pObject = (ObjType*)((uintptr_t)pObject - 1);
        else
            pObject->Release();
    }

    mutable ObjType* pObject;
};

// The rest of a traits object; a class-traits destructor never reads it, so
// only the size of this part matters here.
class Traits
{
public:
    virtual ~Traits();

private:
    uint64_t sharedState[24];   // 0xC0
};

namespace ClassTraits {

class Traits : public AS3::Traits
{
};

namespace fl {

class Object : public Traits
{
};

} // namespace fl
} // namespace ClassTraits

namespace ClassTraits { namespace fl_display {

// The class-traits object keeps a reference to the instance traits it was
// built with; it is the only member a destructor has to release.
class CapsStyle : public Scaleform::GFx::AS3::ClassTraits::fl::Object
{
    SPtr<328> ITraits;
};

} } // namespace ClassTraits::fl_display

// Constructing the class makes the compiler emit its destructor, the way the
// original translation unit did.
template <class T>
T* MakeClassTraitsInstance()
{
    return new T;
}

template Scaleform::GFx::AS3::ClassTraits::fl_display::CapsStyle* MakeClassTraitsInstance<
    Scaleform::GFx::AS3::ClassTraits::fl_display::CapsStyle>();

} } } // namespace Scaleform::GFx::AS3
}   // namespace f4m_14224a960
