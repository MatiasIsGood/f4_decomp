#include "f4_common.h"
#include "hkPlanarPrelude.h"

// Havok 2014.1 hkClass.h
class hkClass
{
	public:
		const char* getName() const;
};

// hkClassClass (not in the shared symbol map)
extern "C" const hkClass DAT_145b07d70;

// hkError::messageWarning (not in the shared symbol map)
extern "C" int FUN_1416ddfb0( int id, const char* description, const char* file, int line );

// Warning text pieces in hkPackfileWriter.cpp
extern "C" const char DAT_142dc7880[];
extern "C" const char DAT_142dc78c8[];
extern "C" const char DAT_142dc7900[];

// Havok 2014.1 hkStructureLayout.h
class hkStructureLayout
{
	public:
		struct LayoutRules
		{
			hkUint8 m_bytesInPointer;
			hkUint8 m_littleEndian;
			hkUint8 m_reusePaddingOptimization;
			hkUint8 m_emptyBaseClassOptimization;
		};

	protected:
		LayoutRules m_rules;
};

// Havok 2014.1 hkRelocationInfo.h
template<typename T, typename A> class hkStorageStringMap;

class hkRelocationInfo
{
	public:
		hkRelocationInfo() : m_pool(0) {}
		~hkRelocationInfo();

		struct Local
		{
			int m_fromOffset;
			int m_toOffset;
		};

		struct Global
		{
			int m_fromOffset;
			void* m_toAddress;
			const hkClass* m_toClass;
			hkBool32 m_related;
		};

		struct Finish
		{
			int m_fromOffset;
			const char* m_className;
		};

		struct Import
		{
			int m_fromOffset;
			const char* m_identifier;
		};

	public:
		hkArray<Local> m_local;
		hkArray<Global> m_global;
		hkArray<Finish> m_finish;
		hkArray<Import> m_imports;
		hkStorageStringMap<int, hkContainerHeapAllocator>* m_pool;
};

// Havok 2014.1 hkCachedHashMap.h
struct hkStringMapOperations {};

template <typename Operations, typename Allocator = hkContainerHeapAllocator>
class hkCachedHashMap
{
	protected:
		struct Elem
		{
			hkUlong hash;
			hkUlong key;
			hkUlong value;
		};

		Elem* m_elem;
		int m_numElems;
		int m_hashMod;
		Operations m_ops;
};

// Havok 2014.1 hkStringMap.h
template <typename V, typename Allocator = hkContainerHeapAllocator>
class hkStringMap
{
	protected:
		hkCachedHashMap<hkStringMapOperations, Allocator> m_map;
};

// Havok 2014.1 hkSerializeMultiMap.h
template <typename KEY, typename VALUE, typename INDEXMAPTYPE=hkPointerMap<KEY,int> >
class hkSerializeMultiMap
{
	public:
		struct Value
		{
			VALUE value;
			int next;
		};

		hkBool32 insert( KEY k, const VALUE& v );

	protected:
		int getFreeIndex();

	public:
		hkArray<Value> m_valueChain;
		INDEXMAPTYPE m_indexMap;
		int m_freeChainStart;
};

// Havok 2014.1 hkSerializeMultiMap.inl
template <typename KEY, typename VALUE, typename INDEXMAPTYPE>
int hkSerializeMultiMap<KEY,VALUE,INDEXMAPTYPE>::getFreeIndex()
{
	int i;
	if( m_freeChainStart != -1 )
	{
		i = m_freeChainStart;
		m_freeChainStart = m_valueChain[m_freeChainStart].next;
	}
	else
	{
		i = m_valueChain.getSize();
		m_valueChain.expandOne();
	}
	return i;
}

template <typename KEY, typename VALUE, typename INDEXMAPTYPE>
hkBool32 hkSerializeMultiMap<KEY,VALUE,INDEXMAPTYPE>::insert( KEY k, const VALUE& value )
{
	int chainIndex = m_indexMap.getWithDefault(k, -1);
	int thisIndex = getFreeIndex();
	Value& ref = m_valueChain[thisIndex];
	ref.value = value;
	ref.next = chainIndex;
	return m_indexMap.insert( k, thisIndex );
}

// Havok 2014.1 hkPackfileWriter.h
class hkPackfileWriter : public hkReferencedObject
{
	public:
		class AddObjectListener : public hkReferencedObject
		{
			public:
				typedef const void* ObjectPointer;
				typedef const hkClass* ClassPointer;
				virtual void addObjectCallback( ObjectPointer& objP, ClassPointer& klassP ) = 0;
		};

		struct Options
		{
			hkUint32 m_userTag;
			hkStructureLayout m_layout;
			hkBool m_writeMetaInfo;
			hkBool m_writeSerializedFalse;
			const char* m_contentsVersion;
			hkArray<hkUint16> m_truePredicates;
		};

		typedef const char* SectionTag;

		struct PendingWrite
		{
			const void* m_pointer;
			const hkClass* m_klass;
			const void* m_origPointer;
			const hkClass* m_origClass;
			int m_sectionIndex;
			int m_dataSize;
		};

	protected:
		enum { INDEX_IGNORE = -1, INDEX_IMPORT = -2, INDEX_ERROR = -3 };

