// src/f4staging/f4blk_142910000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>
#include <algorithm>
#include <math.h>
#include <emmintrin.h>

// @f4 0x142916190
namespace f4m_142916190 {
struct PackedTree {
    int count;
    const unsigned* nodes;
    const unsigned* ranks;

    unsigned char axis(int index) const {
        const unsigned word = nodes[static_cast<__int64>(index * 2) >> 5];
        return static_cast<unsigned char>((word >> ((index & 15) * 2)) & 3);
    }
};

int FUN_1428e3630(const PackedTree*, int);

struct TreeEntry {
    float low[3];
    int node;
    float high[3];
    unsigned char level, axis, faceMask, reserved;
    int side, tag;

    float midpoint(int dimension) const {
        return (high[dimension] + low[dimension]) * 0.5f;
    }
};

struct ChildTags {
    int right, left;
};

struct SplitTreeData {
    PackedTree topology;
    const char* splitBase;
    unsigned splitOffset;
    int splitCapacity, splitCount, nodeCount;
};

struct TreeStack {
    SplitTreeData tree;
    int top;
    TreeEntry entries[40];

    TreeEntry& current() { return entries[top]; }

    void pushChildren(int rightNode, int leftTag, int rightTag) {
        setChild(entries[top], rightNode, 2, rightTag);
        setChild(entries[top + 1], rightNode - 1, 1, leftTag);
        ++top;
    }

    void setChild(TreeEntry& entry, int node, int side, int tag) {
        entry.node = node;
        entry.axis = tree.topology.axis(node);
        entry.side = side;
        entry.tag = tag;
    }
};

void FUN_1429106a0(TreeStack*, int, float, bool, int, int);

static bool emptyTag(unsigned value) {
    const unsigned short bits = static_cast<unsigned short>(value);
    return (bits & 0x7fff) == 0;
}
static bool leafTag(unsigned value) {
    const unsigned short bits = static_cast<unsigned short>(value);
    return (bits & 0x8000) == 0;
}
static unsigned short leftTag(unsigned bits) { return bits & 0x3fff; }
static unsigned short rightTag(unsigned bits) { return static_cast<unsigned short>(leftTag(bits) + 1); }

struct CellTreeWalk {
    void* context;
    float eye[3];
    bool direction[3], perspective;
    unsigned* active;
    SplitTreeData tree;
    const unsigned short* tags;
    int tagCapacity, tagCount;
    TreeStack stack;

    bool tagEmpty(int index) const { return emptyTag(tags[index]); }
};

static void clearBit(unsigned* words, int index) {
    words[static_cast<__int64>(index) >> 5] &= ~(1u << (index & 31));
}

int FUN_142916190(CellTreeWalk& walk, int& outNode) {
    while (walk.stack.top != -1) {
        TreeStack& stack = walk.stack;
        const int tagIndex = stack.current().tag;
        const unsigned tag = walk.tags[tagIndex];

        if (emptyTag(tag)) {
            // Clear each leaf in this subtree before resuming the outer traversal.
            const int stop = walk.stack.top - 1;
            while (walk.stack.top > stop) {
                TreeEntry& item = stack.entries[stack.top];
                const unsigned skipped = walk.tags[item.tag];
                if (leafTag(skipped)) {
                    clearBit(walk.active, item.node);
                    --stack.top;
                } else {
                    const ChildTags children = { rightTag(skipped), leftTag(skipped) };
                    stack.pushChildren(2 * FUN_1428e3630(&stack.tree.topology, item.node),
                                       children.left, children.right);
                }
            }
        } else if (leafTag(tag)) {
            outNode = stack.entries[stack.top].node;
            return tagIndex;
        } else {
            const TreeEntry& entry = stack.current();
            const float split = entry.node < walk.tree.splitCount
                ? reinterpret_cast<const float*>(walk.tree.splitBase + walk.tree.splitOffset)[entry.node]
                : entry.midpoint(entry.axis);

            const int right = rightTag(tag);
            bool leftFirst = false;
            if (walk.tagEmpty(right)) {
                leftFirst = true;
            } else if (!walk.tagEmpty(leftTag(tag))) {
                const int axis = stack.current().axis;
                leftFirst = walk.perspective ? split > walk.eye[axis] : walk.direction[axis];
            }

            FUN_1429106a0(&stack, 3, split, leftFirst, leftTag(tag), right);
        }
    }
    return 0;
}
}   // namespace f4m_142916190

