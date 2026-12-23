// src/f4staging/f4blk_1420b0000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include <xmmintrin.h>

// @f4 0x1420bd220
namespace f4m_1420bd220 {
extern void FUN_142123730(uint64_t, uint64_t);

void FUN_1420bd220(int64_t argument1,uint32_t argument2,uint64_t argument3,uint32_t argument4, uint8_t argument5)
{
  *(uint32_t *)(argument1 + 0x10) = argument2;
  *(uint32_t *)(argument1 + 0x14) = argument4;
  *(uint64_t *)(argument1 + 8) = 0;
  FUN_142123730((uint64_t)(argument1 + 0x18), (uint64_t)(argument3));
  *(uint32_t *)(argument1 + 0x20) = 0xffffffff;
  *(uint8_t *)(argument1 + 0x24) = argument5;
  *(uint8_t *)(argument1 + 0x25) = 0;
  return;
}
}   // namespace f4m_1420bd220

// @f4 0x1420bd260
namespace f4m_1420bd260 {
// src: PC_PDB_2019 0x1420bd260

namespace Scaleform
{
    // The file interface: the read entry sits at vtable slot 10.
    class File
    {
    public:
        virtual void Slot0();
        virtual void Slot1();
        virtual void Slot2();
        virtual void Slot3();
        virtual void Slot4();
        virtual void Slot5();
        virtual void Slot6();
        virtual void Slot7();
        virtual void Slot8();
        virtual void Slot9();
        virtual void Read(void* pData, unsigned int numBytes);
        virtual void Slot11();

    private:
        unsigned long PRead32();
    };

    // src: PC_PDB_2019 0x1420bd260
    unsigned long File::PRead32()
    {
        unsigned long value = 0;
        Read(&value, sizeof(value));
        return value;
    }
}
}   // namespace f4m_1420bd260

// @f4 0x1420bd290
namespace f4m_1420bd290 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace Scaleform {

class File
{
public:
    virtual void unknown000();
    virtual const char* unknown008();
    virtual bool unknown010();
    virtual bool unknown018();
    virtual int unknown020();
    virtual int64_t unknown028();
    virtual int unknown030();
    virtual int64_t unknown038();
    virtual int unknown040();
    virtual int unknown048();
    virtual int unknown050(unsigned char* buffer, int count);
};

}

unsigned char FUN_1420bd290(Scaleform::File* const object)
{
    unsigned char v;
    v = 0;
    object->unknown050(&v, 1);
    return v;
}
}   // namespace f4m_1420bd290

// @f4 0x1420bd2c0
namespace f4m_1420bd2c0 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);

void FUN_1420bd2c0(int64_t *argument1,uint32_t argument2)
{

  ((Callback3V)(*(uint64_t *)(*argument1 + 0x48)))((uint64_t)(argument1), (uint64_t)(&argument2), (uint64_t)(4));
  return;
}
}   // namespace f4m_1420bd2c0

// @f4 0x1420bdbc0
namespace f4m_1420bdbc0 {
namespace Scaleform
{
	template <class T>
	class Pickable
	{
	public:
		T* pV;
	};

	namespace GFx
	{
		namespace AS3
		{
			namespace Instances
			{
				namespace fl
				{
					class Array;
				}
			}

			template <int STAT>
			class RefCountBaseGC
			{
			public:
				char pad[0x20];
				unsigned int uiRefCount;

				void Release()
				{
					if ((uiRefCount & 0x3FFFFF) != 0)
					{
						--uiRefCount;
						ReleaseInternal();
					}
				}

			private:
				void ReleaseInternal() const;
			};

			namespace Instances
			{
				namespace fl
				{
					class Array : public RefCountBaseGC<328>
					{
					};
				}
			}

			template <class T>
			class SPtr
			{
			public:
				T* pObject;

