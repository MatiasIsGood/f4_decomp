// src/f4staging/f4blk_141a90000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "hkMultiMap.h"

// @f4 0x141a9c0a0
#pragma push_macro("HK_MONITOR_ADD_VALUE")
#pragma push_macro("HK_MONITOR_ADD_VALUE_INTERN")
#pragma push_macro("HK_MONITOR_COMMAND_ADD_VALUE")
#pragma push_macro("HK_MONITOR_COMMAND_BEGIN_TIMER")
#pragma push_macro("HK_MONITOR_COMMAND_END_TIMER")
#pragma push_macro("HK_MONITOR_TYPE_INT")
#pragma push_macro("HK_MONITOR_TYPE_TIMER")
#pragma push_macro("HK_TIMER_BEGIN")
#pragma push_macro("HK_TIMER_END")
#pragma push_macro("HK_TIMER_INTERN")
namespace f4m_141a9c0a0 {

class hkMonitorStream;

// hkMonitorStream__m_instance, the thread-local slot of the monitor stream (not named in the shared map).
extern "C" hkThreadLocalData<hkMonitorStream*> DAT_145b02f18;

// Havok 2014.1 hkMonitorStream.h, hkMonitorStream.inl, only what this function uses.
class hkMonitorStream
{
	public:

		typedef hkUint32 TimerValue;

		static hkMonitorStream& getInstance()
		{
			return *DAT_145b02f18.getData();
		}

		__forceinline char* __cdecl getEnd() { return m_end.val(); }
		__forceinline char* __cdecl getCapacityMinus16() { return m_capacityMinus16.val(); }
		__forceinline hkBool __cdecl memoryAvailable( ) { return getEnd() < getCapacityMinus16(); }
		__forceinline void __cdecl setEnd(char* ptr) {  m_end = ptr; }

		struct Command
		{
			const char* m_commandAndMonitor;
		};

		struct AddValueCommand : public hkMonitorStream::Command
		{
			float m_value;
		};

		struct TimerCommand : public hkMonitorStream::Command
		{
			TimerValue m_time0;
			TimerValue m_time1;

			__forceinline void setTime() { m_time0 = static_cast<hkUint32>( __rdtsc() ); }
		};

	protected:

		hkPadSpu<char*> m_start;
		hkPadSpu<char*> m_end;
		hkPadSpu<char*> m_capacity;
		hkPadSpu<char*> m_capacityMinus16;
		hkBool m_isBufferAllocatedOnTheHeap;
};

#define HK_MONITOR_TYPE_TIMER "t"
#define HK_MONITOR_TYPE_INT "i"
#define HK_MONITOR_COMMAND_BEGIN_TIMER "T"
#define HK_MONITOR_COMMAND_END_TIMER "E"
#define HK_MONITOR_COMMAND_ADD_VALUE "M"
#define HK_MONITOR_ADD_VALUE_INTERN( STREAM, NAME, VALUE, MONITOR_TYPE ) { if ( STREAM.memoryAvailable() ) { hkMonitorStream::AddValueCommand* __restrict h = reinterpret_cast<hkMonitorStream::AddValueCommand*>((STREAM).getEnd()); h->m_commandAndMonitor = HK_MONITOR_COMMAND_ADD_VALUE MONITOR_TYPE NAME; h->m_value = VALUE; (STREAM).setEnd( (char*)(h+1) ); } }
#define HK_TIMER_INTERN( STREAM, NAME, COMMAND, OBJECT ) { if ( (STREAM).memoryAvailable() ) { hkMonitorStream::TimerCommand* __restrict h = reinterpret_cast<hkMonitorStream::TimerCommand*>((STREAM).getEnd()); h->m_commandAndMonitor = COMMAND HK_MONITOR_TYPE_TIMER NAME; h->setTime(); (STREAM).setEnd( (char*)(h+1) ); } }
#define HK_TIMER_BEGIN( NAME, OBJECT ) { hkMonitorStream& mStream = hkMonitorStream::getInstance(); HK_TIMER_INTERN( mStream, NAME, HK_MONITOR_COMMAND_BEGIN_TIMER, OBJECT ); }
#define HK_TIMER_END() { hkMonitorStream& mStream = hkMonitorStream::getInstance(); HK_TIMER_INTERN( mStream, "", HK_MONITOR_COMMAND_END_TIMER, 0 ); }
#define HK_MONITOR_ADD_VALUE( NAME, VALUE, MONITOR_TYPE ) { hkMonitorStream& mStream = hkMonitorStream::getInstance(); HK_MONITOR_ADD_VALUE_INTERN( mStream, NAME, VALUE, MONITOR_TYPE ); }

// hkError::messageWarning (name missing from the shared map)
int FUN_1416ddfb0(int id, const char* description, const char* file, int line);

// Havok 2014.1 hkVtableClassRegistry.h, only what this function uses.
class hkVtableClassRegistry : public hkReferencedObject, public hkSingleton<hkVtableClassRegistry>
{
	public:
		virtual void registerVtable( const void* vtable, const hkClass* klass );
		virtual const hkClass* getClassFromVtable( const void* vtable );
		virtual const hkClass* getClassFromVirtualInstance( const void* obj ) const;
};

class hkTypeInfo;
class hkTypeInfoRegistry;
class hkClassNameRegistry;

// Havok 2014.1 hkBuiltinTypeRegistry.h
class hkBuiltinTypeRegistry : public hkReferencedObject, public hkSingleton<hkBuiltinTypeRegistry>
{
	public:
		virtual hkTypeInfoRegistry* getTypeInfoRegistry() = 0;
		virtual hkClassNameRegistry* getClassNameRegistry() = 0;
		virtual hkVtableClassRegistry* getVtableClassRegistry() = 0;
		virtual void addType( const hkTypeInfo* info, const hkClass* klass );
		virtual void reinitialize() = 0;
};

// hkSingleton<hkBuiltinTypeRegistry>::s_instance (not named in the shared map)
extern hkBuiltinTypeRegistry* DAT_145b02b90;

// Havok 2014.1 hkOArchive.h, only what this function uses.
class hkOArchive : public hkReferencedObject
{
	public:
		virtual ~hkOArchive();
		int writeRaw( const void* buf, int nbytes );

