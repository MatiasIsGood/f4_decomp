// src/f4staging/f4blk_1418e0000_9_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1418e96c0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace f4m_1418e96c0 {
// src: rebuilt from the listing and PDB layouts (PDB facts via Geiger-1 hklayout); SDK Common/Visualize/hkDebugDisplay.h:257 declares displayLitTriangle (body not in the SDK); hkColor getXAsFloat scaling per Common/Base/Types/Color/hkColor.h:52-60; light vectors (0.5,2,1) and (-3,-2,-1), 0.9/0.05/0.75 factors read from the game's constants; instance bound as extern DAT_145b07bc8 (hkSingleton<hkDebugDisplay>::s_instance)
// target: ?displayLitTriangle@hkDebugDisplay@@QEAAXAEBVhkVector4f@@00I@Z
// unit:   -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuCommon/Visualize/hkVisualize.h -Gd -TP
// source: Havok/Common/Visualize/hkDebugDisplay.cpp (submit form: comments, line map and layout checks left out; full header: hklayout.h)
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif
#define hkSse_floatThree DAT_142db9ea0
#define hkSse_floatHalf DAT_142db9eb0
struct _LIST_ENTRY;
struct _RTL_CRITICAL_SECTION;
struct _RTL_CRITICAL_SECTION_DEBUG;
class hkColor;
class hkCriticalSection;
class hkDebugDisplay;
class hkDebugDisplayHandler;
class hkDebugDisplay : public hkReferencedObject, public hkSingleton<hkDebugDisplay>
{
public:
	void displayLitTriangle(hkVector4f const & a, hkVector4f const & b, hkVector4f const & c, unsigned int color);
	void displayTriangle(hkVector4f const & a, hkVector4f const & b, hkVector4f const & c, unsigned int color, int id, int tag);
	hkArray<hkDebugDisplayHandler *,hkContainerHeapAllocator> m_debugDisplayHandlers;
	hkCriticalSection* m_arrayLock;
};
class hkColor
{
public:
	static unsigned int rgbFromFloats(float red, float green, float blue, float alpha);
};
extern int DAT_145b07bd0;
extern hkDebugDisplay* DAT_145b07bc8;

void hkDebugDisplay::displayLitTriangle(const hkVector4f& a, const hkVector4f& b, const hkVector4f& c, unsigned int color)
{
	hkVector4f ac; ac.setSub(c, a);
	hkVector4f ab; ab.setSub(b, a);
	hkVector4f normal; normal.setCross(ab, ac);
	if (normal.normalizeIfNotZero<3>())
	{
		float f09 = 0.9f;
		hkSimdFloat32 s09; s09.setFromFloat(f09);
		hkVector4f l0; l0.set(0.5f, 2.0f, 1.0f, 0.0f);
		l0.normalize<3>();
		l0.mul(s09);
		hkVector4f l1; l1.set(-3.0f, -2.0f, -1.0f, 0.0f);
		l1.normalize<3>();
		l1.mul(s09);
		hkVector4f col;
		col.set((float)((color >> 16) & 0xff) * (1.0f / 255.0f), (float)((color >> 8) & 0xff) * (1.0f / 255.0f), (float)(color & 0xff) * (1.0f / 255.0f), 0.0f);
		hkSimdFloat32 half = hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>();
		hkVector4f c1; c1.set(0.0f, 0.05f, 0.08f, 0.0f);
		hkVector4f c0; c0.set(0.75f, 0.75f, 0.75f, 0.0f);
		c1.mul(col);
		c0.mul(col);
		hkSimdFloat32 t1 = l1.dot<3>(normal) * half + half;
		hkSimdFloat32 t0 = l0.dot<3>(normal) * half + half;
		c1.mul(t1);
		c0.mul(t0);
		c1.add(c0);
		hkVector4f amb = col;
		float f005 = 0.05f;
		hkSimdFloat32 s005; s005.setFromFloat(f005);
		amb.mul(s005);
		c1.add(amb);
		c1.setMax(c1, hkVector4f::getConstant<HK_QUADREAL_0>());
		c1.setMin(c1, hkVector4f::getConstant<HK_QUADREAL_1>());
		float alpha = (float)(color >> 24) * (1.0f / 255.0f);
		float bb = c1.getComponent<2>().getReal();
		float gg = c1.getComponent<1>().getReal();
		float rr = c1.getComponent<0>().getReal();
		unsigned int rgb = hkColor::rgbFromFloats(rr, gg, bb, alpha);
		DAT_145b07bc8->displayTriangle(a, b, c, rgb, 0, DAT_145b07bd0);
	}
}
}   // namespace f4m_1418e96c0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