				// src: PC_PDB_2019 0x1420bdbc0
				SPtr& Pick(Pickable<T> v)
				{
					if (v.pV != pObject)
					{
						if (pObject)
						{
							if (reinterpret_cast<uintptr_t>(pObject) & 1)
								pObject = reinterpret_cast<T*>(reinterpret_cast<uintptr_t>(pObject) - 1);
							else
								pObject->Release();
						}
						pObject = v.pV;
					}
					return *this;
				}
			};

			template class SPtr<Instances::fl::Array>;
		}
	}
}
}   // namespace f4m_1420bdbc0

// @f4 0x1420bdc20
namespace f4m_1420bdc20 {
// src: PC_PDB_2019 0x1420bdc20
namespace Scaleform
{
	template <class T>
	class Pickable
	{
	public:
		T* pV;
	};

	namespace GFx
	{
		namespace AS3
		{
			// src: PC_PDB_2019 (RefCountBaseGC<328>: the GC reference count at +0x20)
			template <int STAT>
			class RefCountBaseGC
			{
			public:
				char pad[0x20];
				mutable unsigned int uiRefCount;

				void Release() const
				{
					if ((uiRefCount & 0x3FFFFF) != 0)
					{
						--uiRefCount;
						ReleaseInternal();
					}
				}

			private:
				void ReleaseInternal() const;
			};

			class Class : public RefCountBaseGC<328>
			{
			};

			template <class T>
			class SPtr
			{
			public:
				T* pObject;

				SPtr& Pick(Pickable<T> v)
				{
					if (v.pV != pObject)
					{
						if (pObject)
						{
							if (reinterpret_cast<uintptr_t>(pObject) & 1)
								pObject = reinterpret_cast<T*>(reinterpret_cast<uintptr_t>(pObject) - 1);
							else
								pObject->Release();
						}
						pObject = v.pV;
					}
					return *this;
				}
			};

			template class SPtr<Scaleform::GFx::AS3::Class>;
		}
	}
}
}   // namespace f4m_1420bdc20

// @f4 0x1420bdc80
namespace f4m_1420bdc80 {
// src: PC_PDB_2019 0x1420bdc80
namespace Scaleform
{
	template <class T>
	class Pickable
	{
	public:
		T* pV;
	};

	namespace GFx
	{
		namespace AS3
		{
			// src: PC_PDB_2019 (RefCountBaseGC<328>: the GC reference count at +0x20)
			template <int STAT>
			class RefCountBaseGC
			{
			public:
				char pad[0x20];
				mutable unsigned int uiRefCount;

				void Release() const
				{
					if ((uiRefCount & 0x3FFFFF) != 0)
					{
						--uiRefCount;
						ReleaseInternal();
					}
				}

			private:
				void ReleaseInternal() const;
			};

			class GASRefCountBase : public RefCountBaseGC<328>
			{
			};

			template <class T>
			class SPtr
			{
			public:
				T* pObject;

				SPtr& Pick(Pickable<T> v)
				{
					if (v.pV != pObject)
					{
						if (pObject)
						{
							if (reinterpret_cast<uintptr_t>(pObject) & 1)
								pObject = reinterpret_cast<T*>(reinterpret_cast<uintptr_t>(pObject) - 1);
							else
								pObject->Release();
						}
						pObject = v.pV;
					}
					return *this;
				}
			};

			template class SPtr<Scaleform::GFx::AS3::GASRefCountBase>;
		}
	}
}
}   // namespace f4m_1420bdc80