	protected:
		hkRefPtr<hkStreamWriter> m_writer;
		hkBool m_byteSwap;
};

// hkOArchive::write8u, write32, write32u (names missing from the shared map)
void FUN_1417c5950(hkOArchive* archive, hkUchar u);
void FUN_1417c59e0(hkOArchive* archive, hkInt32 i);
void FUN_1417c5a10(hkOArchive* archive, hkInt32 i);

// Havok 2014.1 hkDisplaySerializeOStream.h
class hkDisplaySerializeOStream : public hkOArchive
{
};

// Havok 2014.1 hkVisualDebuggerProtocol.h
namespace hkVisualDebuggerProtocol
{
	enum BidirectionalCommands
	{
		HK_LIVE_OBJECT = 0x40
	};
}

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

		hkStructureLayout();
		hkStructureLayout( const LayoutRules& rules );

		static const LayoutRules MsvcWin32LayoutRules;

	protected:
		LayoutRules m_rules;
};

// Havok 2014.1 hkObjectCopier.h
class hkObjectCopier
{
	public:
		enum ObjectCopierFlagBits
		{
			FLAG_NONE = 0x0,
			FLAG_APPLY_DEFAULT_IF_SERIALIZE_IGNORED = 0x1,
			FLAG_RESPECT_SERIALIZE_IGNORED = 0x2
		};
		typedef hkFlags<ObjectCopierFlagBits, hkUint32> ObjectCopierFlags;
};

// Havok 2014.1 hkPlatformObjectWriter.h
class hkPlatformObjectWriter
{
	public:
		class Cache;
};

// Havok 2014.1 hkPackfileWriter.h, only what this function uses.
class hkPackfileWriter : public hkReferencedObject
{
	public:
		class AddObjectListener;

		struct Options
		{
			Options()
				:	m_userTag(0),
				m_writeMetaInfo(false),
				m_writeSerializedFalse(false),
				m_contentsVersion(0)
			{
			}

			hkUint32 m_userTag;
			hkStructureLayout m_layout;
			hkBool m_writeMetaInfo;
			hkBool m_writeSerializedFalse;
			const char* m_contentsVersion;
			hkArray<hkUint16> m_truePredicates;
		};
};

// Havok 2014.1 hkSerializeUtil.h, only what this function uses.
namespace hkSerializeUtil
{
	enum SaveOptionBits
	{
		SAVE_DEFAULT = 0x00
	};

	struct SaveOptions : public hkFlags<SaveOptionBits, int>
	{
		SaveOptions(SaveOptionBits b=SAVE_DEFAULT) : hkFlags<SaveOptionBits,int>(b) {}
	};

	hkResult __cdecl savePackfile( const void* object, const hkClass& klass, hkStreamWriter* writer, const hkPackfileWriter::Options& packFileOptions, hkPackfileWriter::AddObjectListener* userListener=0, SaveOptions options=SAVE_DEFAULT );
}

// Havok 2014.1 hkDataObjectImpl.h, only what this function uses.
class hkDataRefCounted
{
	public:
		virtual ~hkDataRefCounted() {}

		void removeReference() const
		{
			if(--m_count == 0 )
			{
				delete this;
			}
		}

		void removeExternalReference() const
		{
			m_memSizeAndExternalCount = (m_memSizeAndExternalCount & 0xFFFF0000) | (((m_memSizeAndExternalCount & 0xFFFF) - 1) & 0xFFFF);
			removeReference();
		}

		mutable hkUint32 m_memSizeAndExternalCount;
		mutable hkInt32 m_count;
};

class hkDataObjectImpl : public hkDataRefCounted
{
};

// Havok 2014.1 hkDataObject.h, hkDataObject.inl, only what this function uses.
class hkDataObject
{
	public:
		__forceinline ~hkDataObject()
		{
			if( m_impl )
			{
				m_impl->removeExternalReference();
			}
		}

	protected:
		hkDataObjectImpl* m_impl;
};

// Havok 2014.1 hkDataObject.h, only what this function uses.
class hkDataWorld : public hkReferencedObject
{
};

class hkDataClassNative;
class hkClassNameRegistry;
class hkTypeInfoRegistry;

// Havok 2014.1 hkCachedHashMap.h, hkStringMap.h, hkStorageStringMap.h, only the layout.
struct hkStringMapOperations
{
};

template <typename Operations, typename Allocator>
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

template <typename V, typename Allocator=hkContainerHeapAllocator>
class hkStringMap
{
	protected:
		hkCachedHashMap<hkStringMapOperations, Allocator> m_map;
};

template <typename V, typename Allocator=hkContainerHeapAllocator>
class hkStorageStringMap : public hkStringMap<V, Allocator>
{
};

// Havok 2014.1 hkFreeList.h, only the layout.
class hkFreeList
{
	public:
		struct Element
		{
			Element* m_next;
		};

		struct Block
		{
			Block* m_next;
			hk_size_t m_numElements;
		};