// @f4 0x142916410
namespace f4m_142916410 {
// src: PDB 1.10.155 (function name, class names)
// The layouts below are the smallest stand-ins this function touches; they are not proven against the full types.
namespace Umbra
{
	template <class T>
	T& field(void* base, size_t offset);

	template <class T, class Index>
	class DoublyLinkedList
	{
	public:
		T* m_links;
		Index* m_first;

		T& at(Index index) { return field<T>(m_links, size_t(T::stride) * index); }

		void remove(Index item)
		{
			T& node = at(item);
			at(node.prev).next = node.next;
			at(node.next).prev = node.prev;
		}

		Index removeFirst()
		{
			Index item = *m_first;
			if (item)
				remove(item);
			return item;
		}


	};

	// Only a prefix of each record is known. Strides are in bytes.
	template <class T>
	T& field(void* base, size_t offset)
	{
		return *reinterpret_cast<T*>(static_cast<unsigned char*>(base) + offset);
	}

	struct RelativeOffset
	{
		unsigned int m_offset;
		bool isNull() const { return m_offset == 0; }
		RelativeOffset operator+(unsigned int bytes) const { RelativeOffset result = { m_offset + bytes }; return result; }
	};

	struct Range
	{
		unsigned int start;
		unsigned int count;
	};

	typedef int PlaneValues[4];

	// Cell bounds packed relative to the tile's bounds (unpacked by PackedAABB::unpack).
	struct PackedAABB
	{
		unsigned short mn[3];
		unsigned short mx[3];
	};

	class PortalCuller
	{
	public:
		class CellData
		{
		public:
			enum { stride = 24 };
			unsigned short prev;
			unsigned short next;
			unsigned short portal;
		};

		// One cell of the tile's cell table: 36 bytes, copied whole (as in ImpTile::getPortalDataSize and CellGraphTraversal::cellBounds).
		// portals, bitIndex and bounds are read elsewhere in the game; objects and flags are named stand-ins (never read in this build).
		struct CellNode
		{
			Range portals;
			Range objects;
			unsigned int bitIndex;
			unsigned int flags;
			PackedAABB bounds;
			Range getPortals() const
			{
				return portals;
			}
		};

		struct PortalEntry
		{
			enum { stride = 16 };
			unsigned int flags;
			unsigned short distance;
			unsigned short target;
		};

	private:
		// src: PDB 1.10.155 (function name)
		unsigned short nextCellToProcess(DoublyLinkedList<CellData, unsigned short>& list);

		CellData* cells() { return field<CellData*>(this, 0x9a8); }
		unsigned short* states() { return reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(this) + 0xc80); }
		char* entryBlock() { return field<char*>(this, 0xb68); }
		int& budget() { return field<int>(this, 0x1c80); }
		void* m_context;
		void* m_settings;
	};

