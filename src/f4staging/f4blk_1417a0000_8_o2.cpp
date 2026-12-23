// src/f4staging/f4blk_1417a0000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1417a81d0
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatTwo")
namespace f4m_1417a81d0 {
// Bind the Havok constant tables to the game's data symbols.
#define g_vectorfConstants DAT_143828450
#define hkSse_floatTwo DAT_142db9e90
#undef hkSse_floatTwo
#undef g_vectorfConstants

// hkSymmetricMatrixUtilImpl<float>::_solve  // src: PC_PDB_2019 0x1417a81d0
// Solves mtx * x = b by inverting the symmetric matrix and multiplying.
void FUN_1417a81d0(const hkSymmetricMatrix3Impl<float>& mtx, const hkVector4f& b, hkVector4f& solutionOut)
{
	// Largest absolute matrix element; scale by its reciprocal first.
	hkVector4f d;
	d.setAbs(mtx.m_diag);
	hkVector4f od;
	od.setAbs(mtx.m_offDiag);
	d.setMax(d, od);
	hkSimdFloat32 pivot = d.horizontalMax<3>();

	hkSimdFloat32 invPivot;
	invPivot.setReciprocal<HK_ACC_FULL, HK_DIV_SET_ZERO>(pivot);

	hkVector4f d_xyz;
	d_xyz.setMul(invPivot, mtx.m_diag);
	hkVector4f od_xyz;
	od_xyz.setMul(invPivot, mtx.m_offDiag);
	hkVector4f d_yzx;
	d_yzx.setPermutation<hkVectorPermutation::YZXW>(d_xyz);
	hkVector4f d_zxy;
	d_zxy.setPermutation<hkVectorPermutation::ZXYW>(d_xyz);
	hkVector4f diag;
	diag.setMul(d_yzx, d_zxy);
	hkVector4f det;
	det.setMul(d_xyz, diag);

	hkVector4f od_yzx;
	od_yzx.setPermutation<hkVectorPermutation::YZXW>(od_xyz);
	hkVector4f od_zxy;
	od_zxy.setPermutation<hkVectorPermutation::ZXYW>(od_xyz);
	hkVector4f od_yzx_Sq;
	od_yzx_Sq.setMul(od_yzx, od_yzx);
	diag.sub(od_yzx_Sq);

	hkVector4f offDiag;
	offDiag.setMul(od_yzx, od_zxy);
	hkVector4f offDiagProd;
	offDiagProd.setMul(od_xyz, offDiag);
	det.m_quad = _mm_add_ps(det.m_quad, _mm_add_ps(offDiagProd.m_quad, offDiagProd.m_quad));
	offDiag.subMul(d_zxy, od_xyz);

	hkSimdFloat32 determinant = det.getComponent<0>() - d_xyz.dot<3>(od_yzx_Sq);
	hkSimdFloat32 absDet;
	absDet.setAbs(determinant);
	hkSimdFloat32 invDet;
	invDet.setReciprocal(determinant);
	invDet.zeroIfFalse(absDet.greater(hkSimdFloat32::getConstant<HK_QUADREAL_EPS>()));
	invDet.mul(invPivot);

	hkSymmetricMatrix3Impl<float> inv;
	inv.m_diag.setMul(diag, invDet);
	inv.m_offDiag.setMul(offDiag, invDet);

	// inv * b
	hkVector4f tmp0;
	tmp0.setMul(inv.m_diag, b);
	hkVector4f tmp1;
	tmp1.setMul(inv.m_offDiag, b);
	hkVector4f tmp2;
	tmp2.setPermutation<hkVectorPermutation::YZXW>(b);
	tmp1.setPermutation<hkVectorPermutation::ZXYW>(tmp1);
	tmp0.addMul(inv.m_offDiag, tmp2);
	solutionOut.setAdd(tmp0, tmp1);
}
}   // namespace f4m_1417a81d0
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x1417a83c0
namespace f4m_1417a83c0 {
// src: Havok 2014.1.0 SDK, Common/Base/Container/CommandStream/hkCommandStream.h and hkCommandStream.inl,
// Common/Base/Container/BlockStream/hkBlockStream.h and hkBlockStream.inl,
// Common/Base/Container/BlockStream/hkBlockStreamBaseBlock.h and hkBlockStreamBaseBlock.inl,
// Common/Base/Container/BlockStream/hkBlockStreamBaseIterators.h and hkBlockStreamBaseIterators.inl,
// Common/Base/Object/hkBaseObject.h, Common/Base/Object/hkReferencedObject.h, Common/Base/Types/hkBaseDefs.h,
// Common/Base/Types/hkBaseTypes.h

typedef unsigned char hkUchar;
typedef unsigned int hkUint32;
typedef unsigned __int64 hkUlong;
typedef signed __int64 hkLong;

template <typename TYPE>
inline TYPE* hkAddByteOffset(TYPE* base, hkLong offset)
{
    return reinterpret_cast<TYPE*>(reinterpret_cast<hkUlong>(base) + offset);
}

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject
{
private:
    hkUint32 m_memSizeAndRefCount;
};

class hkBlockStreamAllocator;
struct hkCommand;

namespace hkBlockStreamBase
{
    class Stream;

