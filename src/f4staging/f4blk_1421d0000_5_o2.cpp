// src/f4staging/f4blk_1421d0000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1421d51b0
namespace f4m_1421d51b0 {
struct Object;
struct Object2;

struct Object
{
    void* volatile m0;
    int m8;
    uint8_t padc[0x4];
    void* m10;
    void* m18;
    float m20;
    int m24;
    int m28;
    int m2c;
    int m30;
    int m34;
    int m38;
    int m3c;
    int m40;
    int m44;
    int m48;
    int m4c;
    int m50;
    int m54;
    int m58;
    int m5c;
    int m60;
    int m64;
    int m68;
    int m6c;
    int m70;
    int m74;
    int m78;
    int m7c;
    int m80;
    int m84;
    int m88;
    int m8c;
    int m90;
};

struct Object2
{
    int m0;
    int m4;
    int m8;
    int mc;
    int m10;
    int m14;
    int m18;
    int m1c;
    int m20;
    int m24;
    int m28;
    int m2c;
    int m30;
    int m34;
};

extern void* DAT_142d274a0;
extern void* DAT_142ec9870;
void FUN_14210ebf0(void*);

Object* FUN_1421d51b0(Object* apArg1, void* apArg2, void* apArg3, float apArg4, Object2* apArg5)
{
    apArg1->m0 = &DAT_142d274a0;
    (&apArg1->m0)[0] = &DAT_142ec9870;
    (&apArg1->m8)[0] = 1;
    if (apArg2 != 0)
    {
        FUN_14210ebf0(apArg2);
    }
    apArg1->m10 = apArg2;
    if (apArg3 != 0)
    {
        FUN_14210ebf0(apArg3);
    }
    apArg1->m18 = apArg3;
    (&apArg1->m20)[0] = apArg4;
    apArg1->m24 = apArg5->m0;
    apArg1->m28 = apArg5->m4;
    apArg1->m2c = apArg5->m8;
    apArg1->m30 = apArg5->mc;
    apArg1->m34 = apArg5->m10;
    apArg1->m38 = apArg5->m14;
    apArg1->m3c = apArg5->m18;
    apArg1->m40 = apArg5->m1c;
    apArg1->m44 = apArg5->m20;
    apArg1->m48 = apArg5->m24;
    apArg1->m4c = apArg5->m28;
    apArg1->m50 = apArg5->m2c;
    apArg1->m54 = apArg5->m30;
    apArg1->m58 = apArg5->m34;
    apArg1->m5c = apArg5->m0;
    apArg1->m60 = apArg5->m4;
    apArg1->m64 = apArg5->m8;
    apArg1->m68 = apArg5->mc;
    apArg1->m6c = apArg5->m10;
    apArg1->m70 = apArg5->m14;
    apArg1->m74 = apArg5->m18;
    apArg1->m78 = apArg5->m1c;
    apArg1->m7c = apArg5->m20;
    apArg1->m80 = apArg5->m24;
    apArg1->m84 = apArg5->m28;
    apArg1->m88 = apArg5->m2c;
    apArg1->m8c = apArg5->m30;
    apArg1->m90 = apArg5->m34;
    return apArg1;
}
}   // namespace f4m_1421d51b0

// @f4 0x1421d55a0
namespace f4m_1421d55a0 {
void FUN_14210ebf0(void* object);

struct CopyTarget_1421d55a0
{
    uint32_t unk00;      
    uint32_t unk04;      
    uint32_t unk08;      
    uint32_t unk0c;      
    uint32_t unk10;      
    uint32_t unk14;      
    void* unk18;         
    void* unk20;         
};

CopyTarget_1421d55a0* FUN_1421d55a0(CopyTarget_1421d55a0* destination, const CopyTarget_1421d55a0* source)
{
    destination->unk00 = source->unk00;
    destination->unk04 = source->unk04;
    destination->unk08 = source->unk08;
    destination->unk0c = source->unk0c;
    destination->unk10 = source->unk10;

    if (source->unk18 != nullptr)
        FUN_14210ebf0(source->unk18);
    destination->unk18 = source->unk18;

    if (source->unk20 != nullptr)
        FUN_14210ebf0(source->unk20);
    destination->unk20 = source->unk20;

    return destination;
}
}   // namespace f4m_1421d55a0

// @f4 0x1421d57b0
namespace f4m_1421d57b0 {
struct Object2_1421d57b0
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60(void* ptr);
};