	protected:
		Element* m_free;
		hk_size_t m_elementSize;
		Block* m_lastIncrementalBlock;
		Block* m_activeBlocks;
		Block* m_freeBlocks;
		hk_size_t m_blockSize;
		hk_size_t m_align;
		hk_size_t m_numBlockElements;
		hkUint8* m_top;
		hkUint8* m_blockEnd;
		hkMemoryAllocator* m_elementAllocator;
		hkMemoryAllocator* m_blockAllocator;
		hk_size_t m_totalNumElements;

	public:
		hk_size_t m_numFreeElements;
};

// Havok 2014.1 hkTypeManager.h, only the layout.
class hkTypeManager : public hkReferencedObject
{
	public:
		enum SubType
		{
			SUB_TYPE_INVALID,
			SUB_TYPE_VOID,
			SUB_TYPE_BYTE,
			SUB_TYPE_REAL,
			SUB_TYPE_INT,
			SUB_TYPE_CSTRING,
			SUB_TYPE_CLASS,
			SUB_TYPE_POINTER,
			SUB_TYPE_ARRAY,
			SUB_TYPE_TUPLE,
			SUB_TYPE_COUNT_OF
		};

		struct Type;

		hkTypeManager();
		~hkTypeManager();

		Type* m_homogenousClass;
		Type* m_builtInTypes[SUB_TYPE_COUNT_OF];
		hkStorageStringMap<Type*> m_classMap;
		hkPointerMultiMap<hkUint32, Type*> m_typeMultiMap;
		hkFreeList m_typeFreeList;
};

// Havok 2014.1 hkDataObjectNative.h, only what this function uses.
class hkDataWorldNative : public hkDataWorld
{
	public:
		hkDataWorldNative( hkBool accessSerializeIgnored = false );
		~hkDataWorldNative();
		virtual hkDataObject getContents() const;
		void setContents( void* object, const hkClass& klass );

		hkRefPtr<const hkClassNameRegistry> m_reg;
		hkRefPtr<const hkVtableClassRegistry> m_vtable;
		hkRefPtr<const hkTypeInfoRegistry> m_infoReg;
		mutable hkStringMap<hkDataClassNative*> m_classes;
		hkVariant m_contents;
		hkBool m_accessSerializeIgnored;
		hkTypeManager m_typeManager;
		hkArray<hkUint8> m_buffer;
};

// Havok 2014.1 hkTagfileWriter.h
class hkTagfileWriter : public hkReferencedObject
{
	public:
		class AddDataObjectListener : public hkReferencedObject
		{
			public:
				virtual hkDataObject addDataObjectCallback( const hkDataObject& object ) = 0;
		};

		struct Options
		{
			Options():
				m_verbose(false),
				m_exact(true),
				m_writeSerializeIgnored(false)
			{
			}

			hkBool m_verbose;
			hkBool m_exact;
			hkBool m_writeSerializeIgnored;
			hkArray<hkUint16> m_truePredicates;
		};

		virtual hkResult save( const hkDataObject& obj, hkStreamWriter* stream, AddDataObjectListener* userListener, const Options& options = Options()) = 0;
};

// Havok 2014.1 hkBinaryTagfileWriter.h
class hkBinaryTagfileWriter : public hkTagfileWriter
{
	public:
		virtual hkResult save( const hkDataObject& obj, hkStreamWriter* stream, AddDataObjectListener* userListener, const Options& options = Options() );
};

// Havok 2014.1 hkObjectSerialize.h
class hkObjectSerialize
{
	public:
		static void __cdecl writeObject( hkDisplaySerializeOStream* stream,
						hkReferencedObject* object,
						bool writePacketSize,
						bool writePackfile,
						hkStructureLayout layout = hkStructureLayout::MsvcWin32LayoutRules,
						hkPlatformObjectWriter::Cache* cache = 0,
						hkObjectCopier::ObjectCopierFlags flags = hkObjectCopier::FLAG_RESPECT_SERIALIZE_IGNORED);
	protected:
		hkObjectSerialize() {}
};

// src: PC_PDB_2019 0x141a9c0a0
void hkObjectSerialize::writeObject( hkDisplaySerializeOStream* stream, hkReferencedObject* objectParam, bool writePacketSize, bool writePackfile, hkStructureLayout layout, hkPlatformObjectWriter::Cache* cache, hkObjectCopier::ObjectCopierFlags flags )
{
	// Q14: a working copy of the object parameter, written only for the bytes. With it the compiler leaves the
	// parameter's home slot free and keeps the unused hkResult of save / savePackfile there, as the game's frame
	// does (rbx/rsi saved in home slots, rdi/r12 pushed); without it that hkResult gets a frame slot and every
	// frame local sits 8 bytes off. It changes nothing else.
	hkReferencedObject* object = objectParam;   // src: reasoned (same value as the parameter)

	HK_TIMER_BEGIN("write obj", 0);

	hkArray<char> buf;
	hkOstream ostream(buf);

	const hkClass* klass = DAT_145b02b90->getVtableClassRegistry()->getClassFromVirtualInstance(object);
	if (klass)
	{
		if (!writePackfile)
		{
			hkDataWorldNative world;
			world.setContents(object, *klass);
			hkBinaryTagfileWriter().save(world.getContents(), ostream.getStreamWriter(), 0);
		}
		else
		{
			hkPackfileWriter::Options options;
			options.m_layout = layout;
			hkSerializeUtil::savePackfile(object, *klass, ostream.getStreamWriter(), options);
		}

		int packetSize = buf.getSize() + 5;
		if (writePacketSize)
		{
			FUN_1417c5a10(stream, packetSize);
		}
		HK_MONITOR_ADD_VALUE("bytes", float(packetSize), HK_MONITOR_TYPE_INT);

		FUN_1417c5950(stream, hkVisualDebuggerProtocol::HK_LIVE_OBJECT);
		FUN_1417c59e0(stream, buf.getSize());
		stream->writeRaw(buf.begin(), buf.getSize());

		HK_TIMER_END();
	}
	else
	{
		char assertBuf[512];
		hkErrStream ostr(assertBuf, sizeof(assertBuf));
		ostr << "Class not found";
		FUN_1416ddfb0(0x472133e, assertBuf, "Serialize\\hkObjectSerialize.cpp", 318);
	}
}
}   // namespace f4m_141a9c0a0
#pragma pop_macro("HK_MONITOR_ADD_VALUE")
#pragma pop_macro("HK_MONITOR_ADD_VALUE_INTERN")
#pragma pop_macro("HK_MONITOR_COMMAND_ADD_VALUE")
#pragma pop_macro("HK_MONITOR_COMMAND_BEGIN_TIMER")
#pragma pop_macro("HK_MONITOR_COMMAND_END_TIMER")
#pragma pop_macro("HK_MONITOR_TYPE_INT")
#pragma pop_macro("HK_MONITOR_TYPE_TIMER")
#pragma pop_macro("HK_TIMER_BEGIN")
#pragma pop_macro("HK_TIMER_END")
#pragma pop_macro("HK_TIMER_INTERN")