	unsigned short PortalCuller::nextCellToProcess(DoublyLinkedList<CellData, unsigned short>& list)
	{
		unsigned short cell = list.removeFirst();
		if (!cell)
			return 0;

		--budget();
		int currentCell = field<int>(this, 0xb78);
		if (budget())
		{
			int remaining = budget();
			for (;;)
			{
				const size_t cellOffset = size_t(CellData::stride) * cell;
				int index = field<CellData>(cells(), cellOffset).portal;
				CellNode info = *(const CellNode*)(field<const char*>(this, 0xbe8) + static_cast<ptrdiff_t>(index) * field<int>(this, 0xc08));
				Range r = info.getPortals();
				RelativeOffset offset = field<RelativeOffset>(entryBlock(), 0x3c) + r.start * PortalEntry::stride;
				int count = r.count;
				const PortalEntry* portal = offset.isNull() ? 0 : (const PortalEntry*)(entryBlock() + offset.m_offset);
				if (!portal)
					count = 0;
				_mm_prefetch((const char*)portal, _MM_HINT_T0);

				bool found = false;
				while (count)
				{
					count--;
					const PortalEntry* current = portal;
					portal = reinterpret_cast<const PortalEntry*>(reinterpret_cast<const char*>(portal) + PortalEntry::stride);
					_mm_prefetch((const char*)portal, _MM_HINT_T0);
					unsigned int flags = current->flags;
					bool enabled = !((flags >> 28) & 1);
					if (!enabled)
						break;
					if ((int)(flags & 0x3FFFFFF) != currentCell)
						break;

					int bits = flags >> 29;
					int plane = (bits >> 1) & 3;
					int side = bits & 1;
					bool changed;
					if (!field<unsigned char>(m_settings, 0x561))
					{
						side--;
						changed = ((field<PlaneValues>(this, 0xb10)[plane] - current->distance) ^ side) - side > field<PlaneValues>(this, 0xb20)[plane];
					}
					else
						changed = side != field<PlaneValues>(this, 0x14c)[static_cast<unsigned int>(plane)];

					bool forced = (flags >> 27) & 1;
					if (!changed && !forced)
						continue;
					int target = current->target;
					if ((states()[target] & 0xC000) != 0x8000)
						continue;

					CellData& head = list.at(0);
					CellData& queued = list.at(cell);
					queued.prev = head.prev;
					queued.next = 0;
					list.at(head.prev).next = cell;
					head.prev = cell;
					CellData& currentNode = field<CellData>(cells(), cellOffset);
					states()[currentNode.portal] = cell | 0xC000;
					cell = states()[target] & 0x3FFF;
					list.remove(cell);
					int& visited = field<int>(field<void*>(m_context, 0x68), 0x10);
					visited = std::max(visited, 0) + 1;
					found = true;
					break;
				}
				if (!found || !--remaining)
					break;
			}
		}

		for (unsigned short index = *list.m_first; index; index = list.at(index).prev)
		{
			unsigned short& state = states()[field<CellData>(cells(), size_t(CellData::stride) * index).portal];
			if ((state & 0xC000) == 0x8000)
				break;
			state = index | 0x8000;
		}
		return cell;
	}
}
}   // namespace f4m_142916410

// @f4 0x142916cb0
namespace f4m_142916cb0 {
struct UmbraVisVec3 {
	float x;
	float y;
	float z;

	const float& operator[](int i) const { return (&x)[i]; }
	inline float dot(const UmbraVisVec3& other) const { return x * other.x + y * other.y + z * other.z; }
};

struct UmbraVisPlane {
	UmbraVisVec3 normal;
	float dist;

	const float& operator[](int i) const { return (&normal.x)[i]; }
};

struct UmbraVisFace {
	int offset;
	unsigned int base;
};

struct UmbraVisEntry {
	UmbraVisFace faces[6];
	UmbraVisVec3 pos;
	int pad;
};

struct UmbraVisMap {
	UmbraVisEntry* entries;
	unsigned int* nibbles;
	unsigned short* halfFloats;
	int stride;