extern Object2_1421d57b0* DAT_146577eb0;

struct Object_1421d57b0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    void* unkA8;
};

void FUN_1421d57b0(Object_1421d57b0* object)
{
    void* buffer = object->unkA8;
    void* inlineBuffer = &object->unk18;

    if (buffer != inlineBuffer)
        DAT_146577eb0->unk60(buffer);

    object->unkA8 = inlineBuffer;
    object->unk08 = 0;
}
}   // namespace f4m_1421d57b0

// @f4 0x1421d5810
namespace f4m_1421d5810 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

struct ArrayStaticBuffPOD
{
    void* pHeap;
    uint64_t Size;
    uint64_t Reserved;
    uint32_t Static[16];
    uint32_t* Data;
};

struct Manager
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060(void* current);
};

extern Manager* DAT_146577eb0;

void FUN_1421d5810(ArrayStaticBuffPOD* const object)
{
    uint32_t* current = object->Data;
    uint32_t* head = object->Static;
    if (current != head)
    {
        DAT_146577eb0->unknown060(current);
        object->Data = head;
        object->Size = 0;
    }
    else
    {
        object->Data = head;
        object->Size = 0;
    }
}
}   // namespace f4m_1421d5810

// @f4 0x1421d5870
namespace f4m_1421d5870 {
struct Object
{
    uint8_t unknown000[0x8];
    void* unknown008;
    uint8_t unknown010[0x8];
    void* unknown018;
    uint8_t unknown020[0x1f8];
    void* unknown218;
};

struct Manager
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060(void* current);
};

extern "C" Manager* DAT_146577eb0;

void FUN_1421d5870(Object* object)
{
    void* current = object->unknown218;
    void* head = &object->unknown018;
    if (current != head)
    {
        DAT_146577eb0->unknown060(current);
        object->unknown218 = head;
        object->unknown008 = 0;
    }
    else
    {
        object->unknown218 = head;
        object->unknown008 = 0;
    }
}
}   // namespace f4m_1421d5870

// @f4 0x1421d58d0
namespace f4m_1421d58d0 {
struct Object2_1421d58d0
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60(void* ptr);
};

extern Object2_1421d58d0* DAT_146577eb0;

struct Object_1421d58d0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint8_t inlineBuffer[0x300];
    void* buffer;               
};

void FUN_1421d58d0(Object_1421d58d0* object)
{
    void* buffer = object->buffer;
    void* inlineBuffer = &object->inlineBuffer[0];

    if (buffer != inlineBuffer)
        DAT_146577eb0->unk60(buffer);

    object->buffer = inlineBuffer;
    object->unk08 = 0;
}
}   // namespace f4m_1421d58d0

// @f4 0x1421d5990
namespace f4m_1421d5990 {
struct Object;

struct Object
{
    uint8_t pad0[0x18];
    unsigned char m18; // +0x18
    uint8_t pad19[0x17];
    unsigned char m30; // +0x30
};

void FUN_1420672e0(void*);
void FUN_1420674f0(void*);
void FUN_14210ead0(void*);

void FUN_1421d5990(Object* apArg1)
{
    FUN_1420674f0(&apArg1->m30);
    FUN_1420672e0(&apArg1->m18);
    FUN_14210ead0(apArg1);
}
}   // namespace f4m_1421d5990

// @f4 0x1421d5a20
namespace f4m_1421d5a20 {
extern uint8_t DAT_142ec96e0;
extern uint8_t DAT_142ec96f0;
extern uint8_t DAT_142ec95f0;

void FUN_14236ee60(void* p);
void FUN_14210ead0(void* p);

struct Object_1421d5a20 {
    void* vtable;      
    void* unk08;       
    void* unk10;       
    void* unk18;       
    void* unk20;       
};

void FUN_1421d5a20(Object_1421d5a20* object)
{
    object->vtable = &DAT_142ec96e0;
    object->unk10 = &DAT_142ec96f0;
    FUN_14236ee60(&object->unk18);
    object->unk10 = &DAT_142ec95f0;
    FUN_14210ead0(object);
}
}   // namespace f4m_1421d5a20

// @f4 0x1421d5a70
namespace f4m_1421d5a70 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
    void* m18; // +0x18
};

void FUN_14210ead0(void*);
void FUN_14210ec90(void*);

