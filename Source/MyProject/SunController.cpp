#include "SunController.h"
#include "Engine/DirectionalLight.h"
#include "SunPosition.h"

ASunController::ASunController()
{
	PrimaryActorTick.bCanEverTick = false;
}

void ASunController::BeginPlay()
{
	Super::BeginPlay();
	UpdateSunPosition();
}

void ASunController::OnConstruction(const FTransform& Transform)
{
	Super::OnConstruction(Transform);
	UpdateSunPosition();
}

void ASunController::UpdateSunPosition()
{
	if (!TargetSunLight)
	{
		return;
	}

	const int32 TotalSeconds = FMath::Clamp(FMath::RoundToInt(TimeOfDayHours * 3600.0f), 0, 86399);
	const int32 Hours = TotalSeconds / 3600;
	const int32 Minutes = (TotalSeconds % 3600) / 60;
	const int32 Seconds = TotalSeconds % 60;

	FSunPositionData SunData;
	USunPositionFunctionLibrary::GetSunPosition(
		Latitude,
		Longitude,
		TimeZone,
		bIsDaylightSavingTime,
		Year,
		Month,
		Day,
		Hours,
		Minutes,
		Seconds,
		SunData
	);

	CurrentElevation = SunData.CorrectedElevation;
	CurrentAzimuth = SunData.Azimuth;

	const FRotator NewRotation(CurrentElevation, CurrentAzimuth + 180.0f, 0.0f);
	TargetSunLight->SetActorRotation(NewRotation);
}

FString ASunController::SetTimeFromMinutes(float TotalMinutes)
{
	const int32 ClampedMinutes = FMath::Clamp(FMath::RoundToInt(TotalMinutes), 0, 1439);
	TimeOfDayHours = ClampedMinutes / 60.0f;
	UpdateSunPosition();
	return GetFormattedTime();
}

FString ASunController::GetFormattedTime() const
{
	const int32 TotalMinutes = FMath::Clamp(FMath::RoundToInt(TimeOfDayHours * 60.0f), 0, 1439);
	const int32 Hours24 = TotalMinutes / 60;
	const int32 Minutes = TotalMinutes % 60;

	const bool bIsPM = Hours24 >= 12;
	int32 Hours12 = Hours24 % 12;
	if (Hours12 == 0)
	{
		Hours12 = 12;
	}

	return FString::Printf(TEXT("%d:%02d %s"), Hours12, Minutes, bIsPM ? TEXT("PM") : TEXT("AM"));
}
void ASunController::ApplyLocationAndDateFromStrings(
	const FString& LatStr,
	const FString& LonStr,
	const FString& TimeZoneStr,
	bool bInDST,
	const FString& YearStr,
	const FString& MonthStr,
	const FString& DayStr)
{
	if (!LatStr.TrimStartAndEnd().IsEmpty())
	{
		Latitude = FMath::Clamp(FCString::Atof(*LatStr), -90.0f, 90.0f);
	}
	if (!LonStr.TrimStartAndEnd().IsEmpty())
	{
		Longitude = FMath::Clamp(FCString::Atof(*LonStr), -180.0f, 180.0f);
	}
	if (!TimeZoneStr.TrimStartAndEnd().IsEmpty())
	{
		TimeZone = FMath::Clamp(FCString::Atof(*TimeZoneStr), -12.0f, 14.0f);
	}

	bIsDaylightSavingTime = bInDST;

	if (!YearStr.TrimStartAndEnd().IsEmpty())
	{
		Year = FMath::Clamp(FCString::Atoi(*YearStr), 1900, 2100);
	}
	if (!MonthStr.TrimStartAndEnd().IsEmpty())
	{
		Month = FMath::Clamp(FCString::Atoi(*MonthStr), 1, 12);
	}
	if (!DayStr.TrimStartAndEnd().IsEmpty())
	{
		Day = FMath::Clamp(FCString::Atoi(*DayStr), 1, 31);
	}

	UpdateSunPosition();
}

FString ASunController::GetTelemetryText() const
{
	return FString::Printf(TEXT("Elevation: %.1f deg | Azimuth: %.1f deg"), CurrentElevation, CurrentAzimuth);
}