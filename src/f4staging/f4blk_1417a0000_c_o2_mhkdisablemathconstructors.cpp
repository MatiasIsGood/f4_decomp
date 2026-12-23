// src/f4staging/f4blk_1417a0000_c_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1417ac900
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1417ac900 {
// src: rebuilt from the listing and PDB layouts (PC_PDB_2019 0x1417ac900); ported from Havok 2014 SDK Common/Base/Container/BlockStream/hkBlockStreamBaseRange.inl (Range::Range :31, Range::setStartPoint :44, LinkedRange::LinkedRange :103, appendPersistentRange :106), hkBlockStreamBaseIterators.inl (Reader::advanceAndAccessNext :30, Writer::advance :82, reserveBytes :112), hkBlockStream.inl (write16 :61), hkBlockStreamBaseRange.h:66 (HK_ALIGN16 on Range::m_startBlock); out-of-line callees Reader::setToRange/advanceToNewBlock, Writer::allocateAndAccessNewBlock, Range::setEndPoint declared only
// target: ?copyCrossGridJacobians@hknpMxContactSolver@@UEAAXPEAVhknpSimulationThreadContext@@AEBV?$hkArrayBase@PEBVRange@hkBlockStreamBase@@@@PEAVhknpCsContactJacWriter@@PEAVhknpCsContactJacGrid@@23@Z
// unit:   -Zi -W4 -WX -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuPhysics/Internal/hknpInternal.h -Gd -TP
// source: Havok/Physics/Internal/Dynamics/Solver/Contact/Mx/hknpMxContactSolver.cpp (submit form: comments, line map and layout checks left out; full header: hklayout.h)
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif
template<class T0> class hkBlockStream;
template<class T0> class hknpGrid;
template<class T0> class hkBitFieldBase;
template<class T0> struct hkBitFieldStorage;
template<class T0> class hkFixedArray;
template<class T0, class T1, int V2> class hkPtrAndInt;
template<class T0> class hkRelArray;
template<class T0> struct hkSignal1;
template<class T0, class T1> struct hkSignal2;
template<class T0, class T1, class T2> struct hkSignal3;
struct _RTL_CRITICAL_SECTION;
struct _RTL_CRITICAL_SECTION_DEBUG;
struct hkAabb16;
class hkBitField;
class hkBlockStreamAllocator;
namespace hkBlockStreamBase {
	struct Block;
}
namespace hkBlockStreamBase {
	class LinkedRange;
}
namespace hkBlockStreamBase {
	class Range;
}
namespace hkBlockStreamBase {
	class Reader;
}
namespace hkBlockStreamBase {
	class Stream;
}
namespace hkBlockStreamBase {
	class Writer;
}
class hkBlockStreamCommandWriter;
class hkCommand;
class hkCriticalSection;
class hkIntSpaceUtil;
class hkPrimaryCommandDispatcher;
class hkRefCountedProperties;
class hkSecondaryCommandDispatcher;
struct hkSignal;
struct hkSlot;
class hkThreadLocalBlockStreamAllocator;
class hkUnionFind;
class hkcdVertex;
class hknpActionManager;
class hknpBody;
struct hknpBodyCinfo;
struct hknpBodyId;
struct hknpBodyIdBaseDiscriminant;
class hknpBodyManager;
class hknpBodyQuality;
class hknpBodyQualityLibrary;
class hknpBroadPhase;
class hknpBroadPhaseConfig;
class hknpCollisionCacheManager;
class hknpCollisionDetector;
struct hknpCollisionDispatchType;
class hknpCollisionDispatcher;
class hknpCollisionFilter;
struct hknpCollisionFlags;
class hknpCollisionQueryDispatcherBase;
class hknpCommandGrid;
class hknpConstraint;
class hknpConstraintAtomSolver;
class hknpConstraintCinfo;
struct hknpConstraintIdDiscriminant;
class hknpConstraintManager;
class hknpConstraintSolver;
class hknpContactConstraintSolver;
struct hknpContactSolverType;
class hknpConvexPolytopeShape;
class hknpConvexShape;
class hknpCsAbstractJacGrid;
class hknpCsContactJacGrid;
struct hknpCsContactJacInjector;
class hknpCsContactJacRange;
class hknpCsContactJacWriter;
class hknpCsJacAndTempsRange;
class hknpCsJacRange;
class hknpDeactivationManager;
struct hknpDeactivationState;
class hknpDeactivationStepInfo;
struct hknpDeactivationThreadData;
class hknpEventDispatcher;
struct hknpIdxRange;
class hknpInplaceTriangleShape;
class hknpInternalCommandProcessor;
class hknpMaterial;
class hknpMaterialLibrary;
class hknpModifier;
class hknpModifierManager;
class hknpMotion;
struct hknpMotionCinfo;
struct hknpMotionId;
struct hknpMotionIdBaseDiscriminant;
class hknpMotionManager;
class hknpMotionProperties;
class hknpMotionPropertiesLibrary;
class hknpMxContactSolver;
class hknpNullShapeTagCodec;
class hknpPostCollideTask;
class hknpPostSolveTask;
class hknpShape;
class hknpShapeManager;
class hknpShapeTagCodec;
class hknpSimulation;
class hknpSimulationContext;
class hknpSimulationThreadContext;
class hknpSolverData;
struct hknpSolverInfo;
class hknpSolverStepInfo;
class hknpSolverSumVelocity;
class hknpSolverVelocity;
class hknpSpaceSplitter;
struct hknpSpaceSplitterData;
struct hknpStepInput;
class hknpSurfaceVelocity;
class hknpThreadSafetyCheck;
class hknpTriangleShape;
class hknpWeldingModifier;
class hknpWorld;
struct hknpWorldCinfo;
struct hknpWorldSignals;
namespace hkBlockStreamBase {
	struct Block
	{
		unsigned char m_header[32];
		unsigned char m_data[4064];
	};
}
class hknpConstraintSolver : public hkReferencedObject
{
public:
};
class hknpContactConstraintSolver : public hknpConstraintSolver
{
public:
};
class hknpMxContactSolver : public hknpContactConstraintSolver
{
public:
	virtual void copyCrossGridJacobians(hknpSimulationThreadContext * tc, hkArrayBase<hkBlockStreamBase::Range const *> const & crossGridJacobianRanges, hknpCsContactJacWriter * fixedWriter, hknpCsContactJacGrid * fixedGrid, hknpCsContactJacWriter * movingWriter, hknpCsContactJacGrid * movingGrid);
};
namespace hkBlockStreamBase {
	class Stream
	{
	public:
		hkBlockStreamAllocator* m_allocator;
		int m_numTotalElements;
		hkBlockStreamBase::Stream* m_blockStreamPpu;
		hkBool m_partiallyFreed;
		hkBool m_zeroNewBlocks;
		hkBool m_isLocked;
		hkBool m_spuWronglySentConsumedBlockStreamBack;
		hkInplaceArrayAligned16<hkBlockStreamBase::Block *,24,hkContainerHeapAllocator> m_blocks;
	};
}
template<> class hkBlockStream<hkCommand> : public hkBlockStreamBase::Stream
{
public:
	class Writer;
};
namespace hkBlockStreamBase {
	class Range
	{
	public:
		__declspec(align(16)) hkBlockStreamBase::Block* m_startBlock;
		unsigned short m_startByteLocation;
		unsigned short m_startBlockNumElements;
		int m_numElements;
		Range() : m_numElements(0) {}
		void setEndPoint(const hkBlockStreamBase::Writer* __restrict it);
		void setToRange(const hkBlockStreamBase::Range* range);
	};
}
namespace hkBlockStreamBase {
	class LinkedRange : public hkBlockStreamBase::Range
	{
	public:
		hkBlockStreamBase::LinkedRange* m_next;
		unsigned char pad_0018[0x8];
		LinkedRange() : hkBlockStreamBase::Range(), m_next(0) {}
	};
}
class hkCommand
{
public:
	enum PrimaryType {};
	unsigned short m_sizePaddedTo16;
	unsigned char m_filterBits;
	hkEnum<hkCommand::PrimaryType,unsigned char> m_primaryType;
	unsigned short m_secondaryType;
};
struct hknpContactSolverType
{
	enum Enum {};
};
class hknpInplaceTriangleShape
{
public:
	unsigned char m_buffer[240];
};
class hknpSimulationThreadContext
{
public:
	hkPadSpu<hknpWorld *> m_world;
	hkPadSpu<hknpBodyQuality const *> m_qualities;
	hkPadSpu<unsigned int> m_numQualities;
	hkPadSpu<hknpMaterial const *> m_materials;
	hkPadSpu<unsigned int> m_numMaterials;
	hkPadSpu<hknpMotionProperties const *> m_motionProperties;
	hkPadSpu<hknpModifierManager *> m_modifierManager;
	hkPadSpu<hknpShapeTagCodec const *> m_shapeTagCodec;
	hknpContactSolverType::Enum m_contactSolverType;
	unsigned char pad_0044[0xc];
	hknpInplaceTriangleShape m_triangleShapePrototype0;
	hknpInplaceTriangleShape m_triangleShapePrototype1;
	hkPadSpu<hknpTriangleShape *> m_triangleShapePrototypes[2];
	hkPadSpu<hknpDeactivationThreadData *> m_deactivationData;
	hkPadSpu<hknpSolverStepInfo *> m_solverStepInfo;
	hkPadSpu<hknpDeactivationStepInfo *> m_deactivationStepInfo;
	hkPadSpu<hknpGrid<hknpIdxRange> *> m_cellIdxToGlobalSolverId;
	hkPadSpu<hknpSpaceSplitterData *> m_spaceSplitterData;
	hkPadSpu<bool> m_useHeapMemoryForJacobians;
	hkPadSpu<hkThreadLocalBlockStreamAllocator *> m_tempAllocator;
	hkPadSpu<hkThreadLocalBlockStreamAllocator *> m_heapAllocator;
	hkPadSpu<hkThreadLocalBlockStreamAllocator *> m_jacobianAllocator;
	hknpCsContactJacInjector* m_jacInjectors[3];
	hkBlockStream<hkCommand> m_commandBlockStream;
	hkPadSpu<hkBlockStreamCommandWriter *> m_commandWriter;
	hkPadSpu<hknpCommandGrid *> m_commandGrid;
	hkBlockStreamBase::LinkedRange m_currentGridEntryRange;
	int m_currentGridEntryDebug;
	unsigned char pad_03d4[0xc];
};
namespace hkBlockStreamBase {
	class Writer
	{
	public:
		hkBlockStreamBase::Stream* m_blockStream;
		hkBlockStreamBase::Block* m_currentBlock;
		int m_currentByteLocation;
		int m_currentBlockNumElems;
		hkThreadLocalBlockStreamAllocator* m_tlAllocator;
		hkBool m_finalized;
		int m_accessSize;
		void* reserveBytes(int numBytes)
		{
			int nextLocation = m_currentByteLocation + numBytes;
			if (nextLocation <= 4064)
			{
				return m_currentBlock->m_data + m_currentByteLocation;
			}
			return allocateAndAccessNewBlock();
		}
		void advance(int numBytes)
		{
			int nextLocation = m_currentByteLocation + numBytes;
			int numElements = m_currentBlockNumElems + 1;
			m_currentByteLocation = nextLocation;
			m_currentBlockNumElems = numElements;
		}
	protected:
		void* allocateAndAccessNewBlock();
	};
}
namespace hkBlockStreamBase {
	class Reader
	{
	public:
		const hkBlockStreamBase::Block* m_currentBlock;
		const char* m_currentByteLocation;
		int m_numElementsToReadInOtherBlocks;
		int m_numElementsToReadInThisBlock;
		void setToRange(const hkBlockStreamBase::Range* range);
		const void* advanceAndAccessNext(int thisElemSize)
		{
			if (--m_numElementsToReadInThisBlock > 0)
			{
				m_currentByteLocation += thisElemSize;
				return m_currentByteLocation;
			}
			return advanceToNewBlock();
		}
	protected:
		const void* advanceToNewBlock();
	};
}
template<> class hkBlockStream<unsigned char> : public hkBlockStreamBase::Stream
{
public:
	class Writer;
	class Writer : public hkBlockStreamBase::Writer
	{
	public:
	};
	class Reader;
	class Reader : public hkBlockStreamBase::Reader
	{
	public:
	};
};
class hknpCsContactJacWriter : public hkBlockStream<unsigned char>::Writer
{
public:
	struct SolveStateInfo;
	struct SolveStateInfo
	{
		int totalBytes;
		int maxNumPoints;
		SolveStateInfo() { reset(); }
		void reset() { totalBytes = 0; maxNumPoints = 0; }
	};
	hknpCsContactJacWriter::SolveStateInfo m_solveStateInfo;
};
class hknpCsJacRange : public hkBlockStreamBase::LinkedRange
{
public:
	unsigned char m_solverId;
	unsigned char pad_0021[0xf];
	hknpCsJacRange(unsigned char solverId) : m_solverId(solverId) {}
};
class hknpCsJacAndTempsRange : public hknpCsJacRange
{
public:
	hkBlockStreamBase::Range m_tempsRange;
	hknpCsJacAndTempsRange(unsigned char solverId) : hknpCsJacRange(solverId) {}
};
class hknpCsContactJacRange : public hknpCsJacAndTempsRange
{
public:
	hknpCsContactJacWriter::SolveStateInfo m_solveStateInfo;
	unsigned char pad_0048[0x8];
	hknpCsContactJacRange() : hknpCsJacAndTempsRange(0) {}
};
template<> class hknpGrid<hknpCsContactJacRange>
{
public:
	hkArray<hknpCsContactJacRange,hkContainerHeapAllocator> m_entries;
};
class hknpCsContactJacGrid : public hknpGrid<hknpCsContactJacRange>
{
public:
};
class hknpCsUint8Reader : public hkBlockStream<unsigned char>::Reader
{
public:
};
struct hknpManifoldCollisionCache;
namespace hknpContactJacobianTypes {
	struct HeaderData
	{
		unsigned int m_solverVelIdA;
		unsigned int m_solverVelIdB;
		unsigned int m_bodyIdA;
		unsigned int m_bodyIdB;
		unsigned int m_shapeKeyA;
		unsigned int m_shapeKeyB;
		unsigned char m_cellIndexA;
		unsigned char m_cellIndexB;
		unsigned char m_manifoldType;
		unsigned char m_isLinkFlipped;
		unsigned char m_numContactPoints;
		unsigned char m_frictionEnabled;
		unsigned char m_fractionOfClippedImpulseToApply;
		unsigned char m_padding[1];
		unsigned int m_enabledModifiers;
		float m_contactPointMinusComA_DotNormal;
		hknpManifoldCollisionCache* m_collisionCacheInMainMemory;
	};
}
struct hknpManifoldCollisionCache
{
	unsigned char pad_0000[0x28];
	hkBlockStreamBase::Block* m_contactJacobianBlock;
	unsigned short m_contactJacobianOffset;
	unsigned char pad_0032[0x1e];
};
struct hknpMxContactJacobian1
{
	hknpContactJacobianTypes::HeaderData m_manifoldData[1];
	unsigned char pad_0030[0x120];
};
extern unsigned char DAT_145b06c90[17][17];

void hknpMxContactSolver::copyCrossGridJacobians(hknpSimulationThreadContext* tc, const hkArrayBase<hkBlockStreamBase::Range const *>& crossGridJacobianRanges, hknpCsContactJacWriter* fixedWriter, hknpCsContactJacGrid* fixedGrid, hknpCsContactJacWriter* movingWriter, hknpCsContactJacGrid* movingGrid)
{
    for (__int64 r = 0, numRanges = crossGridJacobianRanges.getSize(); r < numRanges; r++)
    {
        const hkBlockStreamBase::Range* range = crossGridJacobianRanges.begin()[r];
        if (range->m_numElements == 0)
            continue;
        hknpCsUint8Reader jacReader;
        jacReader.setToRange(range);
        const hknpMxContactJacobian1* jac = (const hknpMxContactJacobian1*)jacReader.m_currentByteLocation;
        while (jac)
        {
            const int cellIdxA = jac->m_manifoldData[0].m_cellIndexA;
            const int cellIdxB = jac->m_manifoldData[0].m_cellIndexB;
            hknpCsContactJacGrid* jacGrid = fixedGrid;
            hknpCsContactJacWriter* jacWriter = fixedWriter;
            int linkIdx;
            {
                if (cellIdxA == 0xff)
                {
                    linkIdx = cellIdxB;
                }
                else if (cellIdxB == 0xff)
                {
                    linkIdx = cellIdxA;
                }
                else
                {
                    jacWriter = movingWriter;
                    jacGrid = movingGrid;
                    linkIdx = DAT_145b06c90[(cellIdxB + 1) & 0xff][(cellIdxA + 1) & 0xff];
                }
            }
            hknpCsContactJacRange jacobianRange;
            {
                hkBlockStreamBase::Block* currentBlock = jacWriter->m_currentBlock;
                unsigned short startByteLocation = (unsigned short)jacWriter->m_currentByteLocation;
                unsigned short startBlockNumElements = (unsigned short)jacWriter->m_currentBlockNumElems;
                int numElements = -(jacWriter->m_blockStream->m_numTotalElements + jacWriter->m_currentBlockNumElems);
                jacobianRange.m_startBlock = currentBlock;
                jacobianRange.m_startByteLocation = startByteLocation;
                jacobianRange.m_startBlockNumElements = startBlockNumElements;
                jacobianRange.m_numElements = numElements;
            }
            jacWriter->m_solveStateInfo.reset();
            hknpManifoldCollisionCache* manifoldCache = jac->m_manifoldData[0].m_collisionCacheInMainMemory;
            void* dstCache = jacWriter->reserveBytes(0x150);
            hkString::memCpy16NonEmpty(dstCache, jac, 0x150 / 16);
            jacWriter->advance(0x150);
            if (manifoldCache)
            {
                hkBlockStreamBase::Block* block = jacWriter->m_currentBlock;
                unsigned __int64 offset = (unsigned __int64)((char*)dstCache - (char*)block);
                manifoldCache->m_contactJacobianBlock = block;
                manifoldCache->m_contactJacobianOffset = (unsigned short)offset;
            }
            jacobianRange.setEndPoint(jacWriter);
            jacobianRange.m_solveStateInfo = jacWriter->m_solveStateInfo;
            if (jacobianRange.m_numElements != 0)
            {
                hknpCsContactJacRange* entryRange = &jacGrid->m_entries[linkIdx];
                if (entryRange->m_numElements == 0)
                {
                    *entryRange = jacobianRange;
                }
                else
                {
                    hknpCsContactJacRange* presistentRange = (hknpCsContactJacRange*)jacWriter->reserveBytes(0x50);
                    *presistentRange = jacobianRange;
                    if (entryRange->m_numElements == 0)
                    {
                        *entryRange = *presistentRange;
                    }
                    else
                    {
                        presistentRange->m_next = entryRange->m_next;
                        entryRange->m_next = presistentRange;
                    }
                    jacWriter->advance(0x50);
                }
            }
            jac = (const hknpMxContactJacobian1*)jacReader.advanceAndAccessNext(0x150);
        }
    }
}
}   // namespace f4m_1417ac900
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