	bool TestPlaneVisibility(int index, const UmbraVisVec3& dir, const UmbraVisPlane& plane) const; // src: reasoned Umbra cubemap visibility test against plane
};

bool UmbraVisMap::TestPlaneVisibility(int index, const UmbraVisVec3& dir, const UmbraVisPlane& plane) const { // src: reasoned Umbra cubemap visibility test against plane
	const UmbraVisEntry& entry = entries[index];
	float z = dir.z;
	float y = dir.y;
	float x = dir.x;
	int absBits[3];
	absBits[0] = (*(const int*)&x) & 0x7fffffff;
	absBits[1] = (*(const int*)&y) & 0x7fffffff;
	absBits[2] = (*(const int*)&z) & 0x7fffffff;
	int majorAxis = (absBits[0] >= absBits[1]) ? ((absBits[0] >= absBits[2]) ? 0 : 2) : ((absBits[1] < absBits[2]) ? 2 : 1);

	int u, v, faceIdx;
	int axis1 = (1 << majorAxis) & 3;
	if (absBits[majorAxis] == 0) {
		u = 0;
		v = 0;
		faceIdx = 0;
	} else {
		// Q14: scalar _mm_set_ss wrappers and CSE'd reciprocal keep entry in r11 and dir in rbx with exact XMM allocation
		float majorAbs = (float)fabs(_mm_cvtss_f32(_mm_set_ss(dir[majorAxis])));
		faceIdx = (majorAxis * 2) | (~((*(const unsigned int*)&dir[majorAxis]) >> 31) & 1);
		u = (int)((_mm_cvtss_f32(_mm_set_ss(8.0f)) / majorAbs) * dir[axis1] + 8.0f);
		int axis2 = (1 << axis1) & 3;
		v = (int)((_mm_cvtss_f32(_mm_set_ss(8.0f)) / majorAbs) * dir[axis2] + 8.0f);
	}

	float dot = plane.normal.dot(entry.pos) + plane.dist;
	int cellIdx = ((v << 4) + u) * stride + entry.faces[faceIdx].offset;
	int bitOffset = cellIdx << 2;
	unsigned char nibble = (unsigned char)((nibbles[bitOffset >> 5] >> (bitOffset & 0x1f)) & 0xf);
	unsigned short halfVal = (halfFloats + entry.faces[faceIdx].base)[nibble];
	unsigned int val32 = ((unsigned int)halfVal) << 16;
	float threshold = *(const float*)&val32;
	return threshold > (float)fabs(dot * plane[(faceIdx >> 1) & 3]);
}
}   // namespace f4m_142916cb0

// @f4 0x142916e70
namespace f4m_142916e70 {
extern "C" {
extern __declspec(align(16)) const float DAT_142c66b00[4], DAT_142d51e80[4], DAT_14309b9d0[4];
extern const __m128i DAT_142c49190, DAT_142ea1ca0;
}
namespace Umbra {
class Vector4i {
  public:
    int x, y, z, w;
};
struct VQuad {
    __m128 x, y, w, extrusion;
};
class Transformer {
    __m128 matrix[4];
    __m128 clipColumns[4];