// @f4 0x141a9c420
#pragma push_macro("HK_MONITOR_ADD_VALUE")
#pragma push_macro("HK_MONITOR_ADD_VALUE_INTERN")
#pragma push_macro("HK_MONITOR_COMMAND_ADD_VALUE")
#pragma push_macro("HK_MONITOR_COMMAND_BEGIN_TIMER")
#pragma push_macro("HK_MONITOR_COMMAND_END_TIMER")
#pragma push_macro("HK_MONITOR_TYPE_INT")
#pragma push_macro("HK_MONITOR_TYPE_TIMER")
#pragma push_macro("HK_TIMER_BEGIN")
#pragma push_macro("HK_TIMER_END")
#pragma push_macro("HK_TIMER_INTERN")
namespace f4m_141a9c420 {
class hkMonitorStream;

// hkMonitorStream::m_instance, the thread-local slot of the monitor stream (not named in the shared map)
extern "C" hkThreadLocalData<hkMonitorStream*> DAT_145b02f18;

// Havok 2014.1 hkMonitorStream.h, hkMonitorStream.inl, only what this function uses
class hkMonitorStream
{
	public:

		typedef hkUint32 TimerValue;

		static hkMonitorStream& getInstance()
		{
			return *DAT_145b02f18.getData();
		}

		__forceinline char* __cdecl getEnd() { return m_end.val(); }
		__forceinline char* __cdecl getCapacityMinus16() { return m_capacityMinus16.val(); }
		__forceinline hkBool __cdecl memoryAvailable( ) { return getEnd() < getCapacityMinus16(); }
		__forceinline void __cdecl setEnd(char* ptr) {  m_end = ptr; }

		struct Command
		{
			const char* m_commandAndMonitor;
		};

		struct AddValueCommand : public hkMonitorStream::Command
		{
			float m_value;
		};

		struct TimerCommand : public hkMonitorStream::Command
		{
			TimerValue m_time0;
			TimerValue m_time1;

			__forceinline void setTime() { m_time0 = static_cast<hkUint32>( __rdtsc() ); }
		};

	protected:

		hkPadSpu<char*> m_start;
		hkPadSpu<char*> m_end;
		hkPadSpu<char*> m_capacity;
		hkPadSpu<char*> m_capacityMinus16;
		hkBool m_isBufferAllocatedOnTheHeap;
};

#define HK_MONITOR_TYPE_TIMER "t"
#define HK_MONITOR_TYPE_INT "i"
#define HK_MONITOR_COMMAND_BEGIN_TIMER "T"
#define HK_MONITOR_COMMAND_END_TIMER "E"
#define HK_MONITOR_COMMAND_ADD_VALUE "M"
#define HK_TIMER_INTERN( STREAM, NAME, COMMAND, OBJECT ) { if ( (STREAM).memoryAvailable() ) { hkMonitorStream::TimerCommand* __restrict h = reinterpret_cast<hkMonitorStream::TimerCommand*>((STREAM).getEnd()); h->m_commandAndMonitor = COMMAND HK_MONITOR_TYPE_TIMER NAME; h->setTime(); (STREAM).setEnd( (char*)(h+1) ); } }
#define HK_MONITOR_ADD_VALUE_INTERN( STREAM, NAME, VALUE, MONITOR_TYPE ) { if ( STREAM.memoryAvailable() ) { hkMonitorStream::AddValueCommand* __restrict h = reinterpret_cast<hkMonitorStream::AddValueCommand*>((STREAM).getEnd()); h->m_commandAndMonitor = HK_MONITOR_COMMAND_ADD_VALUE MONITOR_TYPE NAME; h->m_value = VALUE; (STREAM).setEnd( (char*)(h+1) ); } }
#define HK_TIMER_BEGIN( NAME, OBJECT ) { hkMonitorStream& mStream = hkMonitorStream::getInstance(); HK_TIMER_INTERN( mStream, NAME, HK_MONITOR_COMMAND_BEGIN_TIMER, OBJECT ); }
#define HK_TIMER_END() { hkMonitorStream& mStream = hkMonitorStream::getInstance(); HK_TIMER_INTERN( mStream, "", HK_MONITOR_COMMAND_END_TIMER, 0 ); }
#define HK_MONITOR_ADD_VALUE( NAME, VALUE, MONITOR_TYPE ) { hkMonitorStream& mStream = hkMonitorStream::getInstance(); HK_MONITOR_ADD_VALUE_INTERN( mStream, NAME, VALUE, MONITOR_TYPE ); }

// hkError::messageWarning (not in the shared map)
int FUN_1416ddfb0(int id, const char* description, const char* file, int line);

// Havok 2014.1 hkClass.h
class hkClass
{
	public:
		hkBool isSuperClass(const hkClass& k) const;
};

// hkReferencedObjectClass (not in the shared map)
extern "C" const hkClass DAT_145b06e30;

// Havok 2014.1 hkClassNameRegistry.h
class hkClassNameRegistry : public hkReferencedObject
{
	public:
		virtual const char* getName() const = 0;
		virtual const hkClass* getClassByName(const char* className) const = 0;
};

class hkTypeInfoRegistry;
class hkVtableClassRegistry;

// Havok 2014.1 hkBuiltinTypeRegistry.h
class hkBuiltinTypeRegistry : public hkReferencedObject
{
	public:
		virtual hkTypeInfoRegistry* getTypeInfoRegistry() = 0;
		virtual hkClassNameRegistry* getClassNameRegistry() = 0;
};

// hkSingleton<hkBuiltinTypeRegistry>::s_instance (not in the shared map)
extern hkBuiltinTypeRegistry* DAT_145b02b90;

// Havok 2014.1 hkResource.h
class hkResource : public hkReferencedObject
{
	public:
		struct Export
		{
			const char* name;
			void* data;
		};

