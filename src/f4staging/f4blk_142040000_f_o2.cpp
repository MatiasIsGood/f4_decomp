// src/f4staging/f4blk_142040000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x14204f140
namespace f4m_14204f140 {
namespace Scaleform
{
namespace Render
{

template<typename T>
class Matrix2x4
{
public:
    // Multiplies m in before this matrix (this = this * m).
    // src: PC_PDB_2019 0x14204f140
    Matrix2x4& Prepend(const Matrix2x4& m)
    {
        T sx = M[0][0];
        T shx = M[0][1];
        T shy = M[1][0];
        T sy = M[1][1];

        M[0][0] = sx * m.M[0][0] + shx * m.M[1][0];
        M[1][0] = shy * m.M[0][0] + sy * m.M[1][0];
        M[0][1] = sx * m.M[0][1] + shx * m.M[1][1];
        M[1][1] = shy * m.M[0][1] + sy * m.M[1][1];
        M[1][2] = 0;
        M[0][2] = 0;
        M[0][3] = sx * m.M[0][3] + shx * m.M[1][3] + M[0][3];
        M[1][3] = shy * m.M[0][3] + sy * m.M[1][3] + M[1][3];
        return *this;
    }

    T M[2][4];
};

template Matrix2x4<float>& Matrix2x4<float>::Prepend(const Matrix2x4<float>& m);

}
}
}   // namespace f4m_14204f140

// @f4 0x14204f220
namespace f4m_14204f220 {
struct SFRendererInitializedEvent;

template <class T>
class BSTEventSink;

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    void RemoveFast(unsigned int aiIndex, unsigned int aiHowMany);
};

// src: PC_PDB_2019 0x14204f220
template <>
void BSTArray<BSTEventSink<SFRendererInitializedEvent>*, BSTArrayHeapAllocator>::RemoveFast(unsigned int aiIndex, unsigned int aiHowMany)
{
    unsigned int tailCount = size - aiIndex - aiHowMany;
    unsigned int moveCount = tailCount < aiHowMany ? tailCount : aiHowMany;
    MoveItems(data, aiIndex, size - moveCount, moveCount, sizeof(BSTEventSink<SFRendererInitializedEvent>*));
    size -= aiHowMany;
}
}   // namespace f4m_14204f220

// @f4 0x14204f2c0
namespace f4m_14204f2c0 {
struct Object;

struct Object
{
    uint8_t pad0[0x18];
    void* m18; // +0x18
};

void FUN_14210ebf0(void*, void*);
void FUN_14210ec90(void*);

void FUN_14204f2c0(Object* apArg1, void* apArg2)
{
    if (apArg2 != 0)
    {
        FUN_14210ebf0(apArg2, apArg2);
    }
    if (apArg1->m18 != 0)
    {
        FUN_14210ec90(apArg1->m18);
    }
    apArg1->m18 = apArg2;
}
}   // namespace f4m_14204f2c0

// @f4 0x14204f490
namespace f4m_14204f490 {
// src: PC_PDB_2019 0x14204f490

namespace Scaleform
{
	namespace Render
	{
		class MappedTextureBase
		{
		public:
			virtual ~MappedTextureBase();
		};

		class MappedTexture : public MappedTextureBase
		{
		};

		class TextureManager
		{
		public:
			virtual ~TextureManager();

		private:
			// State of the shared texture manager below the Direct3D 11 members.
			unsigned __int8 State[168]; // 0x08
		};

		namespace D3D1x
		{
			class TextureManager : public Scaleform::Render::TextureManager
			{
			public:
				virtual MappedTextureBase& getDefaultMappedTexture();

			private:
				void*         pDevice;        // 0xB0
				void*         pDeviceContext; // 0xB8
				MappedTexture MappedTexture0; // 0xC0
			};
		}
	}
}

Scaleform::Render::MappedTextureBase& Scaleform::Render::D3D1x::TextureManager::getDefaultMappedTexture()
{
	return MappedTexture0;
}
}   // namespace f4m_14204f490

// @f4 0x14204f4a0
namespace f4m_14204f4a0 {
// Constant affirmative answer for the interior-cell world location query.
bool FUN_14204f4a0()
{
    return true;
}
}   // namespace f4m_14204f4a0

// @f4 0x14204f4b0
namespace f4m_14204f4b0 {
extern uint8_t DAT_1461e0900[];
extern void FUN_141d0b390(uint64_t);
extern void FUN_141d0b3b0(uint64_t);
extern uint64_t FUN_14213d990(uint64_t, uint64_t, uint64_t, uint64_t);

uint64_t FUN_14204f4b0(uint64_t argument1,uint64_t argument2,uint32_t argument3,uint32_t argument4)
{
  uint64_t value1;

  FUN_141d0b390((uint64_t)(DAT_1461e0900));
  value1 = FUN_14213d990((uint64_t)(argument1), (uint64_t)(argument2), (uint64_t)(argument3), (uint64_t)(argument4));
  FUN_141d0b3b0((uint64_t)(DAT_1461e0900));
  return value1;
}
}   // namespace f4m_14204f4b0

// @f4 0x14204f520
namespace f4m_14204f520 {
struct Object;
struct Object2;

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
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21(Object2*, int, int);
};

struct Object2
{
    uint8_t pad0[0x3c];
    unsigned char m3c; // +0x3c
};


void FUN_14204f520(Object* apArg1, Object2* apArg2)
{
    apArg1->vf21(apArg2, 0, apArg2->m3c);
}
}   // namespace f4m_14204f520

// @f4 0x14204f540
namespace f4m_14204f540 {
extern void* DAT_1461e0900;

void FUN_141d0b390(void* state);
void FUN_14213de00(void* self, void* arg, uint8_t flag);
void FUN_141d0b3b0(void* state);

void FUN_14204f540(void* self, void* arg, uint8_t flag)
{
    uint8_t savedFlag = flag;
    void* savedArg = arg;

    FUN_141d0b390(&DAT_1461e0900);
    FUN_14213de00(self, savedArg, savedFlag);
    FUN_141d0b3b0(&DAT_1461e0900);
}
}   // namespace f4m_14204f540

// @f4 0x14204ffd0
namespace f4m_14204ffd0 {
struct Object_14204ffd0;
struct Object2_14204ffd0;

struct Object_14204ffd0
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    void* m18; // +0x18
};

struct Object2_14204ffd0
{
    void* m0; // +0x0
};

extern int DAT_1438cce00;
extern unsigned char DAT_142eaee80[];
extern unsigned char DAT_1438cc980[];
Object_14204ffd0* FUN_141b0efd0(void*, int, int, int);
void* FUN_141b0f450(void*, void*);
void* FUN_1420502b0(Object_14204ffd0*);

void* FUN_14204ffd0(Object2_14204ffd0* apArg1)
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    Object_14204ffd0* result2 = (Object_14204ffd0*)(FUN_141b0efd0(DAT_1438cc980, 0 + 0x20, 0, 0));
    if (result2 != 0)
    {
        FUN_1420502b0(result2);
        result2->m18 = 0;
        result2->m0 = DAT_142eaee80;
        apArg1->m0 = result2;
        return apArg1;
    }
    apArg1->m0 = 0;
    return apArg1;
}
}   // namespace f4m_14204ffd0
