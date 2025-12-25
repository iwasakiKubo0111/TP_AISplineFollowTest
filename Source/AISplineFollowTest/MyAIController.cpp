// Fill out your copyright notice in the Description page of Project Settings.


#include "MyAIController.h"
#include <NavigationSystem.h>
#include "NavigationPath.h"
#include "MyPathVisualizer.h"

void AMyAIController::BeginPlay()
{
	GetWorld()->GetTimerManager().SetTimer(
		DelayTimerHandle,
		this,
		&AMyAIController::StartMove,
		2.0f,
		false);

	UE_LOG(LogTemp, Log, TEXT("Called AMyAIController::BeginPlay"));

}

void AMyAIController::StartMove()
{
	APawn* MyPawn = GetPawn();
	FVector StartLocation = MyPawn->GetActorLocation();
	FVector EndLocation = FVector(1325.934391f, 2182.33838f, 245.524762f); // 目的地

	// Navigation System を取得
	UNavigationSystemV1* NavSys = FNavigationSystem::GetCurrent<UNavigationSystemV1>(GetWorld());
	if (NavSys == nullptr) return;

	UE_LOG(LogTemp, Log, TEXT("NavSys Valid"));

	// 経路を計算
	UNavigationPath* NavPath = NavSys->FindPathToLocationSynchronously(
		GetWorld(),
		StartLocation,
		EndLocation,
		this
	);

	TArray<FVector> Points;

	if (NavPath && NavPath->IsValid())
	{
		UE_LOG(LogTemp, Log, TEXT("NavPath Valid"));

		// PathPoints をログ出力など
		for (const FNavPathPoint& Point : NavPath->PathPoints)
		{
			Points.Add(Point);
			DrawDebugSphere(GetWorld(), Point, 20.0f, 12, FColor::Red, false, 300.0f);
			UE_LOG(LogTemp, Log, TEXT("Nav Point: %s"), *Point.Location.ToString());
		}

		AMyPathVisualizer* Viz = GetWorld()->SpawnActor<AMyPathVisualizer>(AMyPathVisualizer::StaticClass(), FVector::ZeroVector, FRotator::ZeroRotator);

		if (Viz)
		{
			Viz->SetPathPoints(Points);
		}

	}



}