		void addObject( const void* obj, const hkClass& k, const hkVtableClassRegistry* classRegistry, AddObjectListener* addListener, SectionTag sectionTag );
		void addPendingWrite( const void* obj, const hkClass& k, const void* objo, const hkClass& ko, SectionTag sectionTag );
		int notDuplicateMetaData( const void* pointer, const hkClass* klass );
		hkUint32 sectionTagToIndex( SectionTag sectionTag );

	protected:
		hkArray<PendingWrite> m_pendingWrites;
		hkPointerMap<const void*, int> m_knownObjects;
		hkPointerMap<const void*, const char*> m_imports;
		hkPointerMap<const void*, const char*> m_exports;
		hkStringMap<const hkClass*> m_knownClasses;
		hkPointerMap<const void*, const void*> m_replacements;
		hkArray<char*> m_knownSections;
		hkStringMap<int> m_sectionTagToIndex;
		hkArray<hkVariant> m_objectsWithUnregisteredClass;
		hkInt32 m_contentsPtrPWIndex;
		hkInt32 m_contentsClassPWIndex;
		int m_numDataInstances;
		int m_numClassInstances;
		hkPointerMap<const void*, hkUint32> m_sectionOverrideByPointer;
		hkStringMap<hkUint32> m_sectionOverrideByType;
		hkSerializeMultiMap<const void*, int> m_pwIndexesFromReferencedPointer;
		Options m_startOptions;
};

// hkPackfileWriter::SECTION_TAG_TYPES (not in the shared symbol map)
extern "C" hkPackfileWriter::SectionTag DAT_143830420;

// Static helpers in hkPackfileWriter.cpp (not in the shared symbol map):
// finds the exact class of an object through the registry
extern "C" const hkClass* FUN_1417c72f0( const void* obj, const hkClass& klass, const hkVtableClassRegistry* reg );
// collects the pointers an object holds
extern "C" void FUN_1417c7370( const void* obj, const hkClass* klass, hkRelocationInfo& reloc, hkBool writeSerializedFalse );

// src: PC_PDB_2019 0x1417c6b80
void hkPackfileWriter::addObject( const void* pointer, const hkClass& klass, const hkVtableClassRegistry* classRegistry, AddObjectListener* addListener, SectionTag sectionTag )
{
	if ( m_knownObjects.hasKey( pointer ) )
	{
		return;
	}

	const hkClass* exactClass = FUN_1417c72f0( pointer, klass, classRegistry );
	if ( exactClass )
	{
		AddObjectListener::ObjectPointer objP = pointer;
		AddObjectListener::ClassPointer klassP = exactClass;
		if ( addListener )
		{
			addListener->addObjectCallback( objP, klassP );
		}
		if ( objP )
		{
			if ( !notDuplicateMetaData( objP, klassP ) )
			{
				return;
			}
			if ( pointer != objP && m_knownObjects.hasKey( objP ) )
			{
				return;
			}
			m_knownObjects.insert( pointer, m_pendingWrites.getSize() );
			if ( objP != pointer )
			{
				m_knownObjects.insert( objP, m_pendingWrites.getSize() );
				m_replacements.insert( objP, pointer );
			}
			addPendingWrite( objP, *klassP, pointer, klass, sectionTag );

			hkRelocationInfo reloc;
			FUN_1417c7370( objP, klassP, reloc, m_startOptions.m_writeSerializedFalse );

			for ( int i = 0; i < reloc.m_global.getSize(); ++i )
			{
				const hkRelocationInfo::Global& global = reloc.m_global[i];
				void* globalAddress = global.m_toAddress;
				const hkClass* globalClass = global.m_toClass;
				if ( globalClass && globalAddress )
				{
					if ( global.m_related && !m_sectionOverrideByPointer.hasKey( globalAddress ) )
					{
						m_sectionOverrideByPointer.insert( globalAddress, m_sectionOverrideByPointer.getWithDefault( objP, sectionTagToIndex( sectionTag ) ) );
					}
					addObject( globalAddress, *globalClass, classRegistry, addListener, sectionTag );
					if ( objP != globalAddress )
					{
						int pwIndex = m_knownObjects.getWithDefault( globalAddress, -1 );
						if ( pwIndex != -1 )
						{
							m_pwIndexesFromReferencedPointer.insert( objP, pwIndex );
						}
					}
				}
			}
			addObject( klassP, DAT_145b07d70, classRegistry, addListener, DAT_143830420 );
		}
		else
		{
			m_knownObjects.insert( pointer, INDEX_IGNORE );
		}
	}
	else
	{
		{
			char assertBuf[512];
			hkErrStream ostr( assertBuf, sizeof( assertBuf ) );
			ostr << "Found an un-registered class derived from " << klass.getName() << DAT_142dc7880 << DAT_142dc78c8 << DAT_142dc7900;
			FUN_1416ddfb0( 0xabbaabba, assertBuf, "Packfile\\hkPackfileWriter.cpp", 0x113 );
		}
		m_knownObjects.insert( pointer, INDEX_IGNORE );
		hkVariant v = { const_cast<void*>( pointer ), &klass };
		m_objectsWithUnregisteredClass.pushBack( v );
	}
}
