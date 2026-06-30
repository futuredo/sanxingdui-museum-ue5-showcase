#include "MuseumProject.h"

#include "Engine/World.h"
#include "EngineUtils.h"
#include "MuseumFeatureDirector.h"
#include "Modules/ModuleManager.h"
#include "TimerManager.h"

class FMuseumProjectModule : public IModuleInterface
{
public:
	virtual void StartupModule() override
	{
		FWorldDelegates::OnPostWorldInitialization.AddRaw(this, &FMuseumProjectModule::HandlePostWorldInitialization);
	}

	virtual void ShutdownModule() override
	{
		FWorldDelegates::OnPostWorldInitialization.RemoveAll(this);
	}

private:
	void HandlePostWorldInitialization(UWorld* World, const UWorld::InitializationValues IVS)
	{
		if (!World || (World->WorldType != EWorldType::Game && World->WorldType != EWorldType::PIE))
		{
			return;
		}

		World->GetTimerManager().SetTimerForNextTick(FTimerDelegate::CreateLambda([World]()
		{
			if (!IsValid(World))
			{
				return;
			}

			for (TActorIterator<AMuseumFeatureDirector> It(World); It; ++It)
			{
				return;
			}

			FActorSpawnParameters SpawnParameters;
			SpawnParameters.Name = TEXT("MuseumFeatureDirector_Auto");
			SpawnParameters.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
			World->SpawnActor<AMuseumFeatureDirector>(AMuseumFeatureDirector::StaticClass(), FTransform::Identity, SpawnParameters);
		}));
	}
};

IMPLEMENT_PRIMARY_GAME_MODULE(FMuseumProjectModule, MuseumProject, "MuseumProject");