		struct Import
		{
			const char* name;
			void** location;
		};

		virtual const char* getName() const = 0;
		virtual ~hkResource() { }
		virtual void callDestructors() { }
		virtual void getImportsExports( hkArray<Import>& impOut, hkArray<Export>& expOut ) const = 0;
		virtual void* getContentsPointer(const char* typeName, const hkTypeInfoRegistry* typeRegistry) const = 0;

		template<typename T>
		T* getContents() const;

		virtual const char* getContentsTypeName() const = 0;
};

// Havok 2014.1 hkObjectResource.h
class hkObjectResource : public hkResource
{
};

// Havok 2014.1 hkSerializeUtil.h
namespace hkSerializeUtil
{
	struct ErrorDetails;

	enum LoadOptionBits
	{
		LOAD_DEFAULT			= 0x00,
		LOAD_FAIL_IF_VERSIONING	= 0x01,
		LOAD_FORCED = 0x02,
	};

	struct LoadOptions : public hkFlags<LoadOptionBits, int>
	{
		LoadOptions(LoadOptionBits b=LOAD_DEFAULT) : hkFlags<LoadOptionBits,int>(b), m_classNameReg(0), m_typeInfoReg(0) {}

		const hkClassNameRegistry* m_classNameReg;
		const hkTypeInfoRegistry* m_typeInfoReg;
	};

	hkObjectResource* __cdecl loadOnHeap( const void* buf, int buflen, ErrorDetails* errorOut=0, LoadOptions options=LOAD_DEFAULT );
}

// Havok 2014.1 hkIArchive.h, hkIArchive.inl
class hkIArchive : public hkReferencedObject
{
	public:
		__forceinline hkInt32 read32()		{	hkInt32 t; readArrayGeneric(&t, sizeof(hkInt32), 1); return t;	}

		void readArrayGeneric(void* buf, int sizeelem, int nelem);
		int readRaw(void* buf, int nbytes);
};

// Havok 2014.1 hkDisplaySerializeIStream.h
class hkDisplaySerializeIStream : public hkIArchive
{
};

// Havok 2014.1 hkObjectSerialize.h
class hkObjectSerialize
{
	public:
		static hkReferencedObject* __cdecl readObject( hkDisplaySerializeIStream* stream, hkSerializeUtil::ErrorDetails& errorDetails );
};

// src: PC_PDB_2019 0x141a9c420
hkReferencedObject* hkObjectSerialize::readObject( hkDisplaySerializeIStream* stream, hkSerializeUtil::ErrorDetails& errorDetails )
{
	HK_TIMER_BEGIN("read obj", 0);

	hkArray<char> buf;
	int bufSize = stream->read32();
	buf.setSize(bufSize);
	stream->readRaw(buf.begin(), bufSize);

	HK_MONITOR_ADD_VALUE("bytes", float(bufSize), HK_MONITOR_TYPE_INT);

	hkObjectResource* res = hkSerializeUtil::loadOnHeap(buf.begin(), buf.getSize(), &errorDetails, hkSerializeUtil::LOAD_FAIL_IF_VERSIONING);
	hkReferencedObject* obj = 0;
	if (res)
	{
		const hkClassNameRegistry* classReg = DAT_145b02b90->getClassNameRegistry();
		const hkClass* klass = classReg->getClassByName( res->getContentsTypeName() );
		if (klass)
		{
			if ( DAT_145b06e30.isSuperClass(*klass) )
			{
				obj = res->getContents<hkReferencedObject>();
				obj->addReference();
			}
			else
			{
				char assertBuf[512];
				hkErrStream ostr(assertBuf, sizeof(assertBuf));
				ostr << "Object is not a referenced object.  Ignoring";
				FUN_1416ddfb0(0x4fda0111, assertBuf, "Serialize\\hkObjectSerialize.cpp", 370);
			}
		}
		else
		{
			char assertBuf[512];
			hkErrStream ostr(assertBuf, sizeof(assertBuf));
			ostr << "Object hkClass not found.  Ignoring.";
			FUN_1416ddfb0(0x4fda0112, assertBuf, "Serialize\\hkObjectSerialize.cpp", 375);
		}
		res->removeReference();
	}
	else
	{
		char assertBuf[512];
		hkErrStream ostr(assertBuf, sizeof(assertBuf));
		ostr << "Object could not be read from tagfile.";
		FUN_1416ddfb0(0x4fda0113, assertBuf, "Serialize\\hkObjectSerialize.cpp", 382);
	}

	HK_TIMER_END();
	return obj;
}
}   // namespace f4m_141a9c420
#pragma pop_macro("HK_MONITOR_ADD_VALUE")
#pragma pop_macro("HK_MONITOR_ADD_VALUE_INTERN")
#pragma pop_macro("HK_MONITOR_COMMAND_ADD_VALUE")
#pragma pop_macro("HK_MONITOR_COMMAND_BEGIN_TIMER")
#pragma pop_macro("HK_MONITOR_COMMAND_END_TIMER")
#pragma pop_macro("HK_MONITOR_TYPE_INT")
#pragma pop_macro("HK_MONITOR_TYPE_TIMER")
#pragma pop_macro("HK_TIMER_BEGIN")
#pragma pop_macro("HK_TIMER_END")
#pragma pop_macro("HK_TIMER_INTERN")

