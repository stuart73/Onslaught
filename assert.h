#ifndef ASSERT_H
#define ASSERT_H

extern void assert_handler(char *msg,char *file,int line);

#if TARGET == XBOX
	#ifdef _DEBUG
		#define ASSERT(e) 								\
		if (!(e))										\
		{												\
			assert_handler(NULL,__FILE__,__LINE__);		\
			__asm int 3									\
		}
		#define SASSERT(e,m)							\
		if (!(e))										\
		{												\
			assert_handler(m,__FILE__,__LINE__);		\
			__asm int 3									\
		}
	#else
		#define ASSERT(e)
		#define SASSERT(e,m)							\
		if (!(e))										\
		{												\
			assert_handler(m,__FILE__,__LINE__);		\
			__asm int 3									\
		}
	#endif
#endif

#if TARGET == PC

#ifndef ASSERT
	#ifdef _DEBUG
		#define ASSERT(e) 								\
		if (!(e))										\
		{												\
			assert_handler(NULL,__FILE__,__LINE__);		\
			__asm int 3									\
		}
	#else
		#define ASSERT(e)
	#endif
#endif

#ifndef SASSERT
	#ifdef _DEBUG
		#define SASSERT(e,m)							\
		if (!(e))										\
		{												\
			assert_handler(m,__FILE__,__LINE__);		\
			__asm int 3									\
		}
	#else
		#ifdef DEV_VERSION
			#define SASSERT(e,m)							\
			if (!(e))										\
			{												\
				assert_handler(m,__FILE__,__LINE__);		\
				_asm int 3									\
			}
		#else
			#define SASSERT(e,m)
		#endif
	#endif
#endif

#elif TARGET == PS2

#ifndef ASSERT
	#ifdef _DEBUG
		#define ASSERT(e)									\
		if( !(e) )											\
		{													\
			assert_handler( NULL, __FILE__, __LINE__ );		\
			asm( "break" );									\
		}
	#else
		#define ASSERT(e)
	#endif
#endif

#ifndef SASSERT
	#ifdef _DEBUG
		#define SASSERT(e,m)								\
		if( !(e) )											\
		{													\
			assert_handler( m, __FILE__, __LINE__ );		\
			asm( "break" );									\
		}
	#else
		#ifdef DEV_VERSION
			#define SASSERT(e,m)								\
			if( !(e) )											\
			{													\
				assert_handler( m, __FILE__, __LINE__ );		\
				asm( "break" );									\
			}
		#else
			#define SASSERT(e,m)
		#endif
	#endif
#endif

#endif

#endif	// ASSERT_H