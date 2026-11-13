// 23/1 (JCL) Profiler!

#ifndef SIMPLE_MESHES

#if TARGET == PC

#include "cpu.h"
#define TIMER (RDTSC32())

#elif TARGET == PSX

#include <libapi.h>
#include <kernel.h>
extern __declspec(data) volatile int ProfilerTimerTick;
#define TimerToUse RCntCNT2
#define TIMER ProfilerTimerTick

#elif TARGET == PS2
#include "Platform.h"
#define TIMER (GetCycleCounter())

#elif TARGET == XBOX
#include "cpu.h"
#define TIMER (RDTSC32())
#endif



#define PROFILE_GRAPH_RECORDS 100

class PE
{
public:
	enum	EProfile
	{
		// Leave these globals ALONE!!!
		TotalGameCode = 0,
		TotalRender,
	
		// Rendering Stuff
		RenderBeginScene,
		RenderEndScene,
		RenderFlip,
		RenderCube,
		RenderSky,
		RenderMap,
		BuildMap,
		RenderImposters,
		RenderThings,
		RenderBlobShadows,
		RenderParticles,
		RenderParticleMeshes,
		RenderWater,
		RenderShadows,
		RenderShadowTextures,
		RenderHud,
		RenderCompass,
		RenderDebug,

		// Render details
		RDMeshVB,

		// Game Stuff
		TotalEventManager,
		ProcessParticles,
		InitialCollisionSetup,
		PossibleCollisionCheck,
		HighLevelCollisionOccured,
		RoundHit,
		RoundImpact,
		RoundHandleEvent,
		ColMovedSector,
		SphereLineCollision,
		SphereSphereCollision,
		CylinderCylinderCollision,
		MeshSphereCollision,
		MeshLineCollision,
		PolySphereCollision,
		PolyLineCollision,
		WorldLineCollisionSearch,
		ActorMove,
		ActorLFMove,
		RoundMove,
		UnitMove,
		GroundUnitMove,
		AirUnitMove,
		MoveThings,
		LOSCalculations,
		MapWhoSearches,
		UnitGetEmitter,
		GetRTEmitter,
		UnitAI,
		SquadAI,
		GeneralAI,
		AddEvent,
		AddDeletionCallback,
		MonitorDestruction,
		SPtrSetRemove,
		GetWorldTransforms,
		MCMechProcess,
		GroundVehicleGuide,

		InfluenceMapHandleEvent,
		FearGrid,
		RWRHandleEvent,
	
		VMRunning,
		IScriptHE,
		Compiling,

		PBSphereStart,
		PBSphereNext,
		PBLineStart,
		PBLineNext,

		// Particle Stuff
		PARTProcessAll,
		PARTProcessSprites,
		PARTProcessTrails,
		PARTProcessMeshes,
		PARTProcessEmitters,
		PARTProcessFoRs,
		PARTProcessTimelines,
		PARTDoInterpolation,
		PARTRender,
		PARTRenderSprites,
		PARTRenderTrails,
		PARTConstructList,
		PARTCacheVals,
		PARTEvalUVs,
		PARTCalcCols,
		PARTCalcGeom,
		PARTBuildGeom,
		PARTResetValidations,
		PARTGenericProcess,
		PARTProcessDescriptors,
		PARTCleanUpDead,
		PARTValidateAll,
		PARTDeleteAllInvalid,
		PARTInterpolate,

		// HUD Stuff
		HUDOnScreen,
		HUDTopLeft,
		HUDTopCentre,
		HUDTopRight,
		HUDCentre,
		HUDBottomLeft,
		HUDBottomCentre,
		HUDBottomRight,

		// Skeletal renderer
		SkeletalEverything,
		SkeletalRender,
		SkeletalBoneSetup,
		SkeletalVertexCalc,
		SkeletalShader,

		// Misc
	
		ShuffleDebris,		
		SetWorld,
		MMAlloc,
		MMFree,
		