// @f4 0x141a9c7a0
namespace f4m_141a9c7a0 {
class hkOArchive {
public:
    hkUint8 m_pad[0x18];
    hkOArchive(hkStreamWriter* sw, hkBool byteSwap);
    virtual ~hkOArchive();
};

extern "C" {
    void FUN_1417c5a70(hkOArchive* oa, hkUint64 v);
    void FUN_1417c5a10(hkOArchive* oa, hkUint32 v);
    void FUN_1417c59e0(hkOArchive* oa, hkInt32 v);
}

struct LocalFixup {
    hkInt32 m_from;
    hkInt32 m_to;
};

struct GlobalFixup {
    hkInt32 m_from;
    hkInt32 m_pad0;
    hkUint64 m_to;
    hkUint64 m_class;
    hkUint64 m_pad1;
};

struct FixupData {
    hkArray<LocalFixup> m_localFixups;
    hkArray<GlobalFixup> m_globalFixups;
};

int writePacket(
    hkStreamWriter* writer,
    hkUint64 a,
    hkUint64 b,
    const void* payload,
    hkUint32 payloadSize,
    const FixupData* fixups,
    int byteSwap)
{
    hkOArchive oa(writer, byteSwap != 0);
    FUN_1417c5a70(&oa, a);
    if (!writer->isOk()) {
        return -1;
    }
    FUN_1417c5a70(&oa, b);
    if (!writer->isOk()) {
        return -1;
    }
    hkUint32 numLocal = (hkUint32)fixups->m_localFixups.getSize();
    FUN_1417c5a10(&oa, numLocal);
    int written = 0x14;
    for (hkUint32 i = 0; i < numLocal; ++i) {
        FUN_1417c59e0(&oa, fixups->m_localFixups[i].m_from);
        FUN_1417c59e0(&oa, fixups->m_localFixups[i].m_to);
        if (!writer->isOk()) {
            return -1;
        }
        written += 8;
    }
    hkUint32 numGlobal = (hkUint32)fixups->m_globalFixups.getSize();
    FUN_1417c5a10(&oa, numGlobal);
    written += 4;
    for (hkUint32 i = 0; i < numGlobal; ++i) {
        FUN_1417c59e0(&oa, fixups->m_globalFixups[i].m_from);
        FUN_1417c5a70(&oa, fixups->m_globalFixups[i].m_to);
        FUN_1417c5a70(&oa, fixups->m_globalFixups[i].m_class);
        if (!writer->isOk()) {
            return -1;
        }
        written += 0x14;
    }
    FUN_1417c5a10(&oa, payloadSize);
    if (!writer->isOk()) {
        return -1;
    }
    written += 4;
    writer->write(payload, (int)payloadSize);
    if (!writer->isOk()) {
        return -1;
    }
    written += (int)payloadSize;
    return written;
}
}   // namespace f4m_141a9c7a0

// @f4 0x141a9cfa0
namespace f4m_141a9cfa0 {
class hkTrackerLayoutCalculator;

// Havok 2014.1: hkTrackerTypeTreeNode.h
class hkTrackerTypeTreeNode
{
	public:
		static void __cdecl dumpType(const hkTrackerTypeTreeNode* node, hkOstream& stream);
};

// Havok 2014.1: hkStackTracer.h
class hkStackTracer
{
	public:
		class CallTree
		{
			public:
				struct Node;
				typedef int TraceId;

				int getCallStack( TraceId id, hkUlong* addrs, int maxAddrs ) const;
				int getCallStackSize(TraceId id) const;
				hkBool isEmpty() const;

			protected:
				hkArrayBase<Node> m_nodes;
				hkMemoryAllocator* m_allocator;
				int m_rootNode;
				int m_firstFreeNode;
		};

		hkStackTracer();
		virtual ~hkStackTracer();

		typedef void (__cdecl *printFunc)(const char*, void* context);

		void dumpStackTrace( const hkUlong* trace, int numtrace, printFunc pfunc, void* context=0 ) const;
		void getModuleInfo( printFunc pfunc, void* context=0 ) const;
};

class hkVdbStreamReportUtil;

// Havok 2014.1: hkMemorySnapshot.h
class hkMemorySnapshot
{
	public:
		typedef hkStackTracer::CallTree::TraceId TraceId;
		typedef int SourceId;
		typedef int ProviderId;