  public:
    unsigned char frustumState[0x434];
    bool mirrored;
    void transformPortal(Vector4i &rect, VQuad &quad, const __m128 &boxMin, const __m128 &boxMax,
                         int face, bool clipNear, const Vector4i &clip) const;
};
static __forceinline __m128 select(__m128 condition, __m128 yes, __m128 no) {
    return _mm_or_ps(_mm_and_ps(condition, yes), _mm_andnot_ps(condition, no));
}
static __forceinline __m128 safeReciprocal(__m128 w) {
    return _mm_rcp_ps(select(_mm_cmpeq_ps(_mm_setzero_ps(), w), _mm_set1_ps(1.0f), w));
}
static __forceinline __m128 minimumXY(__m128 x, __m128 y) {
    return _mm_min_ps(_mm_unpacklo_ps(x, y), _mm_unpackhi_ps(x, y));
}
static __forceinline __m128 maximumXY(__m128 x, __m128 y) {
    return _mm_max_ps(_mm_unpacklo_ps(x, y), _mm_unpackhi_ps(x, y));
}
struct ClipMask {
    __m128 above, below;
};
static __forceinline ClipMask clipMask(const __m128 &component, const __m128 weight,
                                       const __m128 negative) {
    ClipMask m;
    m.above = _mm_cmplt_ps(negative, component);
    m.below = _mm_cmplt_ps(component, weight);
    return m;
}
// src: REASONED Projects an extruded portal into a screen rectangle.
void Transformer::transformPortal(Vector4i &rect, VQuad &quad, const __m128 &boxMin,
                                  const __m128 &boxMax, int face, bool clipNear,
                                  const Vector4i &clip) const {
    __m128 origin =
        _mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(boxMin, boxMin, 0xaa), clipColumns[2]), clipColumns[3]);
    origin = _mm_add_ps(origin, _mm_mul_ps(_mm_shuffle_ps(boxMin, boxMin, 0x55), clipColumns[1]));
    origin = _mm_add_ps(origin, _mm_mul_ps(_mm_shuffle_ps(boxMin, boxMin, 0), clipColumns[0]));
    const __m128 extent = _mm_sub_ps(boxMax, boxMin);
    const __m128 dx = _mm_mul_ps(_mm_shuffle_ps(extent, extent, 0), clipColumns[0]);
    const __m128 dy = _mm_mul_ps(_mm_shuffle_ps(extent, extent, 0x55), clipColumns[1]);
    const __m128 dz = _mm_mul_ps(_mm_shuffle_ps(extent, extent, 0xaa), clipColumns[2]);
    __m128 across, up, depth;
    switch ((face >> 1) & 3) {
    case 0:
        depth = dx;
        across = dy;
        up = dz;
        break;
    case 1:
        depth = dy;
        across = dz;
        up = dx;
        break;
    default:
        depth = dz;
        across = dx;
        up = dy;
        break;
    }
    if ((face & 1) != mirrored) {
        __m128 swap = up;
        up = across;
        across = swap;
    }
    quad.extrusion = depth;
    const __m128 right = _mm_add_ps(across, origin);
    const __m128 diagonal = _mm_add_ps(right, up);
    const __m128 top = _mm_add_ps(up, origin);
    const __m128 lowB = _mm_unpacklo_ps(right, top);
    const __m128 lowA = _mm_unpacklo_ps(origin, diagonal);
    const __m128 highB = _mm_unpackhi_ps(right, top);
    const __m128 highA = _mm_unpackhi_ps(origin, diagonal);
    const __m128 x = _mm_unpacklo_ps(lowA, lowB);
    const __m128 y = _mm_unpackhi_ps(lowA, lowB);
    const __m128 z = _mm_unpacklo_ps(highA, highB);
    const __m128 w = _mm_unpackhi_ps(highA, highB);
    const __m128 farX = _mm_add_ps(_mm_shuffle_ps(depth, depth, 0), x);
    const __m128 farY = _mm_add_ps(_mm_shuffle_ps(depth, depth, 0x55), y);
    const __m128 farZ = _mm_add_ps(_mm_shuffle_ps(depth, depth, 0xaa), z);
    const __m128 farW = _mm_add_ps(_mm_shuffle_ps(depth, depth, 0xff), w);
    quad.x = x;
    quad.y = y;
    quad.w = w;
    const __m128 invW = safeReciprocal(w);
    const __m128 nearScreenX = _mm_mul_ps(invW, x);
    const __m128 nearScreenY = _mm_mul_ps(invW, y);
    const __m128 invFarW = safeReciprocal(farW);
    const __m128 farScreenX = _mm_mul_ps(invFarW, farX);
    const __m128 farScreenY = _mm_mul_ps(invFarW, farY);
    const __m128 visible = _mm_or_ps(_mm_cmple_ps(z, w), _mm_cmple_ps(farZ, farW));

