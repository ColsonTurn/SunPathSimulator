#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "SunController.generated.h"

class ADirectionalLight;

UCLASS()
class MYPROJECT_API ASunController : public AActor
{
	GENERATED_BODY()

public:
	ASunController();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Sun")
	TObjectPtr<ADirectionalLight> TargetSunLight;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Sun|Location")
	float Latitude = 40.7128f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Sun|Location")
	float Longitude = -74.0060f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Sun|Location")
	float TimeZone = -5.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Sun|Location")
	bool bIsDaylightSavingTime = false;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Sun|DateTime", meta = (ClampMin = "1900", ClampMax = "2100"))
	int32 Year = 2026;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Sun|DateTime", meta = (ClampMin = "1", ClampMax = "12"))
	int32 Month = 6;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Sun|DateTime", meta = (ClampMin = "1", ClampMax = "31"))
	int32 Day = 21;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Sun|DateTime", meta = (ClampMin = "0.0", ClampMax = "23.99"))
	float TimeOfDayHours = 12.0f;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Sun|Output")
	float CurrentElevation = 0.0f;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Sun|Output")
	float CurrentAzimuth = 0.0f;

	UFUNCTION(BlueprintCallable, Category = "Sun")
	void UpdateSunPosition();

	UFUNCTION(BlueprintCallable, Category = "Sun")
	FString SetTimeFromMinutes(float TotalMinutes);

	UFUNCTION(BlueprintPure, Category = "Sun")
	FString GetFormattedTime() const;

	UFUNCTION(BlueprintCallable, Category = "Sun")
	void ApplyLocationAndDateFromStrings(
		const FString& LatStr,
		const FString& LonStr,
		const FString& TimeZoneStr,
		bool bInDST,
		const FString& YearStr,
		const FString& MonthStr,
		const FString& DayStr
	);

	UFUNCTION(BlueprintPure, Category = "Sun")
	FString GetTelemetryText() const;

protected:
	virtual void BeginPlay() override;
	virtual void OnConstruction(const FTransform& Transform) override;
};