		enum StatusBits
		{
			STATUS_OVERHEAD,
			STATUS_USED,
			STATUS_UNUSED,
		};
		typedef hkEnum<StatusBits,hkInt8> Status;

		const hkStackTracer::CallTree& getCallTree() const { return m_callTree; }

		struct Allocation
		{
			const void* m_start;
			int m_size;
			SourceId m_sourceId;
			TraceId m_traceId;
			Status m_status;
		};

		struct Provider
		{
			char m_name[32];
			hkArrayBase<int> m_parentIndices;
		};

	protected:
		friend class hkVdbStreamReportUtil;
		hkMemoryAllocator* m_mem;
		hkArrayBase<Allocation> m_allocations;
		hkArrayBase<Provider> m_providers;
		ProviderId m_routerWiring[5];
		hkStackTracer::CallTree m_callTree;
};

// Havok 2014.1: hkFreeList.h
class hkFreeList
{
	public:
		struct Element;
		struct Block;

	protected:
		Element* m_free;
		hk_size_t m_elementSize;
		Block* m_lastIncrementalBlock;
		Block* m_activeBlocks;
		Block* m_freeBlocks;
		hk_size_t m_blockSize;
		hk_size_t m_align;
		hk_size_t m_numBlockElements;
		hkUint8* m_top;
		hkUint8* m_blockEnd;
		hkMemoryAllocator* m_elementAllocator;
		hkMemoryAllocator* m_blockAllocator;
		hk_size_t m_totalNumElements;

	public:
		hk_size_t m_numFreeElements;
};

// Havok 2014.1: hkTrackerScanSnapshot.h
class hkTrackerScanSnapshot : public hkReferencedObject
{
	public:
		typedef hkTrackerTypeTreeNode Node;

		struct Block
		{
			const Node* m_type;
			const hkUint8* m_start;
			hk_size_t m_size;
			int m_arraySize;
			int m_startReferenceIndex;
			int m_numReferences;
		};

		const hkArray<Block*>& getBlocks() const { return m_blocks; }
		const hkMemorySnapshot& getRawSnapshot() const { return m_rawSnapshot; }
		inline Block*const* getBlockReferences(const Block* block) const;

	protected:
		hkArray<Block*> m_blocks;
		hkPointerMap<const void*, Block*> m_blockMap;
		hkMemorySnapshot m_rawSnapshot;
		hkArray<Block*> m_references;
		hkFreeList m_blockFreeList;
		hkRefPtr<hkTrackerLayoutCalculator> m_layoutCalc;
		hkPointerMap<hkUlong, int> m_traceMap;
		hkArray<char> m_traceText;
		hkArray<char> m_typeText;
		hkArray<char> m_memSysStatistics;
};

hkTrackerScanSnapshot::Block*const* hkTrackerScanSnapshot::getBlockReferences(const Block* block) const
{
	return m_references.begin() + block->m_startReferenceIndex;
}

// Havok 2014.1: hkVdbStreamReportUtil.h
class hkVdbStreamReportUtil
{
	public:
		typedef hkPointerMap<const hkTrackerScanSnapshot::Block*, const hkTrackerScanSnapshot::Block*> ParentMap;