void FUN_1421d5a70(Object* apArg1)
{
    if (apArg1->m18 != 0)
    {
        FUN_14210ec90(apArg1->m18);
    }
    if (apArg1->m10 != 0)
    {
        FUN_14210ec90(apArg1->m10);
    }
    FUN_14210ead0(apArg1);
}
}   // namespace f4m_1421d5a70

// @f4 0x1421d5b50
namespace f4m_1421d5b50 {
struct Object
{
    uint8_t unknown000[0x190];
    void* unknown190;
    uint8_t unknown198[0x8];
    uint8_t unknown1a0;
    uint8_t unknown1a1[0x8f];
    void* unknown230;
};

struct Manager
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060(void* current);
};

extern Manager* DAT_146577eb0;

void FUN_1421d5b50(Object* object)
{
    void* current = object->unknown230;
    void* head = &object->unknown1a0;
    if (current != head)
    {
        DAT_146577eb0->unknown060(current);
        object->unknown230 = head;
        object->unknown190 = 0;
    }
    else
    {
        object->unknown230 = head;
        object->unknown190 = 0;
    }
}
}   // namespace f4m_1421d5b50

// @f4 0x1421d5bc0
namespace f4m_1421d5bc0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
    unsigned char m18; // +0x18
    uint8_t pad19[0xf];
    void* m28; // +0x28
    uint8_t pad30[0x10];
    void* m40; // +0x40
    uint8_t pad48[0x10];
    void* m58; // +0x58
    void* m60; // +0x60
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object2* DAT_146577eb0;
extern unsigned char DAT_142ec95f0[];
extern unsigned char DAT_142ec96e0[];
extern unsigned char DAT_142ec96f0[];
extern unsigned char DAT_142ec97f0[];
extern unsigned char DAT_142ec9800[];
void FUN_14210ead0(void*);
void FUN_14210ec90(void*);
void FUN_14236ee60(void*);

void FUN_1421d5bc0(Object* apArg1)
{
    apArg1->m0 = DAT_142ec97f0;
    apArg1->m10 = DAT_142ec9800;
    if (apArg1->m60 != 0)
    {
        FUN_14210ec90(apArg1->m60);
    }
    if (apArg1->m58 != 0)
    {
        FUN_14210ec90(apArg1->m58);
    }
    DAT_146577eb0->vf12(apArg1->m40);
    DAT_146577eb0->vf12(apArg1->m28);
    apArg1->m0 = DAT_142ec96e0;
    apArg1->m10 = DAT_142ec96f0;
    FUN_14236ee60(&apArg1->m18);
    apArg1->m10 = DAT_142ec95f0;
    FUN_14210ead0(apArg1);
}
}   // namespace f4m_1421d5bc0

// @f4 0x1421d5c70
namespace f4m_1421d5c70 {
// src: PC_PDB_2019 0x1421d5c70
namespace Scaleform
{
	class Unnamed_1421d5c70;
	void FUN_14210ec90(void* apObject);

	template <typename T>
	class Ptr
	{
	public:
		T* m_p;

		const Ptr& operator=(T& arObject);
	};

	template <typename T>
	const Ptr<T>& Ptr<T>::operator=(T& arObject)
	{
		if (m_p != 0)
			FUN_14210ec90(m_p);
		m_p = &arObject;
		return *this;
	}

	template class Ptr<Unnamed_1421d5c70>;
}
}   // namespace f4m_1421d5c70

// @f4 0x1421d5cb0
namespace f4m_1421d5cb0 {
// src: PC_PDB_2019 0x1421d5cb0
namespace Scaleform
{
	class Unnamed_1421d5cb0;
	void FUN_14210ec90(void* apObject);

	template <typename T>
	class Ptr
	{
	public:
		T* m_p;

		const Ptr& operator=(T& arObject);
	};

	template <typename T>
	const Ptr<T>& Ptr<T>::operator=(T& arObject)
	{
		if (m_p != 0)
			FUN_14210ec90(m_p);
		m_p = &arObject;
		return *this;
	}

	template class Ptr<Unnamed_1421d5cb0>;
}
}   // namespace f4m_1421d5cb0

// @f4 0x1421d5cf0
namespace f4m_1421d5cf0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void FUN_14210ebf0(void*, void*);
void FUN_14210ec90(void*);

