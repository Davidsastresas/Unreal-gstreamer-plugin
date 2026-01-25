#pragma once

// Shared.h already includes CoreMinimal.h first
#include "Shared.h"
#include "UObject/Package.h"
#include "UObject/UObjectGlobals.h"

DECLARE_LOG_CATEGORY_EXTERN(LogGStreamer, Log, All);

template<typename T>
T* NewUniqueObject(const TCHAR* Name)
{
	auto Outer = (UObject*)GetTransientPackage();
	FName UniqName = MakeUniqueObjectName(Outer, T::StaticClass(), Name);
	auto Object = NewObject<T>(Outer, UniqName);
	return Object;
}
