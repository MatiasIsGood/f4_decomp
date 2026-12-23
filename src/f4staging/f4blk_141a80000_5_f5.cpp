// src/f4staging/f4blk_141a80000_5_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141a85660
namespace f4m_141a85660 {
// src: PC_PDB_2019 0x141a85660
namespace hkVector2Util
{
	hkResult convexHullIndices(const hkArrayBase<hkVector2f>& points, hkArrayBase<int>& indicesOut);

	hkFloat32 computeObb(const hkArrayBase<hkVector2f>& points, hkVector2f& centerOut, hkVector2f& e0Out, hkVector2f& e1Out, hkResult& resOut)
	{
		hkArray<int> hullIndices;
		hkResult hullIndicesRes = hullIndices.reserve(points.getSize() + 1);
		if (hullIndicesRes != HK_SUCCESS)
		{
			resOut = HK_FAILURE;
			return 0.0f;
		}

		{
			hkResult cvxHullRes = convexHullIndices(points, hullIndices);
			if (cvxHullRes != HK_SUCCESS)
			{
				resOut = HK_FAILURE;
				return 0.0f;
			}
		}

		hullIndices.popBack();

		hkFloat32 minArea = 3.40282e+38f;

		for (int i = 0, j = hullIndices.getSize() - 1; i < hullIndices.getSize(); j = i, i++)
		{
			hkVector2f e0; e0.setSub(points[hullIndices[i]], points[hullIndices[j]]);
			if (e0.normalizeWithLength() == 0.f)
				continue;

			hkVector2f e1; e1.setPerp(e0);

			hkFloat32 min0 = 0.f, min1 = 0.f, max0 = 0.f, max1 = 0.f;
			for (int k = 0; k < hullIndices.getSize(); k++)
			{
				hkVector2f d; d.setSub(points[hullIndices[k]], points[hullIndices[j]]);
				hkFloat32 dot = d.dot(e0);
				if (dot < min0) min0 = dot;
				if (dot > max0) max0 = dot;
				dot = d.dot(e1);
				if (dot < min1) min1 = dot;
				if (dot > max1) max1 = dot;
			}
			hkFloat32 area = (max0 - min0) * (max1 - min1);

			if (area < minArea)
			{
				minArea = area;
				hkVector2f v;
				v.x = (min0 + max0) * e0.x + (min1 + max1) * e1.x;
				v.y = (min0 + max0) * e0.y + (min1 + max1) * e1.y;
				centerOut.setAddMul(points[hullIndices[j]], v, 0.5f);
				e0Out.setMul(e0, (max0 - min0) * 0.5f);
				e1Out.setMul(e1, (max1 - min1) * 0.5f);
			}
		}

		resOut = HK_SUCCESS;
		return minArea;
	}
}
}   // namespace f4m_141a85660