		// Sound
		PlaySound,
		PlayEffect,
		UpdateSounds,
		
		// Landscape
		LandscapeTextureRebuild,
		Pinmapper,
		Shadowmapper,
		ShadowComposition,
		
		// Motion Controllers

		MCBuggy,

		// Leave this at the end
		ProfileCount
	};

	enum	ECounter
	{
		GWTCacheHits,				// All these counters reset to 0 every frame
		GWTCacheMisses,
		NumParticles,
		NumFoRs,
		VBufTextureOverruns,
		VBufTextureUnderruns,
		IBufTextureOverruns,
		IBufTextureUnderruns,

		// Particle
		PARTParticleCount,
		PARTFoRCount,
		PARTVFoRCount,
		PARTDeletedCount,
		PARTTrailsRejected,
		PARTTrailsDrawn,
		PARTSpritesTotal,
		PARTSpritesDrawn,
		PARTTrailsEmpty,

		// Renderer
		StaticMeshPolys,

		NonResettingStarthere,		// All the counters after this point do NOT get reset
									// every frame
		// Static meshes
		StaticMeshTotalTriangles,
		StaticMeshTotalStrips,
		StaticMeshMaxStripLength,
		StaticMeshAverageStripLength,

		CounterCount				// Leave this at the end		
	};

	enum	EMemoryMonitor
	{
			CTextureVideoMemory,
			CTextureMainMemory,
			CUMTextureMemory,
			VBufferMainMemory,
			VBufferVideoMemory,
			IBufferMainMemory,
			IBufferVideoMemory,
			SVBMainMemory,
			SVBVideoMemory,
			SIBMainMemory,
			SIBVideoMemory,
			RTVideoMemory,
			MeshPartCacheMemory,

			MemoryMonitorCount			// Leave this at the end		
	};

	enum	EProfilePage
	{
		// Leave this global page ALONE!
		Globals = 0,

		// Custiom pages here
		RenderOverview,
		RDetails,
		GameOverview,
		ParticleDetails,
		HudDetails,
		CollisionDetail,
		MissionScripting,
		SkeletalOverview,
		Misc,
		VBufTexture,
		EngineMainMemory,
		EngineVideoMemory,
		StaticMeshes,
		MotionControllers,
		Sound,
		RendererStats,
		Landscape,

		// Leave this at the end
		ProfilePageCount
	};
};

class	CProfile
{
public:
	ULONG	mStartTime;
	ULONG	mTotalTime, mLastTotalTime;
	ULONG	mGraphTimes[PROFILE_GRAPH_RECORDS];
	SINT	mPage;
	char	mName[50];
	SINT	mCalls, mLastCalls;
	SINT    mRecursiveCalled;
};

class	CCounter
{
public:
	SINT	mPage;
	char	mName[50];
	SINT	mCount;
	SINT	mMax;
	SINT	mMin;
};

class	CMemoryMonitor
{
public:
	SINT	mPage;
	char	mName[50];
	ULONG	mAllocated;
	ULONG	mMaxAllocated;
	ULONG	mMinAllocated;
	SINT	mNumber;
};

class	CProfiler
{
public:
	static	void	AddCount(PE::EProfile timer, ULONG count)	{mProfiles[timer].mTotalTime+=count;mProfiles[timer].mCalls++;};
	static	void	Start(PE::EProfile timer)	;
	static	void	End(PE::EProfile timer)					;
	static  void	Count(PE::ECounter counter);
	static  void	Count(PE::ECounter counter,int n);
	static  void	SetCount(PE::ECounter counter,int n);
	static	void	Allocate(PE::EMemoryMonitor,ULONG bytes);
	static	void	Free(PE::EMemoryMonitor,ULONG bytes);
	
	static	void	InitTimer(PE::EProfile timer, PE::EProfilePage page, char *name);
	static	void	InitCounter(PE::ECounter counter, PE::EProfilePage page, char *name);
	static	void	InitMemoryMonitor(PE::EMemoryMonitor monitor, PE::EProfilePage page, char *name);
	