void* FUN_1421d5cf0(Object* apArg1, void* apArg2)
{
    if (apArg2 != 0)
    {
        FUN_14210ebf0(apArg2, apArg2);
    }
    if (apArg1->m0 != 0)
    {
        FUN_14210ec90(apArg1->m0);
    }
    apArg1->m0 = apArg2;
    return apArg1;
}
}   // namespace f4m_1421d5cf0

// @f4 0x1421d5f44
namespace f4m_1421d5f44 {
namespace Scaleform {
namespace Render {

struct MeshProvider_KeySupportPrimaryBase_1421d5f44 {
    virtual ~MeshProvider_KeySupportPrimaryBase_1421d5f44();
    char pad[0x8];
};

struct MeshProvider_KeySupportSecondaryBase_1421d5f44 {
    virtual ~MeshProvider_KeySupportSecondaryBase_1421d5f44();
};

class MeshProvider_KeySupport : public MeshProvider_KeySupportPrimaryBase_1421d5f44, public MeshProvider_KeySupportSecondaryBase_1421d5f44 {
public:
    // src: RTTI 0x1421d5f44
    virtual ~MeshProvider_KeySupport();
};

} // namespace Render
} // namespace Scaleform

template <class T>
void InstantiateVtable_1421d5f44() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_1421d5f44<Scaleform::Render::MeshProvider_KeySupport>();
}   // namespace f4m_1421d5f44

// @f4 0x1421d5f50
namespace f4m_1421d5f50 {
namespace Scaleform
{
    // src: reasoned from the reference count and the MeshProvider_KeySupport base symbols.
    class RefCountImpl
    {
    public:
        virtual ~RefCountImpl();
        int RefCount;
    };

    template <class C, int Stat>
    class RefCountBase : public RefCountImpl
    {
    };

    namespace Render
    {
        class MeshProvider
        {
        public:
            virtual ~MeshProvider();
        };

        // src: PC_PDB_2019 0x1421d5f50
        // Destruction through MeshProvider adjusts to the complete object.
        class MeshProvider_RCImpl : public RefCountBase<MeshProvider_RCImpl, 2>, public MeshProvider
        {
        public:
            virtual ~MeshProvider_RCImpl();
        };

        // src: reasoned from the construction of a reference-counted provider.
        template <class T>
        inline T* CreateProvider()
        {
            return new T;
        }

        template MeshProvider_RCImpl* CreateProvider<MeshProvider_RCImpl>();
    }
}
}   // namespace f4m_1421d5f50

// @f4 0x1421d5f5c
namespace f4m_1421d5f5c {
struct ThunkPrimaryBase_1421d5f5c {
    virtual ~ThunkPrimaryBase_1421d5f5c();
    virtual void FUN_1421d6230();
    char pad[0x8];
};

struct ThunkSecondaryBase_1421d5f5c {
    virtual void FUN_1421d6230();
};

class ThunkOwner_1421d5f5c : public ThunkPrimaryBase_1421d5f5c, public ThunkSecondaryBase_1421d5f5c {
public:
    // src: REASONED 0x1421d5f5c
    virtual void FUN_1421d6230();
};

template <class T>
void InstantiateVtable_1421d5f5c() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_1421d5f5c<ThunkOwner_1421d5f5c>();
}   // namespace f4m_1421d5f5c

// @f4 0x1421d5f70
namespace f4m_1421d5f70 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* DAT_146577eb0;
void FUN_14210ead0(void*, int);

void* FUN_1421d5f70(void* apArg1, int apArg2)
{
    FUN_14210ead0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1421d5f70

// @f4 0x1421d5fb0
namespace f4m_1421d5fb0 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* DAT_146577eb0;
void FUN_14210ead0(void*, int);

void* FUN_1421d5fb0(void* apArg1, int apArg2)
{
    FUN_14210ead0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1421d5fb0

// @f4 0x1421d5ff0
namespace f4m_1421d5ff0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x18];
    unsigned char m18; // +0x18
    uint8_t pad19[0x17];
    unsigned char m30; // +0x30
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object2* DAT_146577eb0;
void FUN_1420672e0(void*);
void FUN_1420674f0(void*, int);
void FUN_14210ead0(void*);

void* FUN_1421d5ff0(Object* apArg1, int apArg2)
{
    FUN_1420674f0(&apArg1->m30, apArg2);
    FUN_1420672e0(&apArg1->m18);
    FUN_14210ead0(apArg1);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1421d5ff0
