// src/f4staging/f4blk_141a90000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141a94300
namespace f4m_141a94300 {
// Havok 2014.1 hkDisplayGeometryTypes.h
enum hkDisplayGeometryType
{
	HK_DISPLAY_RECTANGLE = 0,
	HK_DISPLAY_SPHERE,
	HK_DISPLAY_BOX,
	HK_DISPLAY_AABB,
	HK_DISPLAY_CONE,
	HK_DISPLAY_SEMICIRCLE,
	HK_DISPLAY_CONVEX,
};

// Havok 2014.1 hkDisplayGeometry.h
class hkGeometry;
class hkDisplayGeometry : public hkReferencedObject
{
	public:

		virtual ~hkDisplayGeometry();

		inline const hkGeometry* getGeometry() const	{ return m_geometry; }
		inline hkDisplayGeometryType getType() const	{ return m_type; }

	protected:

		hkGeometry* m_geometry;
		hkTransform m_transform;
		hkDisplayGeometryType m_type;
};

// Havok 2014.1 hkDisplayGeometryBuilder.h
class hkDisplayGeometryBuilder : public hkReferencedObject
{
	public:

		virtual void buildDisplayGeometries( const hkReferencedObject* source, hkArray<hkDisplayGeometry*>& displayGeometries ) = 0;
		virtual hkBool buildPartialDisplayGeometries( const hkReferencedObject* source, int& numSimpleShapes, hkReferencedObject* continueData, hkArray<hkDisplayGeometry*>& displayGeometries );
		virtual hkReferencedObject* getInitialContinueData( const hkReferencedObject* source );
};

// Havok 2014.1 hkProcess.h
class hkDisplaySerializeIStream;
class hkDisplaySerializeOStream;
class hkProcessHandler;
class hkDebugDisplayHandler;

class hkProcess
{
	public:

		virtual ~hkProcess();
		virtual int getProcessTag() = 0;

		hkBool m_selectable;
		hkDisplaySerializeIStream* m_inStream;
		hkDisplaySerializeOStream* m_outStream;
		hkDebugDisplayHandler* m_displayHandler;
		hkProcessHandler* m_processHandler;
};

// Havok 2014.1 hkDebugDisplayHandler.h
class hkDebugDisplayHandler
{
	public:

		typedef hkUint64 Hash;
		virtual ~hkDebugDisplayHandler();
};

// Report strings of hkServerDebugDisplayHandler.cpp, not in the shared map: the message text and the file name (HK_CURRENT_FILE).
extern "C" const char DAT_142e02dd8[];
extern "C" const char DAT_142e02e08[];

// Havok 2014.1 hkServerDebugDisplayHandler.h
class hkServerDebugDisplayHandler : public hkReferencedObject, public hkProcess, public hkDebugDisplayHandler
{
	protected:

		mutable class hkCriticalSection* m_outstreamLock;

		void buildAndSendGeometries();
		hkResult useGeometryForHash( const hkArray<hkDisplayGeometry*>& geometries, const Hash& hash, hkBool final );

		struct UnbuiltGeometryInfo
		{
			Hash m_hash;
			const hkReferencedObject* m_source;
			hkDisplayGeometryBuilder* m_builder;
		};

		hkArray<UnbuiltGeometryInfo> m_geometriesAwaitingRequests;
		hkArray<UnbuiltGeometryInfo> m_geometriesAwaitingDeparture;
		hkReferencedObject* m_continueData;
		typedef hkPointerMap<Hash, int> HashCountMap;
		HashCountMap m_hashCountMap;
		int m_simpleShapesPerPart;
		int m_simpleShapesPerFrame;
		hkBool m_sendHashes;
};

// src: PC_PDB_2019 0x141a94300
void hkServerDebugDisplayHandler::buildAndSendGeometries()
{
	int simpleShapesRemaining = m_simpleShapesPerFrame ? m_simpleShapesPerFrame : 1;
	const int numGeometries = m_geometriesAwaitingDeparture.getSize();
	int numSent = 0;

	for ( int i = 0; ( i < numGeometries ) && simpleShapesRemaining; )
	{
		UnbuiltGeometryInfo& info = m_geometriesAwaitingDeparture[i];
		hkInplaceArray<hkDisplayGeometry*, 8> geometries;
		hkBool finished;

		if ( !m_simpleShapesPerFrame && !m_simpleShapesPerPart && !m_continueData )
		{
			info.m_builder->buildDisplayGeometries( info.m_source, geometries );
			finished = true;
		}
		else
		{
			if ( !m_continueData )
			{
				m_continueData = info.m_builder->getInitialContinueData( info.m_source );
			}

			int maxSimpleShapes = 100000000;
			if ( m_simpleShapesPerFrame )
			{
				maxSimpleShapes = hkMath::min2( maxSimpleShapes, simpleShapesRemaining );
			}
			if ( m_simpleShapesPerPart )
			{
				maxSimpleShapes = hkMath::min2( maxSimpleShapes, m_simpleShapesPerPart );
			}

			int numSimpleShapes = maxSimpleShapes;
			finished = info.m_builder->buildPartialDisplayGeometries( info.m_source, numSimpleShapes, m_continueData, geometries );
			if ( m_simpleShapesPerFrame )
			{
				simpleShapesRemaining += numSimpleShapes - maxSimpleShapes;
			}
		}

		for ( int j = geometries.getSize() - 1; j >= 0; --j )
		{
			if ( ( geometries[j]->getType() == HK_DISPLAY_CONVEX ) && ( geometries[j]->getGeometry() == 0 ) )
			{
				{
					char reportBuf[512];
					hkErrStream ostr( reportBuf, sizeof(reportBuf) );
					ostr << DAT_142e02dd8;
					hkError::messageReport( -1, reportBuf, DAT_142e02e08, 925 );
				}
				geometries.removeAt( j );
			}
		}

		if ( finished )
		{
			m_continueData = 0;
			++numSent;
			++i;
			useGeometryForHash( geometries, info.m_hash, true );

			HashCountMap::Iterator it = m_hashCountMap.findKey( info.m_hash );
			const int count = m_hashCountMap.getValue( it ) - 1;
			m_hashCountMap.setValue( it, count );
			if ( count == 0 )
			{
				info.m_builder->removeReference();
				info.m_source->removeReference();
				m_hashCountMap.remove( it );
			}
			else
			{
				m_geometriesAwaitingRequests.expandOne() = info;
			}
		}
		else
		{
			useGeometryForHash( geometries, info.m_hash, false );
		}

		for ( int j = 0; j < geometries.getSize(); ++j )
		{
			delete geometries[j];
		}
	}

	if ( numSent > 0 )
	{
		m_geometriesAwaitingDeparture.removeAtAndCopy( 0, numSent );
	}
}
}   // namespace f4m_141a94300