// @f4 0x1420bdce0
namespace f4m_1420bdce0 {
namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace InstanceTraits {
namespace fl {
class GlobalObjectScript
{
public:
    uint8_t pad0[0x20];
    uint32_t RefCount;
};
}
}

extern "C" void FUN_1420c6790(InstanceTraits::fl::GlobalObjectScript* target);

template <class T>
class SPtr
{
public:
    SPtr& Pick(T* p);
    T* pObject;
};

// src: PC_PDB_2019 0x1420bdce0
template <>
SPtr<InstanceTraits::fl::GlobalObjectScript>& SPtr<InstanceTraits::fl::GlobalObjectScript>::Pick(InstanceTraits::fl::GlobalObjectScript* p)
{
    InstanceTraits::fl::GlobalObjectScript* current = pObject;

    if (p != current)
    {
        if (current != 0)
        {
            if ((((uintptr_t)current) & 1) != 0)
            {
                pObject = (InstanceTraits::fl::GlobalObjectScript*)((uintptr_t)current - 1);
            }
            else
            {
                uint32_t flags = current->RefCount;
                if ((flags & 0x3fffff) != 0)
                {
                    current->RefCount = flags - 1;
                    FUN_1420c6790(current);
                }
            }
        }
        pObject = p;
    }
    return *this;
}
}
}
}
}   // namespace f4m_1420bdce0

// @f4 0x1420bdd40
namespace f4m_1420bdd40 {
// src: PC_PDB_2019 0x1420bdd40
namespace Scaleform
{
	template <class T>
	class Pickable
	{
	public:
		T* pV;
	};

	namespace GFx
	{
		namespace AS3
		{
			// src: PC_PDB_2019 (RefCountBaseGC<328>: the GC reference count at +0x20)
			template <int STAT>
			class RefCountBaseGC
			{
			public:
				char pad[0x20];
				mutable unsigned int uiRefCount;

				void Release() const
				{
					if ((uiRefCount & 0x3FFFFF) != 0)
					{
						--uiRefCount;
						ReleaseInternal();
					}
				}

			private:
				void ReleaseInternal() const;
			};

			class NamespaceSet : public RefCountBaseGC<328>
			{
			};

			template <class T>
			class SPtr
			{
			public:
				T* pObject;

				SPtr& Pick(Pickable<T> v)
				{
					if (v.pV != pObject)
					{
						if (pObject)
						{
							if (reinterpret_cast<uintptr_t>(pObject) & 1)
								pObject = reinterpret_cast<T*>(reinterpret_cast<uintptr_t>(pObject) - 1);
							else
								pObject->Release();
						}
						pObject = v.pV;
					}
					return *this;
				}
			};

			template class SPtr<Scaleform::GFx::AS3::NamespaceSet>;
		}
	}
}
}   // namespace f4m_1420bdd40

// @f4 0x1420bdda0
namespace f4m_1420bdda0 {
// src: PC_PDB_2019 0x1420bdda0
namespace Scaleform
{
	template <class T>
	class Pickable
	{
	public:
		T* pV;
	};

	namespace GFx
	{
		namespace AS3
		{
			// src: PC_PDB_2019 (RefCountBaseGC<328>: the GC reference count at +0x20)
			template <int STAT>
			class RefCountBaseGC
			{
			public:
				char pad[0x20];
				mutable unsigned int uiRefCount;

				void Release() const
				{
					if ((uiRefCount & 0x3FFFFF) != 0)
					{
						--uiRefCount;
						ReleaseInternal();
					}
				}

			private:
				void ReleaseInternal() const;
			};

			class Object : public RefCountBaseGC<328>
			{
			};

			template <class T>
			class SPtr
			{
			public:
				T* pObject;

				SPtr& Pick(Pickable<T> v)
				{
					if (v.pV != pObject)
					{
						if (pObject)
						{
							if (reinterpret_cast<uintptr_t>(pObject) & 1)
								pObject = reinterpret_cast<T*>(reinterpret_cast<uintptr_t>(pObject) - 1);
							else
								pObject->Release();
						}
						pObject = v.pV;
					}
					return *this;
				}
			};

			template class SPtr<Scaleform::GFx::AS3::Object>;
		}
	}
}
}   // namespace f4m_1420bdda0

// @f4 0x1420bde00
namespace f4m_1420bde00 {
// src: PC_PDB_2019 0x1420bde00
namespace Scaleform
{
	template <class T>
	class Pickable
	{
	public:
		T* pV;
	};