		static void __cdecl generateReport( const hkTrackerScanSnapshot* scanSnapshot, hkOstream& stream );
};

void _writeMemorySystemStats( const hkTrackerScanSnapshot* scanSnapshot, hkOstream* stream );
extern "C" hkUint64 hkGetSystemTime();
// hkVdbStreamReportUtil.cpp module and location print callbacks
extern "C" void FUN_141a9d920( const char* text, void* context );
extern "C" void FUN_141a9d960( const char* text, void* context );

struct LocationContext
{
	hkOstream* m_stream;
	const hkArray<hkUlong>* m_locations;
	int m_index;
};

// src: PC_PDB_2019 0x141a9cfa0
void hkVdbStreamReportUtil::generateReport( const hkTrackerScanSnapshot* scanSnapshot, hkOstream& stream )
{
	hkPointerMap<const hkTrackerTypeTreeNode*, int> typeMap;
	hkPointerMap<hkUlong, int> locationMap;
	ParentMap parentMap;
	hkPointerMap<int, int> callStackMap;
	hkStackTracer tracer;

	const hkMemorySnapshot& rawSnapshot = scanSnapshot->getRawSnapshot();
	const hkStackTracer::CallTree& callTree = rawSnapshot.getCallTree();
	const hkArray<hkTrackerScanSnapshot::Block*>& blocks = scanSnapshot->getBlocks();

	if ( blocks.getSize() && callTree.isEmpty() )
	{
		stream << "#NOTE: Could not retrieve stack information. Are you using the hkCheckingMemorySystem?\n#\n";
	}

	stream << "#V <integer> - Version number\n";
	stream << "#Date(ts=<timestamp>) - Date of capture\n";
	stream << "#Module(mod=<platform-dependent module/symbol identifier string>) - Module information\n";
	stream << "#Statistics(str=<string>) - Raw memory system Statistics\n";
	stream << "#Provider(id=<provider id>, name=<name>, parIds=[<parent>*]) - Hierarchy of providers (allocators)\n";
	stream << "#Router(temp=<provider id>, stack=<provider id>, heap=<provider id>, debug=<provider id>, solver=<provider id>) - Memory router wiring\n";
	stream << "#Allocation(addr=<address>, size=<size>, provId=<provider id>, status=<status>, callstackId=<callstack id>) - Allocation report\n";
	stream << "#Type(id=<type id>, name=<type name>) - Block type definition\n";
	stream << "#Block(id=<block id>, typeId=<type id>, addr=<address>, size=<size>) - Tracker block report\n";
	stream << "#References(blockId=<block id>, refIds=[<owned block id>+]) - Blocks referenced by a given block\n";
	stream << "#Callstack(id=<callstack id>, locations=[<location>+]) - Callstack declaration for a specific address\n";
	stream << "#Location(loc=<location>, str=<string name>) - Program location\n";
	stream << "V 1\n";

	stream << "Date( ts=" << hkGetSystemTime() << " )\n";

	tracer.getModuleInfo( FUN_141a9d920, &stream );

	_writeMemorySystemStats( scanSnapshot, &stream );

	for ( int i = 0; i < rawSnapshot.m_providers.getSize(); i++ )
	{
		const hkMemorySnapshot::Provider& provider = rawSnapshot.m_providers[i];
		stream.printf( "Provider( id=%i, name='%s', parIds=[", i, provider.m_name );
		for ( int j = 0; j < provider.m_parentIndices.getSize(); j++ )
		{
			stream.printf( "%i", provider.m_parentIndices[j] );
			if ( j != provider.m_parentIndices.getSize() - 1 )
			{
				stream << ',';
			}
		}
		stream.printf( "] )\n" );
	}

	stream.printf( "Router( temp=%i, stack=%i, heap=%i, debug=%i, solver=%i )\n",
		rawSnapshot.m_routerWiring[0], rawSnapshot.m_routerWiring[1], rawSnapshot.m_routerWiring[2],
		rawSnapshot.m_routerWiring[3], rawSnapshot.m_routerWiring[4] );

	for ( int i = 0; i < rawSnapshot.m_allocations.getSize(); i++ )
	{
		const hkMemorySnapshot::Allocation& alloc = rawSnapshot.m_allocations[i];

		if ( alloc.m_traceId != -1 && callStackMap.getWithDefault( alloc.m_traceId, 0 ) == 0 )
		{
			hkArray<hkUlong> callStack;
			const int size = callTree.getCallStackSize( alloc.m_traceId );
			callStack.setSize( size );
			callTree.getCallStack( alloc.m_traceId, callStack.begin(), size );

			stream << "Callstack( id=" << alloc.m_traceId << ", locations=[";
			for ( int j = 0; j < callStack.getSize(); j++ )
			{
				stream << callStack[j];
				if ( j != callStack.getSize() - 1 )
				{
					stream << ',';
				}
				locationMap.insert( callStack[j], 0 );
			}
			stream << "] )\n";

			callStackMap.insert( alloc.m_traceId, 1 );
		}

		stream.printf( "Allocation( addr=0x%p, size=%i, provId=%i, status=%i", alloc.m_start, alloc.m_size, alloc.m_sourceId, int(alloc.m_status) );
		if ( alloc.m_traceId != -1 )
		{
			stream.printf( ", callstackId=%i", alloc.m_traceId );
		}
		stream << " )\n";
	}

	for ( int i = 0; i < blocks.getSize(); i++ )
	{
		const hkTrackerScanSnapshot::Block* block = blocks[i];
		const hkTrackerTypeTreeNode* type = block->m_type;

		int typeId;
		if ( typeMap.get( type, &typeId ) != HK_SUCCESS )
		{
			typeId = typeMap.getSize();
			stream << "Type( id=" << typeId << ", name='";
			hkTrackerTypeTreeNode::dumpType( block->m_type, stream );
			stream << "' )\n";
			typeMap.insert( type, typeId );
		}

		stream << "Block( id=" << i << ", typeId=" << typeId << ", addr=0x" << (const void*)block->m_start << ", size=" << hkUint32( block->m_size ) << " )\n";
	}

	{
		hkArray<hkUlong> locations;
		locations.reserve( locationMap.getSize() );
		for ( hkPointerMap<hkUlong, int>::Iterator it = locationMap.getIterator(); locationMap.isValid( it ); it = locationMap.getNext( it ) )
		{
			locations.pushBack( locationMap.getKey( it ) );
		}

		if ( locations.getSize() )
		{
			LocationContext context;
			context.m_stream = &stream;
			context.m_locations = &locations;
			context.m_index = 0;
			tracer.dumpStackTrace( locations.begin(), locations.getSize(), FUN_141a9d960, &context );
		}
	}

	{
		hkPointerMap<const hkTrackerScanSnapshot::Block*, int> blockMap;
		for ( int i = 0; i < blocks.getSize(); i++ )
		{
			blockMap.insert( blocks[i], i );
		}

		for ( int i = 0; i < blocks.getSize(); i++ )
		{
			const hkTrackerScanSnapshot::Block* block = blocks[i];
			hkTrackerScanSnapshot::Block*const* refs = scanSnapshot->getBlockReferences( block );

			hkArray<int> refIds;
			for ( int j = 0; j < block->m_numReferences; j++ )
			{
				const int refId = blockMap.getWithDefault( refs[j], -1 );
				if ( refId != -1 )
				{
					refIds.pushBack( refId );
				}
			}

			if ( refIds.getSize() )
			{
				stream << "References( blockId=" << i << ", refIds=[";
				for ( int j = 0; j < refIds.getSize(); j++ )
				{
					stream << refIds[j];
					if ( j != refIds.getSize() - 1 )
					{
						stream << ',';
					}
				}
				stream << "] )\n";
			}
		}
	}
}
}   // namespace f4m_141a9cfa0