	static	void	InitPage(PE::EProfilePage page, char *name);

	static	void	Init();
	static	void	ResetAll();
	static	void	NextPage();
	static	void	PrevPage();
	static  void	SelectionDown();
	static	void	SelectionUp();
	static	CProfile*	Fetch();
	static	void	ResetFetch();
	static	CCounter*	FetchCounter();
	static	void	ResetFetchCounter();
	static	CMemoryMonitor*	FetchMemoryMonitor();
	static	void	ResetFetchMemoryMonitor();
#if ( TARGET == PC ) || ( TARGET == PS2 )  || (TARGET == XBOX)
	static	void	DrawMemoryMonitor(CMemoryMonitor *p, SINT y);
	static	void	DrawCounter(CCounter *p, SINT y);
	static	void	DrawProfile(CProfile *p, SINT y);
	static	void	DrawProfileGraph(CProfile *p, SINT y); 
	static	void	DrawTitle(SINT y);
	static	void	DrawMemoryTotal(SINT number, ULONG total, ULONG min, ULONG max, SINT y);
#elif TARGET == PSX
	static	void	DrawProfile(CProfile *p, SINT y);
#endif

	static	void	ShowProfile();

private:
	static	CProfile	mProfiles[PE::ProfileCount];
	static  CCounter	mCounters[PE::CounterCount];
	static  CMemoryMonitor	mMemoryMonitors[PE::MemoryMonitorCount];
	static	SINT		mCurrentPage;
	static	SINT		mFetcher;
	static  SINT		mCounterFetcher;
	static	SINT		mMemoryMonitorFetcher;
	static	bool		mInitialised;

	static	int			mGraphPoint;
	static  int			mSelectedEntry;

	static	char		mPageNames[PE::ProfilePageCount][200];
};

class	CProfileTimer
{
public:
	CProfileTimer(PE::EProfile timer)
	{
		mTimer = timer;
		mStartTime = TIMER;
	};
	~CProfileTimer()
	{
		CProfiler::AddCount(mTimer,TIMER - mStartTime);
	};

protected:
	PE::EProfile	mTimer;
	ULONG		mStartTime;
};


// Macros

#if TARGET == PC 
#define _PROFILE
#endif

#ifdef XBOX_PROFILED
#define _PROFILE
#endif

#endif	// ifdef SIMPLE_MESHES

#ifdef _PROFILE
#define ENABLE_PROFILER 1
#else
#define ENABLE_PROFILER 0
#endif


#if ENABLE_PROFILER==1

#define STOP_PSX_PROF()			StopRCnt(TimerToUse)
#define START_PSX_PROF()		StartRCnt(TimerToUse)
#define PROFILE_FN(x)			CProfileTimer temp##x(PE::x)
#define PROFILE_START(x)		CProfiler::Start(PE::x)
#define PROFILE_END(x)			CProfiler::End(PE::x)
#define PROFILE_COUNT(x)		CProfiler::Count(PE::x)
#define PROFILE_COUNTN(x,y)		CProfiler::Count(PE::x,y)
#define PROFILE_SETCOUNT(x,y)	CProfiler::SetCount(PE::x,y)
#define PROFILE_ALLOCATE(x,y)	CProfiler::Allocate(PE::x,y)
#define PROFILE_FREE(x,y)		CProfiler::Free(PE::x,y)

#else

#define STOP_PSX_PROF()
#define START_PSX_PROF()
#define PROFILE_FN(x)
#define PROFILE_START(x)
#define PROFILE_END(x)
#define PROFILE_COUNT(x)
#define PROFILE_COUNTN(x,y)
#define PROFILE_SETCOUNT(x,y)	
#define PROFILE_ALLOCATE(x,y)	
#define PROFILE_FREE(x,y)		

#endif