	namespace GFx
	{
		namespace AS3
		{
			// src: PC_PDB_2019 (RefCountBaseGC<328>: the GC reference count at +0x20)
			template <int STAT>
			class RefCountBaseGC
			{
			public:
				char pad[0x20];
				mutable unsigned int uiRefCount;

				void Release() const
				{
					if ((uiRefCount & 0x3FFFFF) != 0)
					{
						--uiRefCount;
						ReleaseInternal();
					}
				}

			private:
				void ReleaseInternal() const;
			};

			namespace InstanceTraits
			{
				class Traits : public RefCountBaseGC<328>
				{
				};
			}

			template <class T>
			class SPtr
			{
			public:
				T* pObject;

				SPtr& Pick(Pickable<T> v)
				{
					if (v.pV != pObject)
					{
						if (pObject)
						{
							if (reinterpret_cast<uintptr_t>(pObject) & 1)
								pObject = reinterpret_cast<T*>(reinterpret_cast<uintptr_t>(pObject) - 1);
							else
								pObject->Release();
						}
						pObject = v.pV;
					}
					return *this;
				}
			};

			template class SPtr<Scaleform::GFx::AS3::InstanceTraits::Traits>;
		}
	}
}
}   // namespace f4m_1420bde00

// @f4 0x1420bde60
namespace f4m_1420bde60 {
// src: PC_PDB_2019 0x1420bde60
namespace Scaleform
{
	template <class T>
	class Pickable
	{
	public:
		T* pV;
	};

	namespace GFx
	{
		namespace AS3
		{
			// src: PC_PDB_2019 (RefCountBaseGC<328>: the GC reference count at +0x20)
			template <int STAT>
			class RefCountBaseGC
			{
			public:
				char pad[0x20];
				mutable unsigned int uiRefCount;

				void Release() const
				{
					if ((uiRefCount & 0x3FFFFF) != 0)
					{
						--uiRefCount;
						ReleaseInternal();
					}
				}

			private:
				void ReleaseInternal() const;
			};

			namespace Instances
			{
				namespace fl
				{
					class XML : public RefCountBaseGC<328>
					{
					};
				}
			}

			template <class T>
			class SPtr
			{
			public:
				T* pObject;

				SPtr& Pick(Pickable<T> v)
				{
					if (v.pV != pObject)
					{
						if (pObject)
						{
							if (reinterpret_cast<uintptr_t>(pObject) & 1)
								pObject = reinterpret_cast<T*>(reinterpret_cast<uintptr_t>(pObject) - 1);
							else
								pObject->Release();
						}
						pObject = v.pV;
					}
					return *this;
				}
			};

			template class SPtr<Scaleform::GFx::AS3::Instances::fl::XML>;
		}
	}
}
}   // namespace f4m_1420bde60

// @f4 0x1420bdec0
namespace f4m_1420bdec0 {
// src: PC_PDB_2019 0x1420bdec0
namespace Scaleform
{
	template <class T>
	class Pickable
	{
	public:
		T* pV;
	};

	namespace GFx
	{
		namespace AS3
		{
			// src: PC_PDB_2019 (RefCountBaseGC<328>: the GC reference count at +0x20)
			template <int STAT>
			class RefCountBaseGC
			{
			public:
				char pad[0x20];
				mutable unsigned int uiRefCount;

				void Release() const
				{
					if ((uiRefCount & 0x3FFFFF) != 0)
					{
						--uiRefCount;
						ReleaseInternal();
					}
				}

			private:
				void ReleaseInternal() const;
			};

			class XMLSupport : public RefCountBaseGC<328>
			{
			};

			template <class T>
			class SPtr
			{
			public:
				T* pObject;

				SPtr& Pick(Pickable<T> v)
				{
					if (v.pV != pObject)
					{
						if (pObject)
						{
							if (reinterpret_cast<uintptr_t>(pObject) & 1)
								pObject = reinterpret_cast<T*>(reinterpret_cast<uintptr_t>(pObject) - 1);
							else
								pObject->Release();
						}
						pObject = v.pV;
					}
					return *this;
				}
			};