    struct Block
    {
    public:
        enum
        {
            BLOCK_TOTAL_SIZE = 1024 * 4,
            BLOCK_HEADER_SIZE = 32,
            BLOCK_DATA_SIZE = BLOCK_TOTAL_SIZE - BLOCK_HEADER_SIZE,
        };

        void* begin();

    protected:
        hkUint32 m_numElementsAndBytesUsed;

    public:
        int m_blockIndexInStream;
        Block* m_next;
        hkBlockStreamAllocator* m_allocator;
        Stream* m_blockStream;
        hkUchar m_data[BLOCK_DATA_SIZE];
    };

    inline void* Block::begin()
    {
        return m_data;
    }

    class Writer
    {
    public:
        void advance(int numBytes);
        void* reserveBytes(int numBytes);

    protected:
        // src: PC_PDB_2019 0x14175e7b0
        void* allocateAndAccessNewBlock();

    public:
        Stream* m_blockStream;

    protected:
        Block* m_currentBlock;
        int m_currentByteLocation;
        int m_currentBlockNumElems;
    };

    inline void Writer::advance(int numBytes)
    {
        int nextLocation = m_currentByteLocation + numBytes;
        int numElements = m_currentBlockNumElems + 1;

        m_currentByteLocation = nextLocation;
        m_currentBlockNumElems = numElements;
    }

    inline void* Writer::reserveBytes(int numBytes)
    {
        int nextLocation = m_currentByteLocation + numBytes;
        if (nextLocation <= Block::BLOCK_DATA_SIZE)
        {
            return hkAddByteOffset(m_currentBlock->begin(), m_currentByteLocation);
        }
        else
        {
            return allocateAndAccessNewBlock();
        }
    }
}

template <typename T>
class hkBlockStream
{
public:
    class Writer : public hkBlockStreamBase::Writer
    {
    public:
        T* reserve(int numBytes);
    };
};

template <typename T>
inline T* hkBlockStream<T>::Writer::reserve(int numBytes)
{
    return (T*)hkBlockStreamBase::Writer::reserveBytes(numBytes);
}

class hkSecondaryCommandDispatcher : public hkReferencedObject
{
};

class hkBlockStreamCommandWriter : public hkSecondaryCommandDispatcher
{
public:
    // src: PC_PDB_2019 0x1417a83c0
    void* allocBuffer(int size);

public:
    hkBlockStream<hkCommand>::Writer m_writer;
};

// src: PC_PDB_2019 0x1417a83c0 (function name)
void* hkBlockStreamCommandWriter::allocBuffer(int size)
{
    size = (size + 15) & ~15;
    void* data = m_writer.reserve(size);
    m_writer.advance(size);
    return data;
}
}   // namespace f4m_1417a83c0

// @f4 0x1417a8460
namespace f4m_1417a8460 {
class hkCommand;
struct hkBlockStreamBase {
    struct Block {
        uint64_t unk00;
        uint64_t unk08;
        uint64_t unk10;
        uint64_t unk18;
        uint8_t m_data[0xfe0];   // 20
    };
    class Writer {
    public:
        void* reserve(int numBytes) {
            int loc = m_currentByteLocation;
            if (loc + numBytes <= 0xfe0)
                return &m_currentBlock->m_data[loc];
            return allocateAndAccessNewBlock();
        }
        void advance(int numBytes) {
            m_currentByteLocation += numBytes;
            m_numElementsInCurrentBlock++;
        }
    protected:
        void* allocateAndAccessNewBlock();
    public:
        void* m_blockStream;               // 00
        Block* m_currentBlock;             // 08
        int m_currentByteLocation;         // 10
        int m_numElementsInCurrentBlock;   // 14
    };
};
struct hkBlockStreamCommandWriter {
    void* m_vtable;   // 00
    void* m_unk08;    // 08
    hkBlockStreamBase::Writer m_writer;   // 10
};
class hknpSimulationThreadContext {
public:
    hkCommand* beginCommand(int size) const;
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
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    uint64_t unk1f0;
    uint64_t unk1f8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2a0;
    uint64_t unk2a8;
    uint64_t unk2b0;
    uint64_t unk2b8;
    uint64_t unk2c0;
    uint64_t unk2c8;
    uint64_t unk2d0;
    uint64_t unk2d8;
    uint64_t unk2e0;
    uint64_t unk2e8;
    uint64_t unk2f0;
    uint64_t unk2f8;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    uint64_t unk328;
    uint64_t unk330;
    uint64_t unk338;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t unk350;
    uint64_t unk358;
    uint64_t unk360;
    uint64_t unk368;
    uint64_t unk370;
    uint64_t unk378;
    uint64_t unk380;
    uint64_t unk388;
    uint64_t unk390;
    uint64_t unk398;
    hkBlockStreamCommandWriter* m_commandWriter;   // 3a0
};

// src: PC_PDB_2019 0x1417a8460
hkCommand* hknpSimulationThreadContext::beginCommand(int size) const {
    hkBlockStreamBase::Writer& w = m_commandWriter->m_writer;
    size = (size + 15) & ~15;
    hkCommand* cmd = static_cast<hkCommand*>(w.reserve(size));
    w.advance(size);
    return cmd;
}
}   // namespace f4m_1417a8460
