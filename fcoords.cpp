#include "common.h"
#include "stdafx.h"

#include "fcoords.h"
#include "membuffer.h"


void	  FVector::Load(CMEMBUFFER& mem) 
{
	float lTemp;
	mem.Read(&lTemp, sizeof(float)) ;
	X = lTemp;
	mem.Read(&lTemp, sizeof(float)) ;
	Y = lTemp;
	mem.Read(&lTemp, sizeof(float)) ;
	Z = lTemp;
}




void 	FMatrix::Load(CMEMBUFFER& mem)
{
	Row[0].Load(mem) ;
	Row[1].Load(mem) ;
	Row[2].Load(mem) ;
}