			template class SPtr<Scaleform::GFx::AS3::XMLSupport>;
		}
	}
}
}   // namespace f4m_1420bdec0

// @f4 0x1420bdf30
namespace f4m_1420bdf30 {
namespace Scaleform {
class MemoryHeap { public: virtual void v00(); virtual void v08(); virtual void v10(); virtual void v18(); virtual void v20(); virtual void v28(); virtual void v30(); virtual void v38(); virtual void v40(); virtual void v48(); virtual void v50(); virtual void v58(); virtual void Free(void* p); };
}
extern Scaleform::MemoryHeap* DAT_146577eb0;   // Scaleform::Memory::pGlobalHeap
namespace Scaleform { namespace GFx { namespace AS3 {
class WeakProxy { public: void Release() { if (--RefCount == 0) DAT_146577eb0->Free(this); } int RefCount; };
class Value {
public:
    enum KindType { kUndefined, kBoolean, kInt, kUInt, kNumber, kString, kVTableInd, kInstanceTraits, kClassTraits, kFunction, kObject };
    enum { kKindMask = 0x1f, kWeakRef = 0x200 };
    KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
    bool IsRefCounted() const { return GetKind() > kFunction; }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }
    void Pick(Value& other);
    void Release() {
        if (IsRefCounted()) {
            if (IsWeakRef()) {
                pWeakProxy->Release();
                Flags &= ~(kKindMask | kWeakRef);
                pWeakProxy = 0;
                v1 = 0;
                v2 = 0;
            } else
                FUN_1420c6890();
        }
    }
private:
    void FUN_1420c6890();   // ReleaseInternal
public:
    uint32_t Flags;          // 00
    WeakProxy* pWeakProxy;   // 08 (Bonus)
    void* v1;                // 10
    void* v2;                // 18
};
}}}

using namespace Scaleform::GFx::AS3;

// src: PC_PDB_2019 0x1420bdf30
void Value::Pick(Value& other) {
    Release();
    _mm_prefetch(reinterpret_cast<const char*>(&other), _MM_HINT_T1);
    memcpy(this, &other, sizeof(Value));
    other.Flags = 0;
}
}   // namespace f4m_1420bdf30

// @f4 0x1420bdfc0
namespace f4m_1420bdfc0 {
struct Handle_1420bdfc0 {
    uint32_t flags;             
    uint32_t unk04;             
    uint32_t* refCount;         
    uint64_t unk10;             
    uint64_t unk18;             
};

struct Notifier_1420bdfc0 {
    virtual void unk00() = 0;   
    virtual void unk08() = 0;   
    virtual void unk10() = 0;   
    virtual void unk18() = 0;   
    virtual void unk20() = 0;   
    virtual void unk28() = 0;   
    virtual void unk30() = 0;   
    virtual void unk38() = 0;   
    virtual void unk40() = 0;   
    virtual void unk48() = 0;   
    virtual void unk50() = 0;   
    virtual void unk58() = 0;   
    virtual void unk60(uint32_t* count) = 0;   
};

extern Notifier_1420bdfc0* DAT_146577eb0;

void FUN_1420c6890(Handle_1420bdfc0* handle);

void FUN_1420bdfc0(Handle_1420bdfc0* self, Handle_1420bdfc0** source)
{
    uint32_t flags = self->flags;
    int type = flags & 0x1f;
    if (type > 9) {
        if ((uint8_t)(flags >> 9) & 1) {
            uint32_t* count = self->refCount;
            if (--(*count) == 0)
                DAT_146577eb0->unk60(count);
            self->refCount = 0;
            self->unk10 = 0;
            self->unk18 = 0;
            self->flags &= 0xfffffde0;
        } else {
            FUN_1420c6890(self);
        }
    }
    Handle_1420bdfc0* next = *source;
    self->flags = next->flags;
    self->refCount = next->refCount;
    self->unk10 = next->unk10;
    self->unk18 = next->unk18;
    --(*source);
}
}   // namespace f4m_1420bdfc0