    if (!_mm_movemask_ps(_mm_and_ps(visible, _mm_cmple_ps(_mm_setzero_ps(), _mm_max_ps(w, farW))))) {
        const Vector4i empty = {};
        rect = empty;
        return;
    }
    __m128 limits;
    // A corner ray that crosses the near plane can cover either edge of the viewport.
    if (clipNear && _mm_movemask_ps(_mm_cmplt_ps(_mm_min_ps(w, farW), _mm_setzero_ps()))) {
        const __m128 &negativeW = _mm_xor_ps(_mm_castsi128_ps(_mm_load_si128(&DAT_142c49190)), w);
        const ClipMask nearXMask = clipMask(x, w, negativeW);
        const ClipMask nearYMask = clipMask(y, w, negativeW);
        const __m128 &negativeFarW = _mm_xor_ps(_mm_castsi128_ps(_mm_load_si128(&DAT_142c49190)), farW);
        const ClipMask farXMask = clipMask(farX, farW, negativeFarW);
        const ClipMask farYMask = clipMask(farY, farW, negativeFarW);
        const __m128 nearXInside = _mm_and_ps(nearXMask.above, nearXMask.below);
        const __m128 nearYInside = _mm_and_ps(nearYMask.above, nearYMask.below);
        const __m128 farXInside = _mm_and_ps(farXMask.above, farXMask.below);
        const __m128 farYInside = _mm_and_ps(farYMask.above, farYMask.below);
        const __m128 nearXMin =
            select(nearXMask.above, select(nearXInside, nearScreenX, _mm_set1_ps(1.0f)),
                   _mm_load_ps(DAT_142c66b00));
        const __m128 nearYMin =
            select(nearYMask.above, select(nearYInside, nearScreenY, _mm_set1_ps(1.0f)),
                   _mm_load_ps(DAT_142c66b00));
        const __m128 farXMin = select(farXMask.above, select(farXInside, farScreenX, _mm_set1_ps(1.0f)),
                                      _mm_load_ps(DAT_142c66b00));
        const __m128 farYMin = select(farYMask.above, select(farYInside, farScreenY, _mm_set1_ps(1.0f)),
                                      _mm_load_ps(DAT_142c66b00));
        const __m128 nearXMax =
            select(nearXMask.below, select(nearXInside, nearScreenX, _mm_load_ps(DAT_142c66b00)),
                   _mm_set1_ps(1.0f));
        const __m128 nearYMax =
            select(nearYMask.below, select(nearYInside, nearScreenY, _mm_load_ps(DAT_142c66b00)),
                   _mm_set1_ps(1.0f));
        const __m128 farXMax =
            select(farXMask.below, select(farXInside, farScreenX, _mm_load_ps(DAT_142c66b00)),
                   _mm_set1_ps(1.0f));
        const __m128 farYMax =
            select(farYMask.below, select(farYInside, farScreenY, _mm_load_ps(DAT_142c66b00)),
                   _mm_set1_ps(1.0f));
        __m128 upper = maximumXY(_mm_max_ps(nearXMax, farXMax), _mm_max_ps(nearYMax, farYMax));
        upper = _mm_max_ps(upper, _mm_movehl_ps(upper, upper));
        __m128 lower = minimumXY(_mm_min_ps(nearXMin, farXMin), _mm_min_ps(nearYMin, farYMin));
        lower = _mm_min_ps(lower, _mm_movehl_ps(lower, lower));
        limits = _mm_movelh_ps(lower, upper);
    } else {
        __m128 lower =
            minimumXY(_mm_min_ps(nearScreenX, farScreenX), _mm_min_ps(nearScreenY, farScreenY));
        lower = _mm_min_ps(lower, _mm_movehl_ps(lower, lower));
        __m128 upper =
            maximumXY(_mm_max_ps(nearScreenX, farScreenX), _mm_max_ps(nearScreenY, farScreenY));
        upper = _mm_max_ps(upper, _mm_movehl_ps(upper, upper));
        limits = _mm_movelh_ps(lower, upper);
    }
    const __m128i &bounds = _mm_load_si128(reinterpret_cast<const __m128i *>(&clip));
    const __m128i screen = _mm_cvttps_epi32(
        _mm_add_ps(_mm_mul_ps(_mm_load_ps(DAT_142d51e80), limits), _mm_load_ps(DAT_14309b9d0)));
    const __m128i &leftTop = _mm_set_epi32(0, 0, -1, -1);
    const __m128i greater = _mm_cmpgt_epi32(screen, bounds);
    const __m128i smaller =
        _mm_or_si128(_mm_and_si128(greater, _mm_load_si128(reinterpret_cast<const __m128i *>(&clip))),
                     _mm_andnot_si128(greater, screen));
    const __m128i larger = _mm_or_si128(
        _mm_and_si128(greater, screen),
        _mm_andnot_si128(greater, _mm_load_si128(reinterpret_cast<const __m128i *>(&clip))));
    _mm_store_si128(reinterpret_cast<__m128i *>(&rect),
                    _mm_castps_si128(_mm_or_ps(
                        _mm_andnot_ps(_mm_castsi128_ps(leftTop), _mm_castsi128_ps(smaller)),
                        _mm_and_ps(_mm_castsi128_ps(DAT_142ea1ca0), _mm_castsi128_ps(larger)))));
}
} // namespace Umbra
}   // namespace f4m_142916e70